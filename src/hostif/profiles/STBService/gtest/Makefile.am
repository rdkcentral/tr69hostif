# If not stated otherwise in this file or this component's LICENSE file the
# following copyright and licenses apply:
#
# Copyright 2024 RDK Management
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
# http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

AUTOMAKE_OPTIONS = subdir-objects

bin_PROGRAMS = stbservice_thunder_gtest

# -DUSE_THUNDER_CLIENT  : compile the Thunder-backed implementations
# -DUNIT_TEST           : suppress any production-only #ifdefs
# -DGTEST_ENABLE        : enable gtest-specific code paths
COMMON_CPPFLAGS = \
    -std=c++11 \
    -DGTEST_ENABLE \
    -DUNIT_TEST \
    -DUSE_THUNDER_CLIENT \
    -I/usr/include \
    -I/usr/include/cjson \
    -I/usr/include/glib-2.0 \
    -I/usr/lib/x86_64-linux-gnu/glib-2.0/include \
    -I$(TOP_DIR)/src/hostif/include \
    -I$(TOP_DIR)/src/hostif/profiles/STBService \
    -I$(TOP_DIR)/src/hostif/handlers/include \
    -I$(TOP_DIR)/src/unittest/stubs \
    -I/usr/local/include

COMMON_LDADD = \
    -lgtest \
    -lgtest_main \
    -lgmock \
    -lgmock_main \
    -lgcov \
    $(GLIB_LIBS) \
    -lcjson

COMMON_CXXFLAGS = \
    -frtti \
    $(GLIB_CFLAGS) \
    -fprofile-arcs \
    -ftest-coverage

stbservice_thunder_gtest_SOURCES = \
    $(TOP_DIR)/src/hostif/profiles/STBService/Components_AudioOutput_Thunder.cpp \
    $(TOP_DIR)/src/hostif/profiles/STBService/Components_SPDIF_Thunder.cpp \
    $(TOP_DIR)/src/hostif/profiles/STBService/Components_DisplayDevice_Thunder.cpp \
    $(TOP_DIR)/src/hostif/profiles/STBService/Components_HDMI_Thunder.cpp \
    $(TOP_DIR)/src/hostif/profiles/STBService/Components_VideoDecoder_Thunder.cpp \
    $(TOP_DIR)/src/hostif/profiles/STBService/Components_VideoOutput_Thunder.cpp \
    $(TOP_DIR)/src/hostif/profiles/STBService/Capabilities_Thunder.cpp \
    $(TOP_DIR)/src/hostif/profiles/STBService/gtest/thunder_plugin_stub.cpp \
    $(TOP_DIR)/src/hostif/profiles/STBService/gtest/gtest_stbservice_thunder.cpp

stbservice_thunder_gtest_CPPFLAGS = $(COMMON_CPPFLAGS)
stbservice_thunder_gtest_LDADD    = $(COMMON_LDADD)
stbservice_thunder_gtest_CXXFLAGS = $(COMMON_CXXFLAGS)

# libds (non-Thunder) STBService implementations, built against the Device Settings
# stubs in src/unittest/stubs/ds. Not part of the default build; run_ut.sh builds it
# with "make stbservice_libds_gtest".
EXTRA_PROGRAMS = stbservice_libds_gtest

stbservice_libds_gtest_SOURCES = \
    $(TOP_DIR)/src/hostif/profiles/STBService/Components_AudioOutput.cpp \
    $(TOP_DIR)/src/hostif/profiles/STBService/Components_SPDIF.cpp \
    $(TOP_DIR)/src/hostif/profiles/STBService/Components_DisplayDevice.cpp \
    $(TOP_DIR)/src/hostif/profiles/STBService/Components_HDMI.cpp \
    $(TOP_DIR)/src/hostif/profiles/STBService/Components_VideoDecoder.cpp \
    $(TOP_DIR)/src/hostif/profiles/STBService/Components_VideoOutput.cpp \
    $(TOP_DIR)/src/hostif/src/hostIf_utils.cpp \
    $(TOP_DIR)/src/hostif/src/IniFile.cpp \
    $(TOP_DIR)/src/unittest/stubs/secure_wrapper.c \
    $(TOP_DIR)/src/hostif/profiles/STBService/gtest/gtest_stbservice_libds.cpp

stbservice_libds_gtest_CPPFLAGS = \
    -DGTEST_ENABLE \
    -DUNIT_TEST \
    -DSAFEC_DUMMY_API \
    -I$(TOP_DIR)/src/hostif/profiles/STBService/gtest/libds_stubs \
    -I/usr/include \
    -I/usr/include/cjson \
    -I/usr/include/glib-2.0 \
    -I/usr/lib/x86_64-linux-gnu/glib-2.0/include \
    -I$(TOP_DIR)/src/hostif/include \
    -I$(TOP_DIR)/src/hostif/profiles/STBService \
    -I$(TOP_DIR)/src/hostif/handlers/include \
    -I$(TOP_DIR)/src/unittest/stubs \
    -I$(TOP_DIR)/src/unittest/stubs/ds \
    -I$(TOP_DIR)/src/unittest/stubs/rbus/include \
    -I/usr/local/include
stbservice_libds_gtest_CXXFLAGS = -std=c++11 $(COMMON_CXXFLAGS)
stbservice_libds_gtest_CFLAGS   = $(GLIB_CFLAGS) -fprofile-arcs -ftest-coverage
stbservice_libds_gtest_LDADD    = $(COMMON_LDADD) -lcurl
