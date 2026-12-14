/*
 * If not stated otherwise in this file or this component's LICENSE file the
 * following copyright and licenses apply:
 *
 * Copyright 2026 RDK Management
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/*
 * L1 tests for the libds (non-Thunder) STBService components:
 * Components_SPDIF.cpp, Components_HDMI.cpp, Components_VideoOutput.cpp,
 * Components_VideoDecoder.cpp and Components_AudioOutput.cpp.
 *
 * They cover the instance hash tables keyed with GINT_TO_POINTER(dev_id)
 * (Coverity PW.CONVERSION_TO_POINTER_ADDS_BITS) and
 * hostIf_STBServiceSPDIF::closeAllInstances() (Coverity NULL_FIELD).
 * The Device Settings classes come from src/unittest/stubs/ds.
 */

#include <gtest/gtest.h>
#include <glib.h>

#include "Components_AudioOutput.h"
#include "Components_HDMI.h"
#include "Components_SPDIF.h"
#include "Components_VideoDecoder.h"
#include "Components_VideoOutput.h"

namespace {

template <typename T>
void ExpectInstanceKeyRoundTrip()
{
    T *first = T::getInstance(1);
    ASSERT_NE(first, nullptr);
    EXPECT_EQ(T::getInstance(1), first);

    T *second = T::getInstance(2);
    ASSERT_NE(second, nullptr);
    EXPECT_NE(second, first);
    EXPECT_EQ(T::getInstance(1), first);

    GList *keys = T::getAllInstances();
    EXPECT_EQ(g_list_length(keys), 2u);
    EXPECT_NE(g_list_find(keys, GINT_TO_POINTER(1)), nullptr);
    EXPECT_NE(g_list_find(keys, GINT_TO_POINTER(2)), nullptr);
    g_list_free(keys);

    T::closeInstance(first);
    keys = T::getAllInstances();
    EXPECT_EQ(g_list_length(keys), 1u);
    EXPECT_EQ(g_list_find(keys, GINT_TO_POINTER(1)), nullptr);
    EXPECT_NE(g_list_find(keys, GINT_TO_POINTER(2)), nullptr);
    g_list_free(keys);

    T *recreated = T::getInstance(1);
    ASSERT_NE(recreated, nullptr);
    EXPECT_EQ(T::getInstance(1), recreated);

    T::closeAllInstances();
    keys = T::getAllInstances();
    EXPECT_EQ(g_list_length(keys), 0u);
    g_list_free(keys);
}

} // namespace

/* Coverity CIDs 73288, 73315, 73270 (getInstance/closeInstance hash keys) and
 * CID 73277 (closeAllInstances must advance on the list cursor; with the old loop
 * condition it dereferenced NULL after the last instance). */
TEST(STBServiceLibdsTest, SPDIF_InstanceKeyRoundTripAndCloseAll)
{
    ExpectInstanceKeyRoundTrip<hostIf_STBServiceSPDIF>();
}

TEST(STBServiceLibdsTest, SPDIF_CloseAllInstancesWithSeveralInstances)
{
    for (int id = 1; id <= 3; ++id) {
        ASSERT_NE(hostIf_STBServiceSPDIF::getInstance(id), nullptr);
    }
    hostIf_STBServiceSPDIF::closeAllInstances();

    GList *keys = hostIf_STBServiceSPDIF::getAllInstances();
    EXPECT_EQ(g_list_length(keys), 0u);
    g_list_free(keys);

    hostIf_STBServiceSPDIF::closeAllInstances();
}

/* Coverity CIDs 73241, 73298, 73239. */
TEST(STBServiceLibdsTest, HDMI_InstanceKeyRoundTripAndCloseAll)
{
    ExpectInstanceKeyRoundTrip<hostIf_STBServiceHDMI>();
}

/* Coverity CIDs 73253, 73276, 73302. */
TEST(STBServiceLibdsTest, VideoOutput_InstanceKeyRoundTripAndCloseAll)
{
    ExpectInstanceKeyRoundTrip<hostIf_STBServiceVideoOutput>();
}

/* Coverity CIDs 73265, 73236, 73310. */
TEST(STBServiceLibdsTest, VideoDecoder_InstanceKeyRoundTripAndCloseAll)
{
    ExpectInstanceKeyRoundTrip<hostIf_STBServiceVideoDecoder>();
}

/* Coverity CIDs 73260, 73318, 73312. The ds stub returns no audio ports, so
 * getInstance() cannot create an AudioOutput instance here. Check that an empty
 * table and closeInstance(nullptr) are handled. */
TEST(STBServiceLibdsTest, AudioOutput_EmptyTableAndNullClose)
{
    EXPECT_EQ(hostIf_STBServiceAudioInterface::getAllInstances(), nullptr);
    hostIf_STBServiceAudioInterface::closeInstance(nullptr);
    hostIf_STBServiceAudioInterface::closeAllInstances();
    EXPECT_EQ(hostIf_STBServiceAudioInterface::getAllInstances(), nullptr);
}
