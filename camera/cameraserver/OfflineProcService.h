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

#pragma once

#include <vector>

#include <android/hardware/BnOfflineProcService.h>
#include <android/hardware/IOfflineProcClient.h>
#include <binder/IMemory.h>
#include <camera/CameraMetadata.h>
#include <camera/OfflineParameters.h>
#include <utils/Mutex.h>
#include <utils/String16.h>

namespace android {

/**
 * "media.offline": offline post-processing service used by the Nothing
 * Camera (through libofflineproc_jni.so).
 *
 * On stock firmware this service forwards requests to a vendor backend
 * (/vendor/lib64/libofflinepostprocclient.so) that the device does not ship,
 * so every request is accepted and no processing or callback happens. This
 * implementation keeps that behaviour: it accepts the calls, keeps the
 * session state and releases the buffer handles it receives.
 */
class OfflineProcService : public hardware::BnOfflineProcService {
  public:
    static constexpr const char* kServiceName = "media.offline";

    OfflineProcService();
    virtual ~OfflineProcService();

    static void instantiate();

    binder::Status initOffline(int32_t inFormat, int32_t inWidth, int32_t inHeight,
                               int32_t outFormat, int32_t outWidth, int32_t outHeight,
                               int32_t mode) override;
    binder::Status setPath(const String16& path) override;
    binder::Status addMetadata(int32_t fd, const CameraMetadata& metadata) override;
    binder::Status setOfflineListener(
            const sp<hardware::IOfflineProcClient>& client) override;
    binder::Status processOffline(const hardware::OfflineParameters& params) override;
    binder::Status setBitmapData(const hardware::OfflineParameters& params) override;
    binder::Status closeOffline() override;

  private:
    void clearLocked();

    Mutex mLock;
    String16 mPath;
    std::vector<CameraMetadata> mMetadata;
    sp<IMemory> mBitmap;
    sp<hardware::IOfflineProcClient> mClient;
};

}  // namespace android
