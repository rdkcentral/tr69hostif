# tr69hostif L2 Coverage Report

**Generated:** 2026-12-14  
**Component:** `tr69hostif` (`src/hostif/`)  
**Test suite:** `test/functional-tests/`  
**Coverage tool:** lcov (source-level instrumentation via `--coverage`)

---

## 1. Executive Summary

**L2 Test Coverage**

| Metric | Value |
|---|:---:|
| Source functions found (lcov) | 971 |
| Functions hit (lcov) | 575 |
| Functions not hit (lcov) | 396 |
| Current functional coverage (lcov) | 59.2% |
| Target L2 functional coverage | ~100% |

> Function counts and hits use lcov FNF/FNH records from matched source files.
> Source discovery includes C and C++ files under `src/hostif/**/*.{c,cc,cpp,cxx}`; coverage is limited to files recorded by lcov.

**L2 Test Summary**

| Metric | Value |
|---|:---:|
| Feature files | 36 |
| Feature scenarios | 482 |
| Pytest files | 30 |
| Test functions (`test_*`) | 500 |
| Mapped feature/test pairs | 29 / 36 |
| Unmatched test files | 1 |
| Line coverage (lcov) | 52.0% (7836 of 15056 lines) |

> Function totals are read from lcov rather than inferred from a source-code heuristic.
> Disabled test functions (skip markers or commented definitions): 0;
> files with no enabled test functions: 0.
> Test counts include skipped definitions and are not pass/fail results. Skip counts are
> estimates; conditional, class-level and module-level skips are not evaluated.

---

## 2. Feature ↔ Test Mapping

### 2.1 Mapped Pairs

| # | Feature File | Scenarios | Test File | Tests | Status |
|:---:|---|:---:|---|:---:|:---:|
| 1 | `tr69hostif_account_thunder_plugin.feature` | 2 | `tr69hostif_account_thunder_plugin.py` | 2 | PASS |
| 2 | `tr69hostif_authservice_thunder_plugin.feature` | 3 | `tr69hostif_authservice_thunder_plugin.py` | 3 | PASS |
| 3 | `tr69hostif_bluetooth.feature` | 7 | `tr69hostif_bluetooth.py` | 35 | PASS |
| 4 | `tr69hostif_bootup_sequence.feature` | 18 | `test_bootup_sequence.py` | 18 | PASS |
| 5 | `tr69hostif_custom.feature` | 16 | `tr69hostif_custom.py` | 42 | PASS |
| 6 | `tr69hostif_device_info.feature` | 30 | `tr69hostif_device_info.py` | 34 | PASS |
| 7 | `tr69hostif_deviceip.feature` | 9 | `tr69hostif_deviceip.py` | 5 | **GAP** (4 missing) |
| 8 | `tr69hostif_devicetime.feature` | 14 | `tr69hostif_devicetime.py` | 19 | PASS |
| 9 | `tr69hostif_dhcpv4.feature` | 4 | `tr69hostif_dhcpv4.py` | 4 | PASS |
| 10 | `tr69hostif_ethernet_handlers.feature` | 30 | `tr69hostif_ethernet_handlers.py` | 30 | PASS |
| 11 | `tr69hostif_handlers_communications.feature` | 21 | `test_handlers_communications.py` | 10 | **GAP** (11 missing) |
| 12 | `tr69hostif_http_server.feature` | 14 | `tr69hostif_http_server.py` | 8 | **GAP** (6 missing) |
| 13 | `tr69hostif_interfacestack.feature` | 3 | `tr69hostif_interfacestack.py` | 3 | PASS |
| 14 | `tr69hostif_ip.feature` | 33 | `tr69hostif_ip.py` | 68 | PASS |
| 15 | `tr69hostif_ipremotesupport.feature` | 5 | `tr69hostif_ipremotesupport.py` | 5 | PASS |
| 16 | `tr69hostif_moca.feature` | 59 | `tr69hostif_moca.py` | 63 | PASS |
| 17 | `tr69hostif_negative_edge_cases.feature` | 4 | `tr69hostif_negative_edge_cases.py` | 4 | PASS |
| 18 | `tr69hostif_opsdevicemgmt_logging.feature` | 7 | `tr69hostif_opsdevicemgmt_logging.py` | 7 | PASS |
| 19 | `tr69hostif_opsdevicemgmt_rpc.feature` | 10 | `tr69hostif_opsdevicemgmt_rpc.py` | 10 | PASS |
| 20 | `tr69hostif_processor_processstatus.feature` | 9 | `tr69hostif_processor_processstatus.py` | 9 | PASS |
| 21 | `tr69hostif_rfc_store.feature` | 7 | `tr69hostif_rfc_store.py` | 4 | **GAP** (3 missing) |
| 22 | `tr69hostif_rfc_store_params.feature` | 20 | `tr69hostif_rfc_store_params.py` | 20 | PASS |
| 23 | `tr69hostif_std_params.feature` | 9 | `tr69hostif_std_params.py` | 9 | PASS |
| 24 | `tr69hostif_storageservice.feature` | 15 | `tr69hostif_storageservice.py` | 15 | PASS |
| 25 | `tr69hostif_system_thunder_plugin.feature` | 1 | `tr69hostif_system_thunder_plugin.py` | 2 | PASS |
| 26 | `tr69hostif_thunder_negative_edge_cases.feature` | 3 | `tr69hostif_thunder_negative_edge_cases.py` | 3 | PASS |
| 27 | `tr69hostif_webpa.feature` | 16 | `tr69hostif_webpa.py` | 17 | PASS |
| 28 | `tr69hostif_webpa_negative_edge_cases.feature` | 6 | `tr69hostif_webpa_negative_edge_cases.py` | 6 | PASS |
| 29 | `tr69hostif_webpa_rdkdlmgr.feature` | 9 | `tr69hostif_webpa_rdkdlmgr.py` | 9 | PASS |
| | **Totals** | **384** | | **464** | |

> PASS means the test-definition count meets the scenario count, not that tests passed.
> Matching uses the same relative directory and feature stem, with an optional
> test_ prefix and explicit aliases for renamed test modules. Scenario Outline rows
> and parametrized cases are not expanded.

### 2.2 Tests Exceeding Scenario Count

> Extra functions can include setup/teardown split more granularly than feature scenarios.

| Feature File | Scenarios | Test File | Tests | Extra |
|---|:---:|---|:---:|:---:|
| `tr69hostif_bluetooth.feature` | 7 | `tr69hostif_bluetooth.py` | 35 | +28 |
| `tr69hostif_custom.feature` | 16 | `tr69hostif_custom.py` | 42 | +26 |
| `tr69hostif_device_info.feature` | 30 | `tr69hostif_device_info.py` | 34 | +4 |
| `tr69hostif_devicetime.feature` | 14 | `tr69hostif_devicetime.py` | 19 | +5 |
| `tr69hostif_ip.feature` | 33 | `tr69hostif_ip.py` | 68 | +35 |
| `tr69hostif_moca.feature` | 59 | `tr69hostif_moca.py` | 63 | +4 |
| `tr69hostif_system_thunder_plugin.feature` | 1 | `tr69hostif_system_thunder_plugin.py` | 2 | +1 |
| `tr69hostif_webpa.feature` | 16 | `tr69hostif_webpa.py` | 17 | +1 |

### 2.3 Orphan Tests (test exists, no feature file)

| Test File | Tests | Note |
|---|:---:|---|
| `tr69hostif_stbservice_thunder.py` | 36 | **Missing `.feature` file** |

### 2.4 Orphan Features (feature exists, no test file)

| Feature File | Scenarios | Note |
|---|:---:|---|
| `tr69hostif_ethernet.feature` | 13 | **Missing test file** |
| `tr69hostif_negative_tests.feature` | 26 | **Missing test file** |
| `tr69hostif_networkmanager_endpoint_thunder_plugin.feature` | 7 | **Missing test file** |
| `tr69hostif_networkmanager_ssid_thunder_plugin.feature` | 8 | **Missing test file** |
| `tr69hostif_secure_debug_state.feature` | 6 | **Missing test file** |
| `tr69hostif_thunder_plugins.feature` | 9 | **Missing test file** |
| `tr69hostif_time_chrony.feature` | 29 | **Missing test file** |

---

## 3. Source Module Coverage (lcov)

| Module | Lines | Functions | Coverage Bar |
|---|:---:|:---:|---|
| `backgroundrun.c` | — | — | no data |
| `hostif/handlers/src/gtest/handlers_test.cpp` | — | — | no data |
| `hostif/handlers/src/hostIf_DHCPv4Client_ReqHandler.cpp` | — | — | no data |
| `hostif/handlers/src/hostIf_DeviceClient_ReqHandler.cpp` | 72.1% (295/409) | 54.5% (6/11) | `██████████████░░░░░░` |
| `hostif/handlers/src/hostIf_EthernetClient_ReqHandler.cpp` | 59.6% (118/198) | 50.0% (5/10) | `████████████░░░░░░░░` |
| `hostif/handlers/src/hostIf_IARM_ReqHandler.cpp` | 30.5% (58/190) | 29.4% (5/17) | `██████░░░░░░░░░░░░░░` |
| `hostif/handlers/src/hostIf_IPClient_ReqHandler.cpp` | 54.4% (123/226) | 53.8% (7/13) | `███████████░░░░░░░░░` |
| `hostif/handlers/src/hostIf_InterfaceStackClient_ReqHandler.cpp` | — | — | no data |
| `hostif/handlers/src/hostIf_MoCAClient_ReqHandler.cpp` | — | — | no data |
| `hostif/handlers/src/hostIf_NotificationHandler.cpp` | 0.0% (0/172) | 0.0% (0/12) | `░░░░░░░░░░░░░░░░░░░░` |
| `hostif/handlers/src/hostIf_StorageService_ReqHandler.cpp` | — | — | no data |
| `hostif/handlers/src/hostIf_TimeClient_ReqHandler.cpp` | 45.0% (81/180) | 33.3% (3/9) | `█████████░░░░░░░░░░░` |
| `hostif/handlers/src/hostIf_XREClient_ReqHandler.cpp` | 0.0% (0/91) | 0.0% (0/13) | `░░░░░░░░░░░░░░░░░░░░` |
| `hostif/handlers/src/hostIf_XrdkCentralT2_ReqHandler.cpp` | 0.0% (0/76) | 0.0% (0/7) | `░░░░░░░░░░░░░░░░░░░░` |
| `hostif/handlers/src/hostIf_dsClient_ReqHandler.cpp` | 37.7% (72/191) | 44.4% (4/9) | `████████░░░░░░░░░░░░` |
| `hostif/handlers/src/hostIf_jsonReqHandlerThread.cpp` | 10.8% (16/148) | 12.5% (2/16) | `██░░░░░░░░░░░░░░░░░░` |
| `hostif/handlers/src/hostIf_msgHandler.cpp` | 54.2% (161/297) | 45.5% (5/11) | `███████████░░░░░░░░░` |
| `hostif/handlers/src/hostIf_rbus_Dml_Provider.cpp` | 68.8% (234/340) | 66.7% (6/9) | `██████████████░░░░░░` |
| `hostif/handlers/src/hostIf_sysScriptHandler.cpp` | — | — | no data |
| `hostif/handlers/src/hostIf_updateHandler.cpp` | 62.5% (35/56) | 66.7% (4/6) | `████████████░░░░░░░░` |
| `hostif/handlers/src/x_rdk_req_handler.cpp` | 59.5% (22/37) | 42.9% (3/7) | `████████████░░░░░░░░` |
| `hostif/httpserver/src/XrdkCentralComRFCVar.cpp` | 88.0% (66/75) | 100.0% (6/6) | `██████████████████░░` |
| `hostif/httpserver/src/gtest/gtest_httpserver.cpp` | — | — | no data |
| `hostif/httpserver/src/http_server.cpp` | 77.5% (107/138) | 66.7% (2/3) | `████████████████░░░░` |
| `hostif/httpserver/src/request_handler.cpp` | 64.1% (288/449) | 100.0% (12/12) | `█████████████░░░░░░░` |
| `hostif/parodusClient/gtest/dm_test.cpp` | — | — | no data |
| `hostif/parodusClient/pal/libpd.cpp` | 24.9% (51/205) | 44.4% (4/9) | `█████░░░░░░░░░░░░░░░` |
| `hostif/parodusClient/pal/mock-parodus/parodus.cpp` | — | — | no data |
| `hostif/parodusClient/pal/webpa_adapter.cpp` | 1.3% (3/233) | 12.5% (1/8) | `░░░░░░░░░░░░░░░░░░░░` |
| `hostif/parodusClient/pal/webpa_attribute.cpp` | 0.0% (0/85) | 0.0% (0/6) | `░░░░░░░░░░░░░░░░░░░░` |
| `hostif/parodusClient/pal/webpa_notification.cpp` | 4.2% (5/118) | 25.0% (1/4) | `█░░░░░░░░░░░░░░░░░░░` |
| `hostif/parodusClient/pal/webpa_parameter.cpp` | 25.9% (112/432) | 60.0% (9/15) | `█████░░░░░░░░░░░░░░░` |
| `hostif/parodusClient/startParodus/startParodus.cpp` | 0.0% (0/258) | 0.0% (0/6) | `░░░░░░░░░░░░░░░░░░░░` |
| `hostif/parodusClient/startParodus/startParodus_spport.cpp` | — | — | no data |
| `hostif/parodusClient/waldb/waldb.cpp` | 80.9% (416/514) | 95.5% (21/22) | `████████████████░░░░` |
| `hostif/profiles/DHCPv4/Device_DHCPv4_Client.cpp` | — | — | no data |
| `hostif/profiles/DHCPv4/gtest/gtest_dhcpv4.cpp` | — | — | no data |
| `hostif/profiles/Device/gtest/gtest_device.cpp` | — | — | no data |
| `hostif/profiles/Device/x_rdk_profile.cpp` | 56.9% (66/116) | 88.9% (8/9) | `███████████░░░░░░░░░` |
| `hostif/profiles/DeviceInfo/Device_DeviceInfo.cpp` | 51.0% (1480/2904) | 77.4% (120/155) | `██████████░░░░░░░░░░` |
| `hostif/profiles/DeviceInfo/Device_DeviceInfo_ProcessStatus.cpp` | 61.6% (61/99) | 50.0% (5/10) | `████████████░░░░░░░░` |
| `hostif/profiles/DeviceInfo/Device_DeviceInfo_ProcessStatus_Process.cpp` | 71.4% (180/252) | 77.8% (14/18) | `██████████████░░░░░░` |
| `hostif/profiles/DeviceInfo/Device_DeviceInfo_Processor.cpp` | 52.1% (37/71) | 44.4% (4/9) | `██████████░░░░░░░░░░` |
| `hostif/profiles/DeviceInfo/XrdkBlueTooth.cpp` | — | — | no data |
| `hostif/profiles/DeviceInfo/XrdkCentralComBSStore.cpp` | 51.2% (237/463) | 70.0% (14/20) | `██████████░░░░░░░░░░` |
| `hostif/profiles/DeviceInfo/XrdkCentralComBSStoreJournal.cpp` | 54.4% (137/252) | 58.8% (10/17) | `███████████░░░░░░░░░` |
| `hostif/profiles/DeviceInfo/XrdkCentralComRFC.cpp` | 52.1% (25/48) | 42.9% (3/7) | `██████████░░░░░░░░░░` |
| `hostif/profiles/DeviceInfo/XrdkCentralComRFCStore.cpp` | 62.8% (191/304) | 86.7% (13/15) | `█████████████░░░░░░░` |
| `hostif/profiles/DeviceInfo/gtest/gtest_main.cpp` | — | — | no data |
| `hostif/profiles/Ethernet/Device_Ethernet_Interface.cpp` | 76.9% (249/324) | 77.8% (21/27) | `███████████████░░░░░` |
| `hostif/profiles/Ethernet/Device_Ethernet_Interface_Stats.cpp` | 76.6% (242/316) | 76.0% (19/25) | `███████████████░░░░░` |
| `hostif/profiles/Ethernet/gtest/gtest_ethernet.cpp` | — | — | no data |
| `hostif/profiles/IP/Device_IP.cpp` | 41.2% (115/279) | 50.0% (13/26) | `████████░░░░░░░░░░░░` |
| `hostif/profiles/IP/Device_IP_ActivePort.cpp` | 75.9% (132/174) | 64.3% (9/14) | `███████████████░░░░░` |
| `hostif/profiles/IP/Device_IP_Diagnostics_IPPing.cpp` | 0.0% (0/41) | 0.0% (0/4) | `░░░░░░░░░░░░░░░░░░░░` |
| `hostif/profiles/IP/Device_IP_Diagnostics_SpeedTest.cpp` | — | — | no data |
| `hostif/profiles/IP/Device_IP_Interface.cpp` | 63.1% (277/439) | 62.5% (30/48) | `█████████████░░░░░░░` |
| `hostif/profiles/IP/Device_IP_Interface_IPv4Address.cpp` | 69.8% (178/255) | 66.7% (16/24) | `██████████████░░░░░░` |
| `hostif/profiles/IP/Device_IP_Interface_IPv6Address.cpp` | 42.0% (331/789) | 43.5% (27/62) | `████████░░░░░░░░░░░░` |
| `hostif/profiles/IP/Device_IP_Interface_Stats.cpp` | 83.3% (240/288) | 80.0% (20/25) | `█████████████████░░░` |
| `hostif/profiles/InterfaceStack/Device_InterfaceStack.cpp` | — | — | no data |
| `hostif/profiles/STBService/Capabilities.cpp` | — | — | no data |
| `hostif/profiles/STBService/Capabilities_Thunder.cpp` | 58.2% (149/256) | 83.3% (10/12) | `████████████░░░░░░░░` |
| `hostif/profiles/STBService/Components_AudioOutput.cpp` | — | — | no data |
| `hostif/profiles/STBService/Components_AudioOutput_Thunder.cpp` | 58.2% (160/275) | 56.5% (13/23) | `████████████░░░░░░░░` |
| `hostif/profiles/STBService/Components_DisplayDevice.cpp` | — | — | no data |
| `hostif/profiles/STBService/Components_DisplayDevice_Thunder.cpp` | 81.4% (118/145) | 77.8% (7/9) | `████████████████░░░░` |
| `hostif/profiles/STBService/Components_HDMI.cpp` | — | — | no data |
| `hostif/profiles/STBService/Components_HDMI_Thunder.cpp` | 24.9% (47/189) | 33.3% (6/18) | `█████░░░░░░░░░░░░░░░` |
| `hostif/profiles/STBService/Components_SPDIF.cpp` | — | — | no data |
| `hostif/profiles/STBService/Components_SPDIF_Thunder.cpp` | 0.0% (0/112) | 0.0% (0/13) | `░░░░░░░░░░░░░░░░░░░░` |
| `hostif/profiles/STBService/Components_VideoDecoder.cpp` | — | — | no data |
| `hostif/profiles/STBService/Components_VideoDecoder_Thunder.cpp` | 59.8% (76/127) | 42.9% (6/14) | `████████████░░░░░░░░` |
| `hostif/profiles/STBService/Components_VideoOutput.cpp` | — | — | no data |
| `hostif/profiles/STBService/Components_VideoOutput_Thunder.cpp` | 73.8% (135/183) | 55.6% (10/18) | `███████████████░░░░░` |
| `hostif/profiles/STBService/Components_XrdkEMMC.cpp` | — | — | no data |
| `hostif/profiles/STBService/Components_XrdkSDCard.cpp` | — | — | no data |
| `hostif/profiles/STBService/gtest/gtest_stbservice_libds.cpp` | — | — | no data |
| `hostif/profiles/STBService/gtest/gtest_stbservice_thunder.cpp` | — | — | no data |
| `hostif/profiles/STBService/gtest/thunder_plugin_stub.cpp` | — | — | no data |
| `hostif/profiles/StorageService/Service_Storage.cpp` | — | — | no data |
| `hostif/profiles/StorageService/Service_Storage_PhyMedium.cpp` | — | — | no data |
| `hostif/profiles/Time/Device_Time.cpp` | 61.9% (197/318) | 50.0% (18/36) | `████████████░░░░░░░░` |
| `hostif/profiles/Time/gtest/gtest_time.cpp` | — | — | no data |
| `hostif/profiles/moca/Device_MoCA_Interface.cpp` | — | — | no data |
| `hostif/profiles/moca/Device_MoCA_Interface_AssociatedDevice.cpp` | — | — | no data |
| `hostif/profiles/moca/Device_MoCA_Interface_QoS.cpp` | — | — | no data |
| `hostif/profiles/moca/Device_MoCA_Interface_QoS_FlowStats.cpp` | — | — | no data |
| `hostif/profiles/moca/Device_MoCA_Interface_Stats.cpp` | — | — | no data |
| `hostif/profiles/moca/Device_MoCA_Interface_X_RDKCENTRAL_COM_MeshTable.cpp` | — | — | no data |
| `hostif/src/IniFile.cpp` | 81.4% (35/43) | 83.3% (5/6) | `████████████████░░░░` |
| `hostif/src/gtest/gtest_src.cpp` | — | — | no data |
| `hostif/src/hostIf_main.cpp` | 52.0% (143/275) | 60.0% (6/10) | `██████████░░░░░░░░░░` |
| `hostif/src/hostIf_utils.cpp` | 55.7% (335/601) | 75.0% (42/56) | `███████████░░░░░░░░░` |
| `unittest/stubs/dm_stubs.cpp` | — | — | no data |
| `unittest/stubs/ds/libprocps.cpp` | — | — | no data |
| `unittest/stubs/file_writer.cpp` | — | — | no data |
| `unittest/stubs/iarm_stubs.cpp` | — | — | no data |
| `unittest/stubs/paramMgr.c` | — | — | no data |
| `unittest/stubs/powerctrl_stubs.cpp` | — | — | no data |
| `unittest/stubs/secure_wrapper.c` | — | — | no data |
| `unittest/stubs/telemetry_msgsender_stub.c` | — | — | no data |
| `unittest/stubs/uploadstblogs_mock.cpp` | — | — | no data |
| `unittest/stubs/wdmp-c.c` | — | — | no data |
| `unittest/stubs/wdmp_internal.c` | — | — | no data |

> Only trace records matched to source files in this module contribute to line coverage.
> Ambiguous source paths are excluded; keep source-relative paths in the tracefile.

---

## 4. Per-Behavior Coverage Detail

> Module-supplied assessment; not inferred from lcov or test counts.

> Legend — **YES**: tested by an L2 scenario | **NO**: no executable test | **PARTIAL**: subset covered

### 4.1 Boot-up and Core Services

| Behavior | Covered |
|---|:---:|
| Boot-up sequence | YES |
| Handler communications | PARTIAL (11 of 21 scenarios missing) |
| HTTP server | PARTIAL (6 of 14 scenarios missing) |
| Negative / edge cases | YES |
| General negative tests (`negative_tests.feature`) | NO |

### 4.2 WebPA and RFC

| Behavior | Covered |
|---|:---:|
| WebPA get/set | YES |
| WebPA negative / edge cases | YES |
| WebPA RDK download manager | YES |
| RFC store | YES |
| RFC store parameters | YES |
| Standard params / custom params | YES |

### 4.3 Device Data Model

| Behavior | Covered |
|---|:---:|
| Device info | YES |
| Device time | YES |
| Device IP | PARTIAL (4 fewer test definitions than scenarios; one has a conditional skip) |
| Processor / process status | YES |
| Storage service | YES |
| Ops device mgmt (logging, RPC) | YES |
| IP remote support | YES |
| Time / chrony | NO |
| Secure debug state | NO |

### 4.4 Network Profiles

| Behavior | Covered |
|---|:---:|
| IP / DHCPv4 / interface stack | YES |
| Ethernet handlers | YES |
| Ethernet (base feature) | NO |
| MoCA | YES |
| Bluetooth | YES |

### 4.5 Thunder Plugins

| Behavior | Covered |
|---|:---:|
| Account / authservice / system plugins | YES |
| Thunder negative / edge cases | YES |
| STB service plugin | PARTIAL (no feature file) |
| NetworkManager SSID / endpoint plugins | NO |
| General Thunder plugins (`thunder_plugins.feature`) | NO |

---

## 5. Scenario-to-Test Gap Analysis

| Feature File | Scenarios | Tests | Missing |
|---|:---:|:---:|:---:|
| `tr69hostif_deviceip.feature` | 9 | 5 | **4** |
| `tr69hostif_handlers_communications.feature` | 21 | 10 | **11** |
| `tr69hostif_http_server.feature` | 14 | 8 | **6** |
| `tr69hostif_rfc_store.feature` | 7 | 4 | **3** |

**Orphan tests** (no feature file):

- `tr69hostif_stbservice_thunder.py`

> Unmatched features are listed in section 2.4; counts alone do not prove behavior coverage.

---

## 6. Gap Recommendations

> Module-supplied recommendations; review when the implementation or tests change.

### Priority 1 — Must Fix

| # | Gap |
|:---:|---|
| 1 | Add tests for `tr69hostif_time_chrony.feature` (29 scenarios) |
| 2 | Add tests for `tr69hostif_negative_tests.feature` (26 scenarios) |
| 3 | Complete missing tests in `test_handlers_communications.py` (11 of 21) |
| 4 | Complete missing tests in `tr69hostif_http_server.py` (6 of 14) |

### Priority 2 — Should Fix

| # | Gap |
|:---:|---|
| 5 | Add tests for `tr69hostif_ethernet.feature` (13 scenarios) |
| 6 | Add tests for `tr69hostif_thunder_plugins.feature` (9 scenarios) |
| 7 | Add a pytest file and `run_l2.sh` entry for `tr69hostif_secure_debug_state.feature` (6 scenarios) |
| 8 | Complete the 4 missing `tr69hostif_deviceip.py` test definitions and review its conditional skip |
| 9 | Add `tr69hostif_stbservice_thunder.feature` for the existing 36 tests |

### Priority 3 — Nice to Have

| # | Gap |
|:---:|---|
| 10 | Implement and enable NetworkManager SSID / endpoint tests (15 scenarios) and re-enable them in `run_l2.sh` |
| 11 | Generate lcov line/function coverage for `tr69hostif` and populate the source module table |

---

## 7. Test Infrastructure Notes

- **Runner:** `pytest` with `--json-report`; one invocation per file from `run_l2.sh`, results in `/tmp/l2_test_report`
- **Setup:** `run_l2.sh` copies data-model XMLs, RFC configs and `mgrlist.conf`, then starts `tr69hostif -c /etc/mgrlist.conf -p 10999 -s 11999`
- **Thunder mock:** `thunder-mock-server.js` is stopped before `tr69hostif_thunder_negative_edge_cases.py`
- **Shared helpers:** `tests/helper_functions.py`, `tests/profile_helper_functions.py`, `tests/basic_constants.py`
- **Gap tooling:** `automatics/generate_test_gap_report.py` and `automatics/automatics_test_gap.sh`

---

## 8. Appendix: File Inventory

### Feature Files

| # | File | Scenarios |
|:---:|---|:---:|
| 1 | `tr69hostif_account_thunder_plugin.feature` | 2 |
| 2 | `tr69hostif_authservice_thunder_plugin.feature` | 3 |
| 3 | `tr69hostif_bluetooth.feature` | 7 |
| 4 | `tr69hostif_bootup_sequence.feature` | 18 |
| 5 | `tr69hostif_custom.feature` | 16 |
| 6 | `tr69hostif_device_info.feature` | 30 |
| 7 | `tr69hostif_deviceip.feature` | 9 |
| 8 | `tr69hostif_devicetime.feature` | 14 |
| 9 | `tr69hostif_dhcpv4.feature` | 4 |
| 10 | `tr69hostif_ethernet.feature` | 13 |
| 11 | `tr69hostif_ethernet_handlers.feature` | 30 |
| 12 | `tr69hostif_handlers_communications.feature` | 21 |
| 13 | `tr69hostif_http_server.feature` | 14 |
| 14 | `tr69hostif_interfacestack.feature` | 3 |
| 15 | `tr69hostif_ip.feature` | 33 |
| 16 | `tr69hostif_ipremotesupport.feature` | 5 |
| 17 | `tr69hostif_moca.feature` | 59 |
| 18 | `tr69hostif_negative_edge_cases.feature` | 4 |
| 19 | `tr69hostif_negative_tests.feature` | 26 |
| 20 | `tr69hostif_networkmanager_endpoint_thunder_plugin.feature` | 7 |
| 21 | `tr69hostif_networkmanager_ssid_thunder_plugin.feature` | 8 |
| 22 | `tr69hostif_opsdevicemgmt_logging.feature` | 7 |
| 23 | `tr69hostif_opsdevicemgmt_rpc.feature` | 10 |
| 24 | `tr69hostif_processor_processstatus.feature` | 9 |
| 25 | `tr69hostif_rfc_store.feature` | 7 |
| 26 | `tr69hostif_rfc_store_params.feature` | 20 |
| 27 | `tr69hostif_secure_debug_state.feature` | 6 |
| 28 | `tr69hostif_std_params.feature` | 9 |
| 29 | `tr69hostif_storageservice.feature` | 15 |
| 30 | `tr69hostif_system_thunder_plugin.feature` | 1 |
| 31 | `tr69hostif_thunder_negative_edge_cases.feature` | 3 |
| 32 | `tr69hostif_thunder_plugins.feature` | 9 |
| 33 | `tr69hostif_time_chrony.feature` | 29 |
| 34 | `tr69hostif_webpa.feature` | 16 |
| 35 | `tr69hostif_webpa_negative_edge_cases.feature` | 6 |
| 36 | `tr69hostif_webpa_rdkdlmgr.feature` | 9 |
| | **Total** | **482** |

### Test Files

| # | File | Tests |
|:---:|---|:---:|
| 1 | `test_bootup_sequence.py` | 18 |
| 2 | `test_handlers_communications.py` | 10 |
| 3 | `tr69hostif_account_thunder_plugin.py` | 2 |
| 4 | `tr69hostif_authservice_thunder_plugin.py` | 3 |
| 5 | `tr69hostif_bluetooth.py` | 35 |
| 6 | `tr69hostif_custom.py` | 42 |
| 7 | `tr69hostif_device_info.py` | 34 |
| 8 | `tr69hostif_deviceip.py` | 5 |
| 9 | `tr69hostif_devicetime.py` | 19 |
| 10 | `tr69hostif_dhcpv4.py` | 4 |
| 11 | `tr69hostif_ethernet_handlers.py` | 30 |
| 12 | `tr69hostif_http_server.py` | 8 |
| 13 | `tr69hostif_interfacestack.py` | 3 |
| 14 | `tr69hostif_ip.py` | 68 |
| 15 | `tr69hostif_ipremotesupport.py` | 5 |
| 16 | `tr69hostif_moca.py` | 63 |
| 17 | `tr69hostif_negative_edge_cases.py` | 4 |
| 18 | `tr69hostif_opsdevicemgmt_logging.py` | 7 |
| 19 | `tr69hostif_opsdevicemgmt_rpc.py` | 10 |
| 20 | `tr69hostif_processor_processstatus.py` | 9 |
| 21 | `tr69hostif_rfc_store.py` | 4 |
| 22 | `tr69hostif_rfc_store_params.py` | 20 |
| 23 | `tr69hostif_stbservice_thunder.py` | 36 |
| 24 | `tr69hostif_std_params.py` | 9 |
| 25 | `tr69hostif_storageservice.py` | 15 |
| 26 | `tr69hostif_system_thunder_plugin.py` | 2 |
| 27 | `tr69hostif_thunder_negative_edge_cases.py` | 3 |
| 28 | `tr69hostif_webpa.py` | 17 |
| 29 | `tr69hostif_webpa_negative_edge_cases.py` | 6 |
| 30 | `tr69hostif_webpa_rdkdlmgr.py` | 9 |
| | **Total** | **500** |
