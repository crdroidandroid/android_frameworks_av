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

#define LOG_TAG "OfflineParameters"

#include <camera/OfflineParameters.h>

#include <utils/Log.h>

namespace android {
namespace hardware {

#ifdef __LP64__
static_assert(sizeof(OfflineParameters) == 0x88, "OfflineParameters layout is ABI");
#endif

namespace {

constexpr size_t kInfoPerBuffer = 3;  // format, width, height

status_t writeBuffers(Parcel* parcel, const std::vector<native_handle_t*>& handles,
                      const std::vector<int32_t>& info) {
    status_t res = parcel->writeInt32(static_cast<int32_t>(handles.size()));
    if (res != OK) return res;
    for (const native_handle_t* handle : handles) {
        res = parcel->writeNativeHandle(handle);
        if (res != OK) return res;
    }
    for (size_t i = 0; i < handles.size(); i++) {
        for (size_t j = 0; j < kInfoPerBuffer; j++) {
            size_t idx = i * kInfoPerBuffer + j;
            parcel->writeInt32(idx < info.size() ? info[idx] : 0);
        }
    }
    return OK;
}

status_t readBuffers(const Parcel* parcel, std::vector<native_handle_t*>& handles,
                     std::vector<int32_t>& info) {
    int32_t count = parcel->readInt32();
    if (count < 0 || static_cast<size_t>(count) > parcel->dataAvail()) {
        ALOGE("%s: invalid buffer count %d", __FUNCTION__, count);
        return BAD_VALUE;
    }
    for (int32_t i = 0; i < count; i++) {
        handles.push_back(parcel->readNativeHandle());
    }
    for (int32_t i = 0; i < count; i++) {
        for (size_t j = 0; j < kInfoPerBuffer; j++) {
            info.push_back(parcel->readInt32());
        }
    }
    return OK;
}

void releaseHandles(std::vector<native_handle_t*>& handles) {
    for (native_handle_t* handle : handles) {
        if (handle != nullptr) {
            native_handle_close(handle);
            native_handle_delete(handle);
        }
    }
    handles.clear();
}

}  // namespace

OfflineParameters::OfflineParameters() {}

OfflineParameters::OfflineParameters(std::vector<native_handle_t*> inputHandles,
                                     std::vector<native_handle_t*> outputHandles,
                                     std::vector<int32_t> inputInfo,
                                     std::vector<int32_t> outputInfo)
    : mInputInfo(std::move(inputInfo)),
      mOutputInfo(std::move(outputInfo)),
      mInputHandles(std::move(inputHandles)),
      mOutputHandles(std::move(outputHandles)) {}

OfflineParameters::OfflineParameters(CameraMetadata& metadata) : mMetadata(metadata) {}

OfflineParameters::OfflineParameters(sp<IMemory>& bitmap) : mBitmap(bitmap) {}

OfflineParameters::~OfflineParameters() {}

status_t OfflineParameters::writeToParcel(Parcel* parcel) const {
    if (parcel == nullptr) return BAD_VALUE;
    status_t res = writeBuffers(parcel, mInputHandles, mInputInfo);
    if (res != OK) return res;
    res = writeBuffers(parcel, mOutputHandles, mOutputInfo);
    if (res != OK) return res;
    res = parcel->writeParcelable(mMetadata);
    if (res != OK) return res;
    return parcel->writeStrongBinder(IInterface::asBinder(mBitmap));
}

status_t OfflineParameters::readFromParcel(const Parcel* parcel) {
    if (parcel == nullptr) return BAD_VALUE;
    status_t res = readBuffers(parcel, mInputHandles, mInputInfo);
    if (res == OK) res = readBuffers(parcel, mOutputHandles, mOutputInfo);
    if (res == OK) res = parcel->readParcelable(&mMetadata);
    if (res != OK) {
        releaseHandles(mInputHandles);
        releaseHandles(mOutputHandles);
        return res;
    }
    mBitmap = interface_cast<IMemory>(parcel->readStrongBinder());
    return OK;
}

}  // namespace hardware
}  // namespace android
