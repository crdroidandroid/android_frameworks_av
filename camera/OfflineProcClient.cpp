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

#define LOG_TAG "OfflinePostproc_AIDL_Client"

#include <camera/OfflineProcClient.h>

#include <utils/Log.h>

namespace android {

#ifdef __LP64__
static_assert(sizeof(OfflineProcClient) == 0x68, "OfflineProcClient layout is ABI");
#endif

OfflineProcClient::OfflineProcClient() {}

OfflineProcClient::~OfflineProcClient() {}

binder::Status OfflineProcClient::notifyCallback(int32_t msgType, int32_t ext1, int32_t ext2) {
    sp<OfflineProcClientListener> listener;
    {
        Mutex::Autolock _l(mLock);
        listener = mListener;
    }
    if (listener != nullptr) {
        listener->notify(msgType, ext1, ext2);
    }
    return binder::Status::ok();
}

void OfflineProcClient::binderDied(const wp<IBinder>& /*who*/) {
    ALOGW("OfflineProcClient died!");
}

void OfflineProcClient::setListener(const sp<OfflineProcClientListener>& listener) {
    Mutex::Autolock _l(mLock);
    mListener = listener;
}

}  // namespace android
