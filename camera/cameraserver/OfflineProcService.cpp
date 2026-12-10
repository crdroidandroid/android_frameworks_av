/*
 * Copyright (C) 2026 The LineageOS Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#define LOG_TAG "OfflinePostproc_AIDL_Service"

#include "OfflineProcService.h"

#include <binder/IServiceManager.h>
#include <cutils/native_handle.h>
#include <utils/Log.h>

namespace android {

namespace {

void releaseHandles(const std::vector<native_handle_t*>& handles) {
    for (native_handle_t* handle : handles) {
        if (handle != nullptr) {
            native_handle_close(handle);
            native_handle_delete(handle);
        }
    }
}

}  // namespace

OfflineProcService::OfflineProcService() {
    ALOGI("OfflineProcService is created");
}

OfflineProcService::~OfflineProcService() {
    ALOGI("OfflineProcService is destroyed");
}

void OfflineProcService::instantiate() {
    status_t res = defaultServiceManager()->addService(String16(kServiceName),
                                                       sp<OfflineProcService>::make());
    if (res != OK) {
        ALOGE("Failed to register %s: %d", kServiceName, res);
    }
}

binder::Status OfflineProcService::initOffline(int32_t inFormat, int32_t inWidth,
                                               int32_t inHeight, int32_t outFormat,
                                               int32_t outWidth, int32_t outHeight,
                                               int32_t mode) {
    ALOGD("infmt:%d, w:%d, h:%d, outfmt:%d, w:%d, h:%d, mode:%d", inFormat, inWidth, inHeight,
          outFormat, outWidth, outHeight, mode);
    ALOGD("no offline post-processing backend, requests are accepted without processing");
    return binder::Status::ok();
}

binder::Status OfflineProcService::setPath(const String16& path) {
    Mutex::Autolock _l(mLock);
    mPath = path;
    return binder::Status::ok();
}

binder::Status OfflineProcService::addMetadata(int32_t /*fd*/,
                                               const CameraMetadata& /*metadata*/) {
    // fd is a raw number from the caller's process, never use it here.
    Mutex::Autolock _l(mLock);
    mMetadataCount++;
    return binder::Status::ok();
}

binder::Status OfflineProcService::setOfflineListener(
        const sp<hardware::IOfflineProcClient>& client) {
    Mutex::Autolock _l(mLock);
    mClient = client;
    return binder::Status::ok();
}

binder::Status OfflineProcService::processOffline(const hardware::OfflineParameters& params) {
    {
        Mutex::Autolock _l(mLock);
        if (mMetadataCount == 0) {
            ALOGE("metaHandle size is zero");
        }
        mMetadataCount = 0;
    }
    // The handles were duplicated when the request was unparceled.
    releaseHandles(params.mInputHandles);
    releaseHandles(params.mOutputHandles);
    return binder::Status::ok();
}

binder::Status OfflineProcService::setBitmapData(const hardware::OfflineParameters& params) {
    releaseHandles(params.mInputHandles);
    releaseHandles(params.mOutputHandles);
    Mutex::Autolock _l(mLock);
    mBitmap = params.mBitmap;
    return binder::Status::ok();
}

binder::Status OfflineProcService::closeOffline() {
    Mutex::Autolock _l(mLock);
    clearLocked();
    return binder::Status::ok();
}

void OfflineProcService::clearLocked() {
    mBitmap.clear();
    mClient.clear();
    mMetadataCount = 0;
    mPath = String16();
}

}  // namespace android
