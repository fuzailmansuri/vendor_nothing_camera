//
// SPDX-FileCopyrightText: 2026 The LineageOS Project
// SPDX-License-Identifier: Apache-2.0
//

#include <gui/view/Surface.h>

// Removed in Android 17 QPR2 when wb_libcameraservice was cleaned up.
// libntcam_client.so was built with WB_LIBCAMERASERVICE_WITH_DEPENDENCIES=1,
// where ParcelableSurfaceType is android::view::Surface.
namespace android {
namespace flagtools {

android::view::Surface toParcelableSurfaceType(const android::view::Surface& surface) {
    return surface;
}

}  // namespace flagtools
}  // namespace android
