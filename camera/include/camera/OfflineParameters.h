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

#ifndef ANDROID_HARDWARE_OFFLINE_PARAMETERS_H
#define ANDROID_HARDWARE_OFFLINE_PARAMETERS_H

#include <vector>

#include <binder/IMemory.h>
#include <binder/Parcel.h>
#include <binder/Parcelable.h>
#include <camera/CameraMetadata.h>
#include <cutils/native_handle.h>

namespace android {
namespace hardware {

/**
 * Buffers and metadata for one IOfflineProcService request.
 *
 * The member layout is ABI: the prebuilt libofflineproc_jni.so used by the
 * Nothing Camera constructs and destroys this class inline. Do not reorder,
 * add or remove members.
 *
 * Each buffer has three ints in the matching info vector: format, width,
 * height.
 */
class OfflineParameters : public Parcelable {
  public:
    OfflineParameters();
    OfflineParameters(std::vector<native_handle_t*> inputHandles,
                      std::vector<native_handle_t*> outputHandles,
                      std::vector<int32_t> inputInfo, std::vector<int32_t> outputInfo);
    explicit OfflineParameters(CameraMetadata& metadata);
    explicit OfflineParameters(sp<IMemory>& bitmap);
    virtual ~OfflineParameters();

    status_t writeToParcel(Parcel* parcel) const override;
    status_t readFromParcel(const Parcel* parcel) override;

    std::vector<int32_t> mInputInfo;                // 0x08
    std::vector<int32_t> mOutputInfo;               // 0x20
    std::vector<native_handle_t*> mInputHandles;    // 0x38
    std::vector<native_handle_t*> mOutputHandles;   // 0x50
    CameraMetadata mMetadata;                       // 0x68
    sp<IMemory> mBitmap;                            // 0x80
};

}  // namespace hardware
}  // namespace android

#endif  // ANDROID_HARDWARE_OFFLINE_PARAMETERS_H
