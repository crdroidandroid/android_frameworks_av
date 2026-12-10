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

package android.hardware;

import android.hardware.IOfflineProcClient;
import android.hardware.OfflineParameters;
import android.hardware.camera2.impl.CameraMetadataNative;

/**
 * Offline post-processing service ("media.offline") used by the Nothing
 * Camera through libofflineproc_jni. The method order and signatures are
 * ABI: that prebuilt calls them through the vtable.
 *
 * @hide
 */
interface IOfflineProcService {
    void initOffline(int inFormat, int inWidth, int inHeight, int outFormat, int outWidth,
            int outHeight, int mode);
    void setPath(String path);
    void addMetadata(int fd, in CameraMetadataNative metadata);
    void setOfflineListener(IOfflineProcClient client);
    void processOffline(in OfflineParameters params);
    void setBitmapData(in OfflineParameters params);
    void closeOffline();
}
