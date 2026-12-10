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

#ifndef ANDROID_OFFLINE_PROC_CLIENT_H
#define ANDROID_OFFLINE_PROC_CLIENT_H

#include <android/hardware/BnOfflineProcClient.h>
#include <binder/IBinder.h>
#include <binder/Status.h>
#include <utils/Mutex.h>
#include <utils/RefBase.h>

namespace android {

/**
 * Receives IOfflineProcService callbacks. notify() must stay the first
 * virtual method: the prebuilt libofflineproc_jni.so implements it.
 */
class OfflineProcClientListener : virtual public RefBase {
  public:
    virtual binder::Status notify(int32_t msgType, int32_t ext1, int32_t ext2) = 0;
};

/**
 * Client-side IOfflineProcClient that forwards callbacks to a listener.
 *
 * The object layout is ABI: libofflineproc_jni.so allocates 0x68 bytes and
 * calls this constructor. Do not add members.
 */
class OfflineProcClient : public hardware::BnOfflineProcClient,
                          public IBinder::DeathRecipient {
  public:
    OfflineProcClient();
    virtual ~OfflineProcClient();

    binder::Status notifyCallback(int32_t msgType, int32_t ext1, int32_t ext2) override;
    void binderDied(const wp<IBinder>& who) override;

    void setListener(const sp<OfflineProcClientListener>& listener);

  private:
    Mutex mLock;
    sp<OfflineProcClientListener> mListener;
};

}  // namespace android

#endif  // ANDROID_OFFLINE_PROC_CLIENT_H
