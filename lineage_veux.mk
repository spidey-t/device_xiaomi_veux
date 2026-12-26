#
# SPDX-FileCopyrightText: The LineageOS Project
# SPDX-License-Identifier: Apache-2.0
#

DEVICE_PATH := device/xiaomi/veux

RR_MAINTAINER := Spidey
TARGET_UNOFFICIAL_BUILD_ID := COMMUNITY

# Inherit from those products. Most specific first.
$(call inherit-product, $(SRC_TARGET_DIR)/product/core_64_bit.mk)
TARGET_SUPPORTS_OMX_SERVICE := false
$(call inherit-product, $(SRC_TARGET_DIR)/product/full_base_telephony.mk)

# Inherit from device.
$(call inherit-product, $(DEVICE_PATH)/device.mk)

# ViPER4Android
$(call inherit-product, vendor/viper/viper.mk)

# Inherit Resurrected Remix common phone configuration.
$(call inherit-product, vendor/rr/config/common_full_phone.mk)

# Boot animation
TARGET_SCREEN_HEIGHT := 2400
TARGET_SCREEN_WIDTH := 1080

PRODUCT_BRAND := Redmi
PRODUCT_DEVICE := veux
PRODUCT_MANUFACTURER := Xiaomi
PRODUCT_MODEL := 2201116SG
PRODUCT_NAME := lineage_veux

PRODUCT_GMS_CLIENTID_BASE := android-xiaomi

# Target kernel is 5.4, which lacks MREMAP_DONTUNMAP (landed in 5.10), so ART
# cannot use userfaultfd GC. Set explicitly since the build host kernel version
# may be unrecognizable to build/soong/dexpreopt/construct_uffd_gc_flag.
PRODUCT_ENABLE_UFFD_GC := false

PRODUCT_BUILD_PROP_OVERRIDES += \
    BuildDesc="veux_eea-user 13 TKQ1.221114.001 V816.0.13.0.TKCEUXM release-keys" \
    BuildFingerprint=Redmi/veux_eea/veux:13/TKQ1.221114.001/V816.0.13.0.TKCEUXM:user/release-keys \
    DeviceProduct=veux_eea

WITH_GMS := true

# Use the local Resurrected Remix signing key set for APK, APEX-container, and OTA signing.
$(call inherit-product, vendor/rr-priv/keys/keys.mk)
