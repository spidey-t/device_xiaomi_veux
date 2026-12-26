// Adapted from MxT404/device_xiaomi_veux (lineageOS, 70d6cc6).
#define LOG_TAG "VeuxTorch"

#include <android/log.h>
#include <fcntl.h>
#include <unistd.h>

#include <algorithm>
#include <atomic>
#include <cerrno>
#include <cstdint>
#include <cstdio>

namespace {
// The HAL uses flash@0 for the rear torch and programs register 0x04 to 0x2c.
constexpr char kPath[] = "/sys/devices/platform/soc/5c1b000.qcom,cci0/"
                         "5c1b000.qcom,cci0:qcom,camera-flash@0/torch_strength";
constexpr int32_t kDefault = 44;
constexpr int32_t kMax = 127;
constexpr int kWriteRetries = 3;
constexpr unsigned int kRetryDelayUs = 5000;
std::atomic<int32_t> lastLevel{kDefault};

bool writeTorchStrengthLevel(int32_t level) {
    char buf[16];
    const int len = snprintf(buf, sizeof(buf), "%d", level);
    for (int attempt = 1; attempt <= kWriteRetries; ++attempt) {
        int fd = TEMP_FAILURE_RETRY(open(kPath, O_WRONLY | O_CLOEXEC));
        if (fd < 0) {
            const int err = errno;
            if (attempt == kWriteRetries) {
                errno = err;
                __android_log_print(ANDROID_LOG_ERROR, LOG_TAG,
                                    "Cannot open torch control: %m");
                return false;
            }
        } else {
            const ssize_t written = TEMP_FAILURE_RETRY(write(fd, buf, len));
            const int err = (written < 0) ? errno : EIO;
            close(fd);
            if (written == len) return true;
            if (attempt == kWriteRetries) {
                errno = err;
                __android_log_print(ANDROID_LOG_ERROR, LOG_TAG,
                                    "Cannot set torch level %d: %m", level);
                return false;
            }
        }
        usleep(kRetryDelayUs);
    }
    return false;
}
}  // namespace

bool supportsTorchStrengthControlExt() {
    return access(kPath, W_OK) == 0;
}

int32_t getTorchDefaultStrengthLevelExt() {
    return supportsTorchStrengthControlExt() ? kDefault : 1;
}

int32_t getTorchMaxStrengthLevelExt() {
    return supportsTorchStrengthControlExt() ? kMax : 1;
}

int32_t getTorchStrengthLevelExt() {
    return lastLevel.load();
}

void setTorchStrengthLevelExt(int32_t strength, bool enabled) {
    // The HAL controls power. Zero clears the override and torch current.
    const int32_t level = enabled ? std::clamp(strength, 1, kMax) : 0;
    if (writeTorchStrengthLevel(level)) {
        lastLevel.store(enabled ? level : kDefault);
    }
}
