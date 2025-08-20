/*
 * SPDX-FileCopyrightText: 2025 The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
*/

#define LOG_TAG "vendor.lineage.powershare-service.default"
#ifndef POWERSHARE_PATH
#pragma GCC error "Must define POWERSHARE_PATH!"
#endif

#include "PowerShare.h"

#include <android-base/file.h>
#include <android-base/strings.h>
#include <fstream>
#include <log/log.h>

using ::android::base::ReadFileToString;
using ::android::base::WriteStringToFile;

namespace aidl {
namespace vendor {
namespace lineage {
namespace powershare {

ndk::ScopedAStatus PowerShare::isEnabled(bool* _aidl_return) {
    std::string content;
    ReadFileToString(POWERSHARE_PATH, &content);
    content = android::base::Trim(content);
    *_aidl_return = content == "1";
    return ndk::ScopedAStatus::ok();
}

ndk::ScopedAStatus PowerShare::setEnabled(bool in_enable, bool* _aidl_return) {
    WriteStringToFile((in_enable ? "1" : "0"), POWERSHARE_PATH);
    *_aidl_return = in_enable;
    return ndk::ScopedAStatus::ok();
}

ndk::ScopedAStatus PowerShare::getMinBattery(int32_t* _aidl_return) {
    *_aidl_return = 0;
    return ndk::ScopedAStatus::ok();
}

ndk::ScopedAStatus PowerShare::setMinBattery(int32_t in_minBattery, int32_t* _aidl_return) {
    return getMinBattery(_aidl_return);
}

}  // namespace powershare
}  // namespace lineage
}  // namespace vendor
}  // namespace aidl
