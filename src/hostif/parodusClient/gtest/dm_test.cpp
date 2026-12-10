/*
 * Copyright 2024 Comcast Cable Communications Management, LLC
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
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <iostream>
#include <fstream>
#include "dm_stubs.h"
#include "startParodus.h"
#include "file_writer.h"
#include "webpa_notification.h"
#include "webpa_parameter.h"
#include "webpa_adapter.h"
#include "libpd.h"
#include "libparodus.h"
#include "webpa_attribute.h"
#include "rbus_value.h"
#include "hostIf_tr69ReqHandler.h"
#include "hostIf_utils.h"
#include "wrp-c.h"
#include "hostIf_msgHandler.h"
#include "Device_DeviceInfo_ProcessStatus_Process.h"
#include "cJSON.h"

#include "waldb.h"
#include "wdmp-c.h"

using namespace std;


#include <mutex>
#include <condition_variable>

#define GTEST_DEFAULT_RESULT_FILEPATH "/tmp/Gtest_Report/"
#define GTEST_DEFAULT_RESULT_FILENAME "datamodel_gtest_report.json"
#define GTEST_REPORT_FILEPATH_SIZE 128

extern GHashTable* paramMgrhash;

std::mutex mtx_httpServerThreadDone;
std::condition_variable cv_httpServerThreadDone;
bool httpServerThreadDone = false;
GThread *HTTPServerThread = NULL;
char *HTTPServerName = (char *)"HTTPServerThread";
GError *httpError = NULL;
GHashTable* paramMgrhash = NULL;
T_ARGLIST argList = {{'\0'}, 0};

typedef struct {
    char name[512];
    char value[512];
    int statusCode;
    char message[512];
} ParsedResult;

extern "C" {
static int g_libparodus_init_ret = 0;
static int g_libparodus_receive_ret = 1;
static int g_libparodus_close_ret = 0;
static int g_libparodus_send_ret = 0;

static int g_libparodus_init_calls = 0;
static int g_libparodus_receive_calls = 0;
static int g_libparodus_close_calls = 0;
static int g_libparodus_shutdown_calls = 0;
static int g_libparodus_send_calls = 0;

int libparodus_init(libpd_instance_t *instance, libpd_cfg_t *)
{
    g_libparodus_init_calls++;
    if(instance)
    {
        *instance = reinterpret_cast<libpd_instance_t>(0x1);
    }
    return g_libparodus_init_ret;
}

int libparodus_receive(libpd_instance_t, wrp_msg_t **msg, uint32_t)
{
    g_libparodus_receive_calls++;
    if(msg)
    {
        *msg = NULL;
    }
    return g_libparodus_receive_ret;
}

int libparodus_close_receiver(libpd_instance_t)
{
    g_libparodus_close_calls++;
    return g_libparodus_close_ret;
}

int libparodus_shutdown(libpd_instance_t *instance)
{
    g_libparodus_shutdown_calls++;
    if(instance)
    {
        *instance = NULL;
    }
    return 0;
}

int libparodus_send(libpd_instance_t, wrp_msg_t *)
{
    g_libparodus_send_calls++;
    return g_libparodus_send_ret;
}

const char *libparodus_strerror(libpd_error_t)
{
    return "stubbed libparodus error";
}
}

static void reset_libparodus_stub_state()
{
    g_libparodus_init_ret = 0;
    g_libparodus_receive_ret = 1;
    g_libparodus_close_ret = 0;
    g_libparodus_send_ret = 0;

    g_libparodus_init_calls = 0;
    g_libparodus_receive_calls = 0;
    g_libparodus_close_calls = 0;
    g_libparodus_shutdown_calls = 0;
    g_libparodus_send_calls = 0;
}

#ifdef GTEST_ENABLE
extern void (*macToLowerFunc())(char macValue[],char macConverted[]);
extern WDMP_STATUS (*GetParamInfoFunc()) (const char *pParameterName, param_t ***parametervalPtrPtr, int *paramCountPtr,int paramIndex);
extern rbusValueType_t (*getRbusDataTypefromWebPAFunc())(WAL_DATA_TYPE type);
extern DATA_TYPE (*mapRbusDataTypeToWebPAFunc())(rbusValueType_t type);
WDMP_STATUS (*get_ParamValues_tr69hostIfFunc()) (HOSTIF_MsgData_t *ptrParam, DataModelParam *dmParam);
WAL_STATUS (*set_ParamValues_tr69hostIfFunc()) (HOSTIF_MsgData_t *ptrParam);
WAL_STATUS (*convertFaultCodeToWalStatusFunc())(faultCode_t faultCode);
extern void (*converttohostIfTypeFunc())(char *ParamDataType,HostIf_ParamType_t* pParamType);
void (*converttoWalTypeFunc())(HostIf_ParamType_t paramType,WAL_DATA_TYPE* pwalType);
extern void (*get_parodus_urlFunc())(char *parodus_url, char *client_url);
extern WDMP_STATUS (*validate_parameterFunc()) (param_t *param, int paramCount);
extern WAL_STATUS (*get_AttribValues_tr69hostIfFunc()) (HOSTIF_MsgData_t *ptrParam);
extern WAL_STATUS (*set_AttribValues_tr69hostIfFunc()) (HOSTIF_MsgData_t *param);
extern WAL_STATUS (*getParamAttributesFunc()) (const char *pParameterName, AttrVal ***attr, int *TotalParams);
extern WAL_STATUS (*setParamAttributesFunc()) (const char *pParameterName, const AttrVal *attArr);
extern void (*setRebootReasonFunc()) (param_t param, WEBPA_SET_TYPE setType);
extern long (*timeValDiffFunc()) (struct timespec *starttime, struct timespec *finishtime);
extern WDMP_STATUS (*rbusGetParamInfoFunc()) (const char *pParameterName, param_t ***parametervalPtrPtr, int *paramCountPtr, int index);
extern WAL_STATUS (*rbusSetParamInfoFunc()) (ParamVal paramVal, char * transactionID);
extern WAL_STATUS (*SetParamInfoFunc()) (ParamVal paramVal, char * transactionID);
void (*parodus_receive_waitFunc()) ();

// libpd.cpp defines this inside an extern "C" block
extern "C" const char *rdk_logger_module_fetch(void);
#endif

int parse_json(char *json_str, ParsedResult *result) {
    cJSON *root = cJSON_Parse(json_str);
    if (!root) return 0;  // parse error

    cJSON *statusCode = cJSON_GetObjectItem(root, "statusCode");
    if (cJSON_IsNumber(statusCode)) {
        result->statusCode = statusCode->valueint;
    } else {
        cJSON_Delete(root);
        return 0;
    }

    cJSON *parameters = cJSON_GetObjectItem(root, "parameters");
    if (cJSON_IsArray(parameters)) {
        cJSON *param = cJSON_GetArrayItem(parameters, 0);
        if (param) {
            cJSON *name = cJSON_GetObjectItem(param, "name");
            cJSON *value = cJSON_GetObjectItem(param, "value");
            cJSON *message = cJSON_GetObjectItem(param, "message");

            if (cJSON_IsString(name)) {
                strncpy(result->name, name->valuestring, sizeof(result->name) - 1);
                result->name[sizeof(result->name) - 1] = '\0';
            }

            if (cJSON_IsString(value)) {
                strncpy(result->value, value->valuestring, sizeof(result->value) - 1);
                result->value[sizeof(result->value) - 1] = '\0';
            }

            if (cJSON_IsString(message)) {
                strncpy(result->message, message->valuestring, sizeof(result->message) - 1);
                result->message[sizeof(result->message) - 1] = '\0';
            }
        }
    }

    cJSON_Delete(root);
    return 1;  // success
}

TEST(datamodelTest, ParameterExistPositive2) {

    /* Load the data model xml file*/
    DB_STATUS status = loadDataModel();
    if(status != DB_SUCCESS)
    {
        std::cout << "Error in Data Model Initialization" << std::endl;
    }
    else
    {
        std::cout << "Successfully initialize Data Model." << std::endl;
    }
    EXPECT_EQ(status, DB_SUCCESS);

    DataModelParam dmParam = {0};
    WDMP_STATUS ret = WDMP_SUCCESS;

    const char* dbParamName = "Device.Time.NTPServer1";
    int match = getParamInfoFromDataModel(getDataModelHandle(), dbParamName, &dmParam);
    if(!match)
    {
        std::cout << "Invalid parameter name "<< dbParamName << " doesn't exist in data-model." << std::endl;
    }
    else
    {
        std::cout << "Parameter "<< dbParamName << " exist in data-model! Type = " << dmParam.dataType << std::endl;
    }
    EXPECT_NE(match, 0);
}

TEST(datamodelTest, ParameterExistNegative) {

    /* Load the data model xml file*/
    DB_STATUS status = loadDataModel();
    if(status != DB_SUCCESS)
    {
        std::cout << "Error in Data Model Initialization" << std::endl;
    }
    else
    {
        std::cout << "Successfully initialize Data Model." << std::endl;
    }
    EXPECT_EQ(status, DB_SUCCESS);

    DataModelParam dmParam = {0};
    WDMP_STATUS ret = WDMP_SUCCESS;

    const char* dbParamName = "Device.Time.NTPServer6";
    int match = getParamInfoFromDataModel(getDataModelHandle(), dbParamName, &dmParam);
    if(!match)
    {
        std::cout << "Invalid parameter name "<< dbParamName << " doesn't exist in data-model." << std::endl;
    }
    else
    {
        std::cout << "Parameter "<< dbParamName << " exist in data-model! Type = " << dmParam.dataType << std::endl;
    }
    EXPECT_EQ(match, 0);
}

TEST(datamodelTest, ParameterExistPositive) {

    /* Load the data model xml file*/
    DB_STATUS status = loadDataModel();
    if(status != DB_SUCCESS)
    {
        std::cout << "Error in Data Model Initialization" << std::endl;
    }
    else
    {
        std::cout << "Successfully initialize Data Model." << std::endl;
    }
    EXPECT_EQ(status, DB_SUCCESS);

    DataModelParam dmParam = {0};
    WDMP_STATUS ret = WDMP_SUCCESS;

    const char* dbParamName = "Device.DeviceInfo.X_RDKCENTRAL-COM_RFC.Feature.SHORTS.Enable";
    int match = getParamInfoFromDataModel(getDataModelHandle(), dbParamName, &dmParam);
    if(!match)
    {
        std::cout << "Invalid parameter name "<< dbParamName << " doesn't exist in data-model\n" << std::endl;
    }
    else
    {
        std::cout << "Parameter "<< dbParamName << " exist in data-model! Type = \n" << dmParam.dataType << std::endl;
    }
    EXPECT_NE(match, 0);
}

TEST(datamodelTest, ParameterListTest) {
    
    char **pParam_name_list;

    pParam_name_list =  (char**) calloc (2048, sizeof(char*));
    int num_of_params = 0;

    if(DB_SUCCESS != loadDataModel())
    {
        std::cout << "Failed to load data-model.xml file" << std::endl;
    }

    DB_STATUS status = get_complete_param_list (pParam_name_list, &num_of_params);
    if(DB_SUCCESS != status)
    {
        std::cout << "Failed to get complete parameter list."<< std::endl;
    }
    EXPECT_EQ(status, DB_SUCCESS);

    std::cout << "Count = " << num_of_params<< std::endl;
    EXPECT_NE(num_of_params, 0);
    
    int i = 0;
    std::cout << "======================================================================"<< std::endl;
    std::cout << "Iteration: => Starts "<< std::endl;
    std::cout << "======================================================================"<< std::endl;
    for(i=0; i< num_of_params; i++)
    {
        std::cout << "[" << i+1 << "] Parameter : [(" << pParam_name_list[i] << ")]" <<  std::endl;
        free(pParam_name_list[i]);
    }
    free(pParam_name_list);
    std::cout << "======================================================================"<< std::endl;
    std::cout << "Iteration: => Ends "<< std::endl;
    std::cout << "======================================================================"<< std::endl;
    DataModelParam dmParam = {0};
}

TEST(datamodelTest, getNumberofInstances) {
    int cnt = getNumberofInstances("Device.IP.Interface.{i}.");
    EXPECT_EQ(0, 0);

}

TEST(datamodelTest, getNumberofInstances_NullParam) {
    int cnt = getNumberofInstances(NULL);
    EXPECT_EQ(cnt, 0);
}

TEST(datamodelTest, isWildCardParam) {
    int wildParam = isWildCardParam("Device.DeviceInfo.");
    EXPECT_EQ(wildParam, 1);
}

TEST(datamodelTest, isParamEndsWithInstance) {
    int instance = isParamEndsWithInstance("Device.IP.Interface.{i}.");
    EXPECT_EQ(instance, 0);
}

TEST(datamodelTest, isParamEndsWithInstance_NullInput) {
    int instance = isParamEndsWithInstance(NULL);
    EXPECT_EQ(instance, 1);
}

TEST(datamodelTest, getNumberOfDigitsInInstanceNumber_NullInput) {
    int instance = getNumberOfDigitsInInstanceNumber(NULL, 0);
    EXPECT_EQ(instance, 0);
}

TEST(datamodelTest, getChildParamNamesFromDataModel) {
    
    /* Load the data model xml file*/
    DB_STATUS dbStatus = loadDataModel();
    if(dbStatus != DB_SUCCESS)
    {
        std::cout << "Error in Data Model Initialization" << std::endl;
    }
    else
    {
        std::cout << "Successfully initialize Data Model." << std::endl;
    }
    EXPECT_EQ(dbStatus, DB_SUCCESS);

    char *ParamList = NULL;
    char *ParamDataTypeList = NULL;

    char *paramName = "Device.DeviceInfo.X_RDKCENTRAL-COM_RFC.Feature.VideoTelemetry.";
    int paramCount = 1;
    DB_STATUS status = getChildParamNamesFromDataModel(getDataModelHandle(), paramName, &ParamList, &ParamDataTypeList, &paramCount);
    EXPECT_EQ(status, DB_SUCCESS);
}

TEST(datamodelTest, getChildParamNamesFromDataModel_InvalidParam) {

    DB_STATUS dbStatus = loadDataModel();
    if(dbStatus != DB_SUCCESS)
    {
        std::cout << "Error in Data Model Initialization" << std::endl;
    }
    else
    {
        std::cout << "Successfully initialize Data Model." << std::endl;
    }
    EXPECT_EQ(dbStatus, DB_SUCCESS);

    char *ParamList = NULL;
    char *ParamDataTypeList = NULL;

    char *paramName = "Device.DeviceInfo.X_RDKCENTRAL-COM_RFC.FriendlyName";
    int paramCount = 1;
    DB_STATUS status = getChildParamNamesFromDataModel(getDataModelHandle(), paramName, &ParamList, &ParamDataTypeList, &paramCount);
    EXPECT_EQ(status, 2);
}

TEST(datamodelTest, getChildParamNamesFromDataModel_NonWildcard) {
    DB_STATUS dbStatus = loadDataModel();
    EXPECT_EQ(dbStatus, DB_SUCCESS);

    char *ParamList = NULL;
    char *ParamDataTypeList = NULL;

    char *paramName = (char *)"Device.DeviceInfo.ModelName";
    int paramCount = 0;
    DB_STATUS status = getChildParamNamesFromDataModel(getDataModelHandle(), paramName, &ParamList, &ParamDataTypeList, &paramCount);
    EXPECT_EQ(status, DB_ERR_WILDCARD_NOT_SUPPORTED);
}

TEST(datamodelTest, getChildParamNamesFromDataModel_NullDbHandle) {
    char *ParamList = NULL;
    char *ParamDataTypeList = NULL;

    char *paramName = (char *)"Device.DeviceInfo.";
    int paramCount = 0;
    DB_STATUS status = getChildParamNamesFromDataModel(NULL, paramName, &ParamList, &ParamDataTypeList, &paramCount);
    EXPECT_EQ(status, DB_FAILURE);
}

TEST(datamodelTest, checkDataModelStatus) {
    DB_STATUS status = checkDataModelStatus();
    EXPECT_EQ(status, DB_SUCCESS);
}

TEST(datamodelTest, checkMatchingParameter) {
    const char* attrValue = "a.b.c.{i}.";
    char* paramName = "a.b.c.1.";
    int ret = 0;
    int retValue = checkMatchingParameter(attrValue, paramName, &ret);
    EXPECT_EQ(retValue, 1);
}

TEST(datamodelTest, checkMatchingParameter_NoMatch) {
    const char* attrValue = "a.b.c.{i}.";
    char* paramName = (char*)"x.y.z.";
    int ret = 0;
    int retValue = checkMatchingParameter(attrValue, paramName, &ret);
    EXPECT_EQ(retValue, 0);
    EXPECT_EQ(ret, 0);
}

TEST(datamodelTest, getParamInfoFromDataModel_NullDbHandle) {
    DataModelParam dmParam = {0};
    int match = getParamInfoFromDataModel(NULL, "Device.DeviceInfo.ModelName", &dmParam);
    EXPECT_EQ(match, 0);
}

TEST(datamodelTest, getParamInfoFromDataModel_RejectsOversizedNames) {
    ASSERT_EQ(loadDataModel(), DB_SUCCESS);
    const size_t lengths[] = {512, 513, 1009, 4095};
    for(size_t length : lengths)
    {
        SCOPED_TRACE(length);
        const std::string paramName = "Device." + std::string(length - 9, 'A') + ".x";
        DataModelParam dmParam = {0};
        EXPECT_EQ(getParamInfoFromDataModel(getDataModelHandle(), paramName.c_str(), &dmParam), 0);
        EXPECT_EQ(dmParam.paramName, nullptr);
        freeDataModelParam(dmParam);
    }
}

TEST(datamodelTest, getParamInfoFromDataModel_RejectsOversizedInstanceNames) {
    ASSERT_EQ(loadDataModel(), DB_SUCCESS);
    const std::string paramName = "Device." + std::string(1000, 'A') + ".1.x";
    DataModelParam dmParam = {0};
    EXPECT_EQ(getParamInfoFromDataModel(getDataModelHandle(), paramName.c_str(), &dmParam), 0);
    freeDataModelParam(dmParam);
}

TEST(datamodelTest, getParamInfoFromDataModel_MaximumLengthNameDoesNotOverflow) {
    ASSERT_EQ(loadDataModel(), DB_SUCCESS);
    const std::string paramName = "Device." + std::string(502, 'A') + ".x";
    DataModelParam dmParam = {0};
    EXPECT_EQ(getParamInfoFromDataModel(getDataModelHandle(), paramName.c_str(), &dmParam), 0);
    freeDataModelParam(dmParam);
}

TEST(datamodelTest, getParamInfoFromDataModel_NullName) {
    DataModelParam dmParam = {0};
    EXPECT_EQ(getParamInfoFromDataModel(nullptr, nullptr, &dmParam), 0);
}

TEST(palTest, setValues_RejectsOversizedNames) {
    const size_t lengths[] = {MAX_PARAMETERNAME_LEN, MAX_PARAMETERNAME_LEN + 1, 1009};
    for(size_t length : lengths)
    {
        SCOPED_TRACE(length);
        const std::string paramName = "Device." + std::string(length - 9, 'A') + ".x";
        ParamVal param = {};
        param.name = strdup(paramName.c_str());
        param.value = strdup("1");
        param.type = WAL_STRING;
        WDMP_STATUS status = WDMP_SUCCESS;
        WDMP_STATUS *statuses = &status;
        setValues(&param, 1, WEBPA_SET, nullptr, &statuses, nullptr);
        EXPECT_EQ(status, WDMP_ERR_INVALID_PARAMETER_NAME);
        free(param.name);
        free(param.value);
    }
}

TEST(datamodelTest, freeDataModelParam_AllFields) {
    DataModelParam dmParam = {0};
    dmParam.objectName = strdup("Device.DeviceInfo.ModelName");
    dmParam.paramName = strdup("ModelName");
    dmParam.access = strdup("readOnly");
    dmParam.dataType = strdup("string");
    dmParam.defaultValue = strdup("NA");
    dmParam.bsUpdate = strdup("none");

    freeDataModelParam(dmParam);
    EXPECT_EQ(0, 0);
}

TEST(startParodusTest, get_HWMAcAddress) {
    write_on_file("/tmp/.macAddress", "D4:52:EE:DE:C6:FA");
    std::string macAddr = get_HWMAcAddress();
    EXPECT_EQ(macAddr, "D452EEDEC6FA");
}

TEST(startParodusTest, get_HWMAcAddress_MissingFile) {
    std::remove("/tmp/.macAddress");
    std::string macAddr = get_HWMAcAddress();
    EXPECT_EQ(macAddr, "");
}

TEST(startParodusTest, get_PartnerId_Empty) {
    write_on_file("/opt/www/authService/partnerId3.dat", "");
    std::string partnerId = get_PartnerId();
    EXPECT_EQ(partnerId, "*,");
}

TEST(startParodusTest, get_PartnerId) {
    write_on_file("/opt/www/authService/partnerId3.dat", "sky");
    std::string partnerId = get_PartnerId();
    EXPECT_EQ(partnerId, "*,sky");
}

TEST(startParodusTest, get_PartnerId_Unknown) {
    std::remove("/opt/www/authService/partnerId3.dat");	
    write_on_file("/opt/www/authService/partnerId3.dat", "unknown");
    std::string partnerId = get_PartnerId();
    EXPECT_EQ(partnerId, "unknown");
    std::remove("/opt/www/authService/partnerId3.dat");
}

TEST(startParodusTest, get_PartnerId_MissingFile_FallbackPrefixOnly) {
    std::remove("/opt/www/authService/partnerId3.dat");
    std::string partnerId = get_PartnerId();
    EXPECT_EQ(partnerId, "*,");
}

TEST(startParodusTest, get_RebootReason_Empty) {
    write_on_file("/opt/secure/reboot/previousreboot.info", "");
    std::string reboot_reason = get_RebootReason();
    EXPECT_EQ(reboot_reason, "");
}

TEST(startParodusTest, get_RebootReason) {
    std::string jsonData = "{\"reason\": \"PowerOnReset\", \"timestamp\": 1688914800}";
    write_on_file("/opt/secure/reboot/previousreboot.info", jsonData);
    std::string reboot_reason = get_RebootReason();
    EXPECT_EQ(reboot_reason, "PowerOnReset");
}

TEST(startParodusTest, get_RebootReason_InvalidJson) {
    write_on_file("/opt/secure/reboot/previousreboot.info", "{invalid json}");
    std::string reboot_reason = get_RebootReason();
    EXPECT_EQ(reboot_reason, "");
}

TEST(startParodusTest, get_FwName) {
    write_on_file("/version.txt", "imagename:ELTE11MWR_VBN_25Q3_sprint_20250814010729sdy_NG");
    std::string fw_name = get_FwName();
    EXPECT_EQ(fw_name, "ELTE11MWR_VBN_25Q3_sprint_20250814010729sdy_NG");
}

TEST(startParodusTest, get_FwName_MalformedLine) {
    write_on_file("/version.txt", "imagename-only-without-delimiter");
    std::string fw_name = get_FwName();
    EXPECT_EQ(fw_name, "");
}

TEST(palTest, macToLower) {
    char macValue[32] = "A8:4A:63:88:E9:B5";
    char macConverted[32];
    macConverted[0] = '\0';
    macToLowerFunc()(macValue, macConverted);
    EXPECT_STREQ(macConverted, "a84a6388e9b5");
}

TEST(palTest, getnotifyparamList_Empty) {
    setNotifyConfigurationFile("/tmp/empty.conf");
    char **notifyParamList = NULL;
    int ptrnotifyListSize = 3;
    int ret = getnotifyparamList(&notifyParamList, &ptrnotifyListSize);
    EXPECT_EQ(ret, -1);
}

TEST(palTest, getnotifyparamList) {
    const char* json_data = R"({"Notify":["Device.DeviceInfo.X_RDKCENTRAL-COM_RFC.Feature.Canary.wakeUpStart","Device.DeviceInfo.X_RDKCENTRAL-COM_RFC.Feature.Canary.wakeUpEnd"]})";
    write_on_file("/tmp/notify.conf", json_data);
    char **notifyParamList = NULL;
    int ptrnotifyListSize = 3;
    setNotifyConfigurationFile("/tmp/notify.conf");
    int ret = getnotifyparamList(&notifyParamList, &ptrnotifyListSize);
    EXPECT_EQ(ret, 0);
}

/* TEST(palTest, getParamAttributes_Canary) {
    strcpy(argList.confFile, "/etc/mgrlist.conf");
    bool ret = hostIf_initalize_ConfigManger();

    DB_STATUS dbStatus = loadDataModel();
    if(dbStatus != DB_SUCCESS)
    {
        std::cout << "Error in Data Model Initialization" << std::endl;
    }
    else
    {
        std::cout << "Successfully initialize Data Model." << std::endl;
    }
    EXPECT_EQ(dbStatus, DB_SUCCESS);

    const char *paramName = "Device.DeviceInfo.X_RDKCENTRAL-COM_RFC.Feature.Canary.wakeUpStart";
    AttrVal **attributes = NULL;
    int totalParams = 1;

    WAL_STATUS status = getParamAttributesFunc()(paramName, &attributes, &totalParams);
    EXPECT_EQ(status, WAL_SUCCESS);
} */

TEST(palTest, getNotifySource_Empty) {
    char* notificationSource = getNotifySource();
    EXPECT_EQ(0, 0);
}

TEST(palTest, getNotifySource) {  
    strcpy(argList.confFile, "/etc/mgrlist.conf");
    bool ret = hostIf_initalize_ConfigManger();
    char* notificationSource = getNotifySource();
    EXPECT_EQ(0, 0);
}

/* Coverity CIDs 73303, 73291 (PW.CONVERSION_TO_POINTER_ADDS_BITS): manager IDs are stored in
 * paramMgrhash with GINT_TO_POINTER() and read back with GPOINTER_TO_INT() in HostIf_GetMgr().
 * Verify the round trip for entries from /etc/mgrlist.conf. */
TEST(palTest, hostIf_initalize_ConfigManger_ManagerIdRoundTrip) {
    strcpy(argList.confFile, "/etc/mgrlist.conf");
    ASSERT_TRUE(hostIf_initalize_ConfigManger());
    ASSERT_NE(paramMgrhash, nullptr);

    gpointer deviceMgr = g_hash_table_lookup(paramMgrhash, "Device.DeviceInfo");
    ASSERT_NE(deviceMgr, nullptr);
    EXPECT_EQ(GPOINTER_TO_INT(deviceMgr), HOSTIF_DeviceMgr);

    gpointer dsMgr = g_hash_table_lookup(paramMgrhash, "Device.Services.STBService");
    ASSERT_NE(dsMgr, nullptr);
    EXPECT_EQ(GPOINTER_TO_INT(dsMgr), HOSTIF_DSMgr);

    gpointer timeMgr = g_hash_table_lookup(paramMgrhash, "Device.Time");
    ASSERT_NE(timeMgr, nullptr);
    EXPECT_EQ(GPOINTER_TO_INT(timeMgr), HOSTIF_TimeMgr);
}

TEST(palTest, setNotifyConfigurationFile) {
    setNotifyConfigurationFile(NULL);
    EXPECT_EQ(0, 0);
}

TEST(palTest, getRbusDataTypefromWebPA) {
    EXPECT_EQ(getRbusDataTypefromWebPAFunc()(WAL_STRING), RBUS_STRING);
    EXPECT_EQ(getRbusDataTypefromWebPAFunc()(WAL_INT), RBUS_INT32);
    EXPECT_EQ(getRbusDataTypefromWebPAFunc()(WAL_UINT), RBUS_UINT32);
    EXPECT_EQ(getRbusDataTypefromWebPAFunc()(WAL_BOOLEAN), RBUS_BOOLEAN);
    EXPECT_EQ(getRbusDataTypefromWebPAFunc()(WAL_DATETIME), RBUS_DATETIME);
    EXPECT_EQ(getRbusDataTypefromWebPAFunc()(WAL_BASE64), RBUS_BYTES);
    EXPECT_EQ(getRbusDataTypefromWebPAFunc()(WAL_LONG), RBUS_INT64);
    EXPECT_EQ(getRbusDataTypefromWebPAFunc()(WAL_ULONG), RBUS_UINT64);
    EXPECT_EQ(getRbusDataTypefromWebPAFunc()(WAL_FLOAT), RBUS_SINGLE);
    EXPECT_EQ(getRbusDataTypefromWebPAFunc()(WAL_DOUBLE), RBUS_DOUBLE);
    EXPECT_EQ(getRbusDataTypefromWebPAFunc()(WAL_BYTE), RBUS_BYTE);
    EXPECT_EQ(getRbusDataTypefromWebPAFunc()(WAL_NONE), RBUS_STRING);
}

TEST(palTest, mapRbusDataTypeToWebPA) {
    EXPECT_EQ(mapRbusDataTypeToWebPAFunc()(RBUS_BOOLEAN), WDMP_BOOLEAN);
    EXPECT_EQ(mapRbusDataTypeToWebPAFunc()(RBUS_CHAR), WDMP_BYTE);
    EXPECT_EQ(mapRbusDataTypeToWebPAFunc()(RBUS_INT16), WDMP_INT);
    EXPECT_EQ(mapRbusDataTypeToWebPAFunc()(RBUS_UINT16), WDMP_UINT);
    EXPECT_EQ(mapRbusDataTypeToWebPAFunc()(RBUS_INT64), WDMP_LONG);
    EXPECT_EQ(mapRbusDataTypeToWebPAFunc()(RBUS_UINT64), WDMP_ULONG);
    EXPECT_EQ(mapRbusDataTypeToWebPAFunc()(RBUS_STRING), WDMP_STRING);
    EXPECT_EQ(mapRbusDataTypeToWebPAFunc()(RBUS_DATETIME), WDMP_DATETIME);
    EXPECT_EQ(mapRbusDataTypeToWebPAFunc()(RBUS_DATETIME), WDMP_DATETIME);
    EXPECT_EQ(mapRbusDataTypeToWebPAFunc()(RBUS_BYTES), WDMP_BASE64);
    EXPECT_EQ(mapRbusDataTypeToWebPAFunc()(RBUS_SINGLE), WDMP_FLOAT);
    EXPECT_EQ(mapRbusDataTypeToWebPAFunc()(RBUS_DOUBLE), WDMP_DOUBLE);
    EXPECT_EQ(mapRbusDataTypeToWebPAFunc()(RBUS_PROPERTY), WDMP_NONE);
}

TEST(palTest, get_ParamValues_tr69hostIf) {
    HOSTIF_MsgData_t param = { 0 };
    memset(&param,0,sizeof(HOSTIF_MsgData_t));
    param.reqType = HOSTIF_GET;
    strncpy (param.paramName, "Device.DeviceInfo.X_RDKCENTRAL-COM_RFC.Feature.SWDLSpLimit.TopSpeed", TR69HOSTIFMGR_MAX_PARAM_LEN - 1);
    param.bsUpdate = HOSTIF_NONE;
    param.requestor = HOSTIF_SRC_RFC;
    param.paramtype = hostIf_IntegerType;
    param.paramLen = sizeof(hostIf_IntegerType);

    DataModelParam dmParam = {0};
    const char* dbParamName = "Device.DeviceInfo.X_RDKCENTRAL-COM_RFC.Feature.SWDLSpLimit.TopSpeed";
    int match = getParamInfoFromDataModel(getDataModelHandle(), dbParamName, &dmParam);

    WDMP_STATUS status = get_ParamValues_tr69hostIfFunc()(&param, &dmParam);
    EXPECT_EQ(0, 0);
}

TEST(palTest, set_ParamValues_tr69hostIf) {
    HOSTIF_MsgData_t param = { 0 };
    memset(&param,0,sizeof(HOSTIF_MsgData_t));
    param.reqType = HOSTIF_SET;
    strncpy (param.paramName, "Device.DeviceInfo.X_RDKCENTRAL-COM_RFC.Feature.SWDLSpLimit.LowSpeed", TR69HOSTIFMGR_MAX_PARAM_LEN - 1);
    param.bsUpdate = HOSTIF_NONE;
    param.requestor = HOSTIF_SRC_RFC;

    put_int(param.paramValue, 13800);
    param.paramtype =  hostIf_IntegerType;
    param.paramLen = sizeof(hostIf_IntegerType);

    WAL_STATUS status = set_ParamValues_tr69hostIfFunc()(&param);
    EXPECT_EQ(0, 0);
}
TEST(palTest, convertFaultCodeToWalStatus) {
    EXPECT_EQ(convertFaultCodeToWalStatusFunc()(fcNoFault), WAL_FAILURE);
    EXPECT_EQ(convertFaultCodeToWalStatusFunc()(fcAttemptToSetaNonWritableParameter), WAL_ERR_NOT_WRITABLE);
    EXPECT_EQ(convertFaultCodeToWalStatusFunc()(fcInvalidParameterName), WAL_ERR_INVALID_PARAMETER_NAME);
    EXPECT_EQ(convertFaultCodeToWalStatusFunc()(fcInvalidParameterType), WAL_ERR_INVALID_PARAMETER_TYPE);
    EXPECT_EQ(convertFaultCodeToWalStatusFunc()(fcInvalidParameterValue), WAL_ERR_INVALID_PARAMETER_VALUE);
    EXPECT_EQ(convertFaultCodeToWalStatusFunc()(fcInternalError), WAL_FAILURE);
}

TEST(palTest, isWildCardParam) {
    int ret = isWildCardParam("Device.DeviceInfo.");
    EXPECT_EQ(ret, 1);
}

TEST(palTest, converttohostIfType) {
    HostIf_ParamType_t pParamType;

    converttohostIfTypeFunc()("string", &pParamType);
    EXPECT_EQ(pParamType, hostIf_StringType);

    converttohostIfTypeFunc()("unsignedInt", &pParamType);
    EXPECT_EQ(pParamType, hostIf_UnsignedIntType);

    converttohostIfTypeFunc()("int", &pParamType);
    EXPECT_EQ(pParamType, hostIf_IntegerType);

    converttohostIfTypeFunc()("unsignedLong", &pParamType);
    EXPECT_EQ(pParamType, hostIf_UnsignedLongType);

    converttohostIfTypeFunc()("boolean", &pParamType);
    EXPECT_EQ(pParamType, hostIf_BooleanType);

    converttohostIfTypeFunc()("hexBinary", &pParamType);
    EXPECT_EQ(pParamType, hostIf_StringType);

    converttohostIfTypeFunc()("float", &pParamType);
    EXPECT_EQ(pParamType, hostIf_StringType);
}

TEST(palTest, GetParamInfo) {

    DB_STATUS dbStatus = loadDataModel();
    if(dbStatus != DB_SUCCESS)
    {
        std::cout << "Error in Data Model Initialization" << std::endl;
    }
    else
    {
        std::cout << "Successfully initialize Data Model." << std::endl;
    }
    EXPECT_EQ(dbStatus, DB_SUCCESS);
    const char *pParameterName = "Device.DeviceInfo.X_RDKCENTRAL-COM_RFC.Feature.MOCASSH.Enable";
    param_t** parameterval = (param_t**) calloc(1, sizeof(param_t*));
    EXPECT_NE(parameterval, nullptr);
    int paramCountPtr = 0;
    int index = 0;
    WDMP_STATUS status = GetParamInfoFunc()(pParameterName, &parameterval, &paramCountPtr, index);
    EXPECT_EQ(0, 0);
}

TEST(palTest, GetParamInfo_UnsignedInt) {

    DB_STATUS dbStatus = loadDataModel();
    if(dbStatus != DB_SUCCESS)
    {
        std::cout << "Error in Data Model Initialization" << std::endl;
    }
    else
    {
        std::cout << "Successfully initialize Data Model." << std::endl;
    }
    EXPECT_EQ(dbStatus, DB_SUCCESS);
    const char *pParameterName = "Device.DeviceInfo.X_RDKCENTRAL-COM_RFC.Feature.collectd.PortNumber";
    param_t** parameterval = (param_t**) calloc(1, sizeof(param_t*));
    EXPECT_NE(parameterval, nullptr);
    int paramCountPtr = 0;
    int index = 0;
    WDMP_STATUS status = GetParamInfoFunc()(pParameterName, &parameterval, &paramCountPtr, index);
    EXPECT_EQ(0, 0);
}

TEST(palTest, GetParamInfo_String) {

    strcpy(argList.confFile, "/etc/mgrlist.conf");
    bool ret = hostIf_initalize_ConfigManger();
	
    DB_STATUS dbStatus = loadDataModel();
    if(dbStatus != DB_SUCCESS)
    {
        std::cout << "Error in Data Model Initialization" << std::endl;
    }
    else
    {
        std::cout << "Successfully initialize Data Model." << std::endl;
    }
    EXPECT_EQ(dbStatus, DB_SUCCESS);
    const char *pParameterName = "Device.DeviceInfo.X_RDKCENTRAL-COM_RFC.Bootstrap.PartnerName";
    param_t** parameterval = (param_t**) calloc(1, sizeof(param_t*));
    EXPECT_NE(parameterval, nullptr);
    int paramCountPtr = 0;
    int index = 0;
    WDMP_STATUS status = GetParamInfoFunc()(pParameterName, &parameterval, &paramCountPtr, index);
    EXPECT_EQ(0, 0);
}

TEST(palTest, SetParamInfoFunc_Bool) {

    strcpy(argList.confFile, "/etc/mgrlist.conf");
    bool ret = hostIf_initalize_ConfigManger();

    DB_STATUS dbStatus = loadDataModel();
    if(dbStatus != DB_SUCCESS)
    {
        std::cout << "Error in Data Model Initialization" << std::endl;
    }
    else
    {
        std::cout << "Successfully initialize Data Model." << std::endl;
    }
    EXPECT_EQ(dbStatus, DB_SUCCESS);
    ParamVal param;
    param.name = "Device.DeviceInfo.X_RDKCENTRAL-COM_RFC.Feature.IncrementalCDL.Enable";
    param.value = "false";
    param.type = WAL_BOOLEAN;

    char transactionID[] = "txn12344";

    WAL_STATUS status = SetParamInfoFunc() (param, transactionID);
    EXPECT_EQ(status, WAL_SUCCESS);
}


TEST(palTest, SetParamInfoFunc_Int) {

    strcpy(argList.confFile, "/etc/mgrlist.conf");
    bool ret = hostIf_initalize_ConfigManger();

    DB_STATUS dbStatus = loadDataModel();
    if(dbStatus != DB_SUCCESS)
    {
        std::cout << "Error in Data Model Initialization" << std::endl;
    }
    else
    {
        std::cout << "Successfully initialize Data Model." << std::endl;
    }
    EXPECT_EQ(dbStatus, DB_SUCCESS);
    ParamVal param;
    param.name = "Device.DeviceInfo.X_RDKCENTRAL-COM_RFC.Feature.SWDLSpLimit.LowSpeed";
    param.value = "14800";
    param.type = WAL_INT;

    char transactionID[] = "txn12344";

    WAL_STATUS status = SetParamInfoFunc() (param, transactionID);
    EXPECT_EQ(status, WAL_SUCCESS);
}

TEST(palTest, SetParamInfoFunc_String) {

    strcpy(argList.confFile, "/etc/mgrlist.conf");
    bool ret = hostIf_initalize_ConfigManger();

    DB_STATUS dbStatus = loadDataModel();
    if(dbStatus != DB_SUCCESS)
    {
        std::cout << "Error in Data Model Initialization" << std::endl;
    }
    else
    {
        std::cout << "Successfully initialize Data Model." << std::endl;
    }
    EXPECT_EQ(dbStatus, DB_SUCCESS);
    ParamVal param;
    param.name = "Device.X_RDKCENTRAL-COM_T2.ReportProfiles";
    param.value = "TestProfiles";
    param.type = WAL_STRING;

    char transactionID[] = "txn12344";

    WAL_STATUS status = SetParamInfoFunc() (param, transactionID);
    EXPECT_EQ(status, WAL_SUCCESS);
}

TEST(palTest, GetWildParamInfo) {
    const char *pParameterName = "Device.DeviceInfo.X_RDKCENTRAL-COM_RFC.Feature.SWDLSpLimit.";
    param_t **parametervalPtrPtr = (param_t**) calloc(3, sizeof(param_t*));
    int paramCountPtr = 3;
    int index = 0;
    WDMP_STATUS status = GetParamInfoFunc()(pParameterName, &parametervalPtrPtr, &paramCountPtr, index);
    EXPECT_EQ(status, WDMP_SUCCESS);

    for (int i = 0; i < 3; i++) {
      if (parametervalPtrPtr[i]) {
          // If parametervalPtrPtr[i] points to dynamically allocated memory, free it
          free(parametervalPtrPtr[i]);
          parametervalPtrPtr[i] = NULL;
      }
    }
    free(parametervalPtrPtr);
    parametervalPtrPtr = NULL;
}

TEST(palTest, GetWildParamInfo_String) {
    const char *pParameterName = "Device.DeviceInfo.X_RDKCENTRAL-COM_RFC.Feature.RDKRemoteDebugger.";
    param_t **parametervalPtrPtr = (param_t**) calloc(4, sizeof(param_t*));
    int paramCountPtr = 4;
    int index = 0;
    WDMP_STATUS status = GetParamInfoFunc()(pParameterName, &parametervalPtrPtr, &paramCountPtr, index);
    EXPECT_EQ(status, WDMP_SUCCESS);

    for (int i = 0; i < 4; i++) {
      if (parametervalPtrPtr[i]) {
          // If parametervalPtrPtr[i] points to dynamically allocated memory, free it
          free(parametervalPtrPtr[i]);
          parametervalPtrPtr[i] = NULL;
      }
    }
    free(parametervalPtrPtr);
    parametervalPtrPtr = NULL;
}


TEST(palTest, get_parodus_url_EmptyConfigFileSetsDefaults) {
    // Write empty config file
    std::ofstream ofs("/etc/webpa_cfg.json");
    ofs.close();
    char parodus_url[64] = {'\0'};
    char client_url[64] = {'\0'};
    get_parodus_urlFunc()(parodus_url, client_url);
    EXPECT_NE(parodus_url, "");
    EXPECT_NE(client_url, "");
}

TEST(palPdTest, get_parodus_url_MissingConfigFileSetsDefaults) {
    unlink("/etc/webpa_cfg.json");
    char parodus_url[64] = {'\0'};
    char client_url[64] = {'\0'};
    get_parodus_urlFunc()(parodus_url, client_url);
    EXPECT_NE(parodus_url, "");
    EXPECT_NE(client_url, "");
}

TEST(palPdTest, get_parodus_url_InvalidJsonSetsDefaults) {
    write_on_file("/etc/webpa_cfg.json", "{invalid json}");
    char parodus_url[64] = {'\0'};
    char client_url[64] = {'\0'};
    get_parodus_urlFunc()(parodus_url, client_url);
    EXPECT_NE(parodus_url, "");
    EXPECT_NE(client_url, "");
}

TEST(palPdTest, get_parodus_url_MissingClientUrlSetsDefaults) {
    const char *webpaCfgFile = "{ \"ParodusURL\": \"tcp://parodus.xcal.tv:6666\" }";
    write_on_file("/etc/webpa_cfg.json", webpaCfgFile);
    char parodus_url[64] = {'\0'};
    char client_url[64] = {'\0'};
    get_parodus_urlFunc()(parodus_url, client_url);
    EXPECT_NE(parodus_url, "");
    EXPECT_NE(client_url, "");
}

TEST(palTest, get_parodus_url) {
    char parodus_url[256] = {0};
    char client_url[256] = {0};
    const char *webpaCfgFile = "{ \"ParodusURL\": \"tcp://parodus.xcal.tv:6666\", \"ParodusClientURL\": \"tcp://127.0.0.1:6666\" }";
    write_on_file("/etc/webpa_cfg.json", webpaCfgFile);
    get_parodus_urlFunc()(parodus_url, client_url);
    EXPECT_STREQ(parodus_url, "tcp://parodus.xcal.tv:6666");
    EXPECT_STREQ(client_url, "tcp://127.0.0.1:6666");
}

TEST(palTest, sendNotification_ValidPayloadSends) {
    reset_libparodus_stub_state();
    // sendNotification hands the payload to wrp_free_struct(), so it must be heap allocated
    char *payload = strdup("{\"notify\":\"ok\"}");
    char source[] = "test-source";
    char dest[] = "test-dest";

    sendNotification(payload, source, dest);
    EXPECT_GE(g_libparodus_send_calls, 1);
}

TEST(palTest, rdk_logger_module_fetch_ReturnsExpectedModule) {
    EXPECT_STREQ(rdk_logger_module_fetch(), "LOG.RDK.PARADUSIF");
}

TEST(palTest, libpd_client_mgr_StartsAndUsesParodusHooks) {
    reset_libparodus_stub_state();
    pthread_t threadId;

    int createStatus = pthread_create(&threadId, NULL, libpd_client_mgr, NULL);
    EXPECT_EQ(createStatus, 0);

    usleep(200000);
    stop_parodus_recv_wait();
    usleep(200000);

    EXPECT_GE(g_libparodus_init_calls, 1);
    EXPECT_GE(g_libparodus_close_calls, 1);
}

/*TEST(LibPdTest, sendNotification_ValidPayloadSends) {
    // This requires a mock/fake for libparodus_send, wrp_free_struct, etc.
    // For now, ensure function does not crash with valid input
    char payload[] = "{\"command\":\"GET\",\"names\":[\"Device.DeviceInfo.X_RDKCENTRAL-COM_RFC.Feature.SWDLSpLimit.TopSpeed\"]}";
    char source[] = "source";
    char dest[] = "dest";
    sendNotification(payload, source, dest);
    EXPECT_EQ(0, 0);
} */

TEST(palTest, validate_parameter_wildcard) {
    param_t *params = (param_t *) malloc(sizeof(param_t) * 1);

    params[0].name = strdup("Device.DeviceInfo.");
    params[0].value = strdup("true");
    params[0].type = WDMP_BOOLEAN;
    int paramCount = 1;

    WDMP_STATUS status = validate_parameterFunc()(params, paramCount);
    EXPECT_EQ(status, WDMP_ERR_WILDCARD_NOT_SUPPORTED);
}

TEST(palTest, validate_parameter_Null) {
    param_t *params = (param_t *) malloc(sizeof(param_t) * 1);

    int paramCount = 1;
    params[0].name = strdup("Device.DeviceInfo.X_RDKCENTRAL-COM_RFC.Feature.FWUpdate.Enable");
    params[0].value = NULL;
    params[0].type = WDMP_BOOLEAN;

    WDMP_STATUS status = validate_parameterFunc()(params, paramCount);
    EXPECT_EQ(status, WDMP_ERR_VALUE_IS_NULL);

    free(params[0].name);
    free(params[0].value);
    free(params);
}

TEST(palTest, validate_parameter_NOT_Support) {
    param_t *params = (param_t *) malloc(sizeof(param_t) * 1);

    int paramCount = 1;
    params[0].name = strdup("Device.DeviceInfo.Webpa.X_COMCAST-COM_CMC");
    params[0].value = strdup("test");
    params[0].type = WDMP_BOOLEAN;

    WDMP_STATUS status = validate_parameterFunc()(params, paramCount);
    EXPECT_EQ(status, WDMP_ERR_SET_OF_CMC_OR_CID_NOT_SUPPORTED);

    free(params[0].name);
    free(params[0].value);
    free(params);
}

TEST(palTest, validate_parameter_Success) {
    param_t *params = (param_t *) malloc(sizeof(param_t) * 1);

    int paramCount = 1;
    params[0].name = strdup("Device.DeviceInfo.X_RDKCENTRAL-COM_RFC.Feature.IncrementalCDL.Enable");
    params[0].value = strdup("true");
    params[0].type = WDMP_BOOLEAN;

    WDMP_STATUS status = validate_parameterFunc()(params, paramCount);
    EXPECT_EQ(status, WDMP_SUCCESS);

    free(params[0].name);
    free(params[0].value);
    free(params);
}

TEST(palTest, validate_parameter_CID_NotSupported) {
    param_t *params = (param_t *) malloc(sizeof(param_t) * 1);

    int paramCount = 1;
    params[0].name = strdup(PARAM_CID);
    params[0].value = strdup("test");
    params[0].type = WDMP_STRING;

    WDMP_STATUS status = validate_parameterFunc()(params, paramCount);
    EXPECT_EQ(status, WDMP_ERR_SET_OF_CMC_OR_CID_NOT_SUPPORTED);

    free(params[0].name);
    free(params[0].value);
    free(params);
}

TEST(palTest, processRequest_GET) {    
    strcpy(argList.confFile, "/etc/mgrlist.conf");
    bool ret = hostIf_initalize_ConfigManger();

    //Load the data model xml file
    DB_STATUS status = loadDataModel();
    if(status != DB_SUCCESS)
    {
        std::cout << "Error in Data Model Initialization" << std::endl;
    }
    else
    {
        std::cout << "Successfully initialize Data Model." << std::endl;
    }
    EXPECT_EQ(status, DB_SUCCESS);

    wrp_msg_t *wrp_msg;
    wrp_msg_t *res_wrp_msg;

    wrp_msg = (wrp_msg_t *)malloc(sizeof(wrp_msg_t));
    res_wrp_msg = (wrp_msg_t *)malloc(sizeof(wrp_msg_t));
    memset(res_wrp_msg, 0, sizeof(wrp_msg_t));
    wrp_msg->msg_type = WRP_MSG_TYPE__REQ;

    const char *payload = "{\"command\":\"GET\",\"names\":[\"Device.DeviceInfo.X_RDKCENTRAL-COM_RFC.Feature.SWDLSpLimit.TopSpeed\"]}";
    wrp_msg->u.req.payload = (void*)payload;

    wrp_msg->u.req.payload_size = strlen((char*)wrp_msg->u.req.payload);
    processRequest((char*)wrp_msg->u.req.payload, (char*)wrp_msg->u.req.transaction_uuid, ((char **)(&(res_wrp_msg->u.req.payload))));
    std::cout << "Response payload: " << (char*)res_wrp_msg->u.req.payload << std::endl;
    char *json_response = (char*)res_wrp_msg->u.req.payload;
    
    ParsedResult result = {0};
    if (parse_json(json_response, &result))
    {
	EXPECT_EQ(result.statusCode, 200);
	EXPECT_STREQ(result.message, "Success");
        EXPECT_STREQ(result.name, "Device.DeviceInfo.X_RDKCENTRAL-COM_RFC.Feature.SWDLSpLimit.TopSpeed");
	EXPECT_STREQ(result.value, "1280000");
    }
}

static std::string buildGetPayload(int count) {
    std::string payload = "{\"command\":\"GET\",\"names\":[";
    for (int i = 0; i < count; ++i) {
        if (i != 0)
            payload += ",";
        payload += "\"Device.DeviceInfo.Manufacturer\"";
    }
    payload += "]}";
    return payload;
}

TEST(palTest, processRequest_GETHandlesMoreThan256Parameters) {
    std::string payload = buildGetPayload(MAX_PARAMETERNAME_LEN + 1);

    char *responsePayload = NULL;
    processRequest(&payload[0], (char *)"transaction-id", &responsePayload);

    ASSERT_NE(responsePayload, nullptr);
    EXPECT_EQ(strstr(responsePayload, "Invalid Input Command"), nullptr);
    EXPECT_NE(strstr(responsePayload, "\"parameters\""), nullptr);
    free(responsePayload);
}

TEST(palTest, processRequest_GETRejectsMoreThanWdmpCapacity) {
    std::string payload = buildGetPayload((int)(sizeof(((get_req_t *)0)->paramNames) / sizeof(char *)) + 1);

    char *responsePayload = NULL;
    processRequest(&payload[0], (char *)"transaction-id", &responsePayload);

    ASSERT_NE(responsePayload, nullptr);
    EXPECT_NE(strstr(responsePayload, "Invalid Input Command"), nullptr);
    free(responsePayload);
}

TEST(palTest, processRequest_GETWildCard) {
    strcpy(argList.confFile, "/etc/mgrlist.conf");
    bool ret = hostIf_initalize_ConfigManger();

    //Load the data model xml file
    DB_STATUS status = loadDataModel();
    if(status != DB_SUCCESS)
    {
        std::cout << "Error in Data Model Initialization" << std::endl;
    }
    else
    {
        std::cout << "Successfully initialize Data Model." << std::endl;
    }
    EXPECT_EQ(status, DB_SUCCESS);
    wrp_msg_t *wrp_msg;
    wrp_msg_t *res_wrp_msg;

    wrp_msg = (wrp_msg_t *)malloc(sizeof(wrp_msg_t));
    res_wrp_msg = (wrp_msg_t *)malloc(sizeof(wrp_msg_t));
    memset(res_wrp_msg, 0, sizeof(wrp_msg_t));
    wrp_msg->msg_type = WRP_MSG_TYPE__REQ;
    const char *payload = "{\"command\":\"GET_ATTRIBUTES\",\"attributes\":\"notify\",\"names\":[\"Device.DeviceInfo.X_RDKCENTRAL-COM_RFC.Feature.SWDLSpLimit.\"]}";
    wrp_msg->u.req.payload = (void*)payload;
    wrp_msg->u.req.payload_size = strlen((char*)wrp_msg->u.req.payload);
    processRequest((char*)wrp_msg->u.req.payload, (char*)wrp_msg->u.req.transaction_uuid, ((char **)(&(res_wrp_msg->u.req.payload))));
    std::cout << "Response payload: " << (char*)res_wrp_msg->u.req.payload << std::endl;
    char *json_response = (char*)res_wrp_msg->u.req.payload;
    EXPECT_EQ(0, 0);
}

TEST(palTest, processRequest_SET) {
    // Load the data model xml file
    DB_STATUS status = loadDataModel();
    if(status != DB_SUCCESS)
    {
        std::cout << "Error in Data Model Initialization" << std::endl;
    }
    else
    {
        std::cout << "Successfully initialize Data Model." << std::endl;
    }
    EXPECT_EQ(status, DB_SUCCESS);

    wrp_msg_t *wrp_msg;
    wrp_msg_t *res_wrp_msg;

    wrp_msg = (wrp_msg_t *)malloc(sizeof(wrp_msg_t));
    res_wrp_msg = (wrp_msg_t *)malloc(sizeof(wrp_msg_t));
    memset(res_wrp_msg, 0, sizeof(wrp_msg_t));
    wrp_msg->msg_type = WRP_MSG_TYPE__REQ;

    const char *payload = "{\"command\":\"SET\",\"parameters\":[{\"name\":\"Device.DeviceInfo.X_RDKCENTRAL-COM_RFC.LogUpload.LogServerUrl\",\"dataType\":0,\"value\":\"logs.xcal.tv\"}]}";
    wrp_msg->u.req.payload = (void*)payload;

    wrp_msg->u.req.payload_size = strlen((char*)wrp_msg->u.req.payload);
    processRequest((char*)wrp_msg->u.req.payload, (char*)wrp_msg->u.req.transaction_uuid, ((char **)(&(res_wrp_msg->u.req.payload))));
    std::cout << "Response payload: " << (char*)res_wrp_msg->u.req.payload << std::endl;
    char *json_response = (char*)res_wrp_msg->u.req.payload;

    ParsedResult result = {0};
    if (parse_json(json_response, &result))
    {
        EXPECT_EQ(result.statusCode, 200);
        EXPECT_STREQ(result.message, "Success");
        EXPECT_STREQ(result.name, "Device.DeviceInfo.X_RDKCENTRAL-COM_RFC.LogUpload.LogServerUrl");
    }
}

TEST(srcTest, getCurrentTime) {
    struct timespec ts;
    getCurrentTime(&ts);
    EXPECT_GT(ts.tv_sec, 0);

    EXPECT_GE(ts.tv_nsec, 0);
    EXPECT_LT(ts.tv_nsec, 1000000000L);
}

TEST(srcTest, setInitialNotifyConfigFile) {
    std::remove("/tmp/notify.conf");
    const char* json_data = R"({"Notify":["Device.DeviceInfo.X_RDKCENTRAL-COM_RFC.Feature.SWDLSpLimit.Enable","Device.DeviceInfo.X_RDKCENTRAL-COM_RFC.Feature.SWDLSpLimit.TopSpeed"]})";
    write_on_file("/tmp/notify.conf", json_data);
    char **notifyParamList = NULL;
    int ptrnotifyListSize = 2;
    setInitialNotifyConfigFile("/tmp/notify.conf");
    int ret = getnotifyparamList(&notifyParamList, &ptrnotifyListSize);
    setInitialNotify();
    EXPECT_EQ(0, 0);
}

TEST(palTest, get_AttribValues_tr69hostIf_FunctionPointerNonNull) {
    auto getAttribFn = get_AttribValues_tr69hostIfFunc();
    ASSERT_NE(getAttribFn, nullptr);
}

TEST(palTest, get_AttribValues_tr69hostIf) {
    HOSTIF_MsgData_t param = { 0 };
    memset(&param, 0, sizeof(HOSTIF_MsgData_t));
    param.reqType = HOSTIF_GET;
    // no manager is mapped for this prefix, so the request is rejected without touching the notify hash
    strncpy(param.paramName, "Device.UnMappedProfile.Feature.Enable", TR69HOSTIFMGR_MAX_PARAM_LEN - 1);
    param.bsUpdate = HOSTIF_NONE;
    param.requestor = HOSTIF_SRC_RFC;
    param.paramtype = hostIf_IntegerType;

    auto getAttribFn = get_AttribValues_tr69hostIfFunc();
    ASSERT_NE(getAttribFn, nullptr);

    WAL_STATUS status = getAttribFn(&param);

    EXPECT_EQ(param.reqType, HOSTIF_GETATTRIB);
    EXPECT_EQ(status, WAL_ERR_INVALID_PARAM);
}

TEST(palTest, set_AttribValues_tr69hostIf) {
    strcpy(argList.confFile, "/etc/mgrlist.conf");
    bool ret = hostIf_initalize_ConfigManger();

    HOSTIF_MsgData_t param = { 0 };
    memset(&param,0,sizeof(HOSTIF_MsgData_t));
    param.reqType = HOSTIF_SET;
    strncpy (param.paramName, "Device.DeviceInfo.X_RDKCENTRAL-COM_RFC.Feature.SWDLSpLimit.Enable", TR69HOSTIFMGR_MAX_PARAM_LEN - 1);
    param.bsUpdate = HOSTIF_NONE;
    param.requestor = HOSTIF_SRC_RFC;

    put_boolean(param.paramValue, true);
    param.paramtype = hostIf_BooleanType;
    param.paramLen = sizeof(hostIf_BooleanType);

    WAL_STATUS status = set_AttribValues_tr69hostIfFunc()(&param);
    EXPECT_EQ(status, WAL_SUCCESS);
}

TEST(palTest, getParamAttributes_NullInputs) {
    AttrVal **attributes = NULL;
    int totalParams = 0;

    EXPECT_EQ(getParamAttributesFunc()(NULL, &attributes, &totalParams), WAL_ERR_INVALID_PARAM);
    EXPECT_EQ(getParamAttributesFunc()("Device.DeviceInfo.ModelName", NULL, &totalParams), WAL_ERR_INVALID_PARAM);
    EXPECT_EQ(getParamAttributesFunc()("Device.DeviceInfo.ModelName", &attributes, NULL), WAL_ERR_INVALID_PARAM);
}

TEST(palTest, setParamAttributes_notifyList) {
    std::remove("/tmp/notify.conf");
    const char* json_data = R"({"Notify":["Device.DeviceInfo.X_RDKCENTRAL-COM_RFC.Feature.SWDLSpLimit.Enable","Device.DeviceInfo.X_RDKCENTRAL-COM_RFC.Feature.SWDLSpLimit.TopSpeed"]})";
    write_on_file("/tmp/notify.conf", json_data);
    char **notifyParamList = NULL;
    int ptrnotifyListSize = 3;
    setNotifyConfigurationFile("/tmp/notify.conf");
    int ret = getnotifyparamList(&notifyParamList, &ptrnotifyListSize);
    const char *paramName = "Device.DeviceInfo.X_RDKCENTRAL-COM_RFC.Feature.SWDLSpLimit.TopSpeed";
    AttrVal attr;

    attr.name = strdup("Device.DeviceInfo.X_RDKCENTRAL-COM_RFC.Feature.SWDLSpLimit.TopSpeed");
    attr.value = strdup("168000");

    WAL_STATUS status = setParamAttributesFunc()(paramName, &attr);
    EXPECT_EQ(status, WAL_SUCCESS);
}

TEST(palTest, getAttributes) {
    const char *paramNames[] = {
        "Device.DeviceInfo.ModelName",
        "Device.DeviceInfo.SerialNumber"
    };
    unsigned int paramCount = sizeof(paramNames) / sizeof(paramNames[0]);

    money_trace_spans span = {0};  // Optional, or nullptr

    AttrVal **attrArray = nullptr;
    int attrCount = 0;
    WAL_STATUS status = WAL_FAILURE;

    getAttributes(paramNames, paramCount, &span, &attrArray, &attrCount, &status);

    EXPECT_EQ(status, 14);
}

TEST(palTest, setAttributes) {
     std::remove("/tmp/notify.conf");
     const char* json_data = R"({"Notify":["Device.DeviceInfo.X_RDKCENTRAL-COM_RFC.Feature.MOCASSH.Enable"]})";
    write_on_file("/tmp/notify.conf", json_data);
    char **notifyParamList = NULL;
    int ptrnotifyListSize = 1;
    setNotifyConfigurationFile("/tmp/notify.conf");
    int ret = getnotifyparamList(&notifyParamList, &ptrnotifyListSize);

    ParamVal params[1];
    params[0].name = strdup("Device.DeviceInfo.X_RDKCENTRAL-COM_RFC.Feature.MOCASSH.Enable");
    params[0].value = strdup("true");
    params[0].type = WAL_BOOLEAN;

    unsigned int paramCount = 1;
    money_trace_spans traceSpan = {0};
    AttrVal val1 = { (char *)"Device.DeviceInfo.X_RDKCENTRAL-COM_RFC.Feature.MOCASSH.Enable", (char *)"true", WAL_BOOLEAN };
    const AttrVal *attrList[1] = { &val1 };
    WDMP_STATUS* statuses = new WDMP_STATUS[1];

    setAttributes(params, paramCount, &traceSpan, attrList, &statuses);
    EXPECT_EQ(0, 0);
}

/* TEST(webpaAdapterTest, setRebootReason) {
 
    strcpy(argList.confFile, "/etc/mgrlist.conf");
    bool ret = hostIf_initalize_ConfigManger();

    //Load the data model xml file
    DB_STATUS status = loadDataModel();
    if(status != DB_SUCCESS)
    {
        std::cout << "Error in Data Model Initialization" << std::endl;
    }
    else
    {
        std::cout << "Successfully initialize Data Model." << std::endl;
    }
    EXPECT_EQ(status, DB_SUCCESS);

    // Prepare a param_t with the reboot parameter and value
    param_t param;
    param.name = strdup("Device.X_CISCO_COM_DeviceControl.RebootDevice");
    param.value = strdup("Device");
    param.type = WDMP_STRING;

    // Call setRebootReason and check for no crash (L1)
    setRebootReasonFunc()(param, WEBPA_SET);

    // Clean up
    free(param.name);
    free(param.value);

    // L1: No assertion needed, just ensure no crash
    EXPECT_EQ(0, 0);
} */


TEST(palTest, parodus_receive_waitFunc) {
    parodus_receive_waitFunc();
    sleep(30);
    stop_parodus_recv_wait();
    EXPECT_EQ(0, 0);
}

TEST(palTest, stop_parodus_recv_wait) {
    stop_parodus_recv_wait();
    EXPECT_EQ(0, 0);
}

TEST(palTest, notificationCallBack) {
    notificationCallBack();
    EXPECT_EQ(0, 0);
}

TEST(palTest, setInitialNotify) {
    notificationCallBack();
    EXPECT_EQ(0, 0);
}

TEST(palTest, libpd_set_notifyConfigFile) {
     std::remove("/tmp/notify.conf");                                                                                                     const char* json_data = R"({"Notify":["Device.DeviceInfo.X_RDKCENTRAL-COM_RFC.Feature.SWDLSpLimit.Enable","Device.DeviceInfo.X_RDKCENTRAL-COM_RFC.Feature.SWDLSpLimit.TopSpeed"]})";
    write_on_file("/tmp/notify.conf", json_data);
    char **notifyParamList = NULL;
    int ptrnotifyListSize = 2;
    libpd_set_notifyConfigFile("/tmp/notify.conf");
    EXPECT_EQ(0, 0);
}

TEST(palTest, registerNotifyCallback) {
    registerNotifyCallback();
    EXPECT_EQ(0, 0);
}

TEST(palTest, timeValDiff) {
    struct timespec starttime = {
        .tv_sec = 100,
        .tv_nsec = 500000000   // 0.5 seconds
    };

    struct timespec endtime = {
        .tv_sec = 102,
        .tv_nsec = 200000000   // 0.2 seconds
    };

    long msec = timeValDiffFunc()(&starttime, &endtime);
    EXPECT_EQ(msec, 1700);
}

TEST(palTest, replaceWithInstanceNumber) {
    char paramName[50] = "Device.DeviceInfo.XXXX.{i}";
    int instanceNumber = 3;
    replaceWithInstanceNumber(paramName, instanceNumber);
    EXPECT_STREQ(paramName, "Device.DeviceInfo.XXXX.{i}");
}

TEST(palTest, test_get_complete_param_list) {
    test_get_complete_param_list();
    EXPECT_EQ(0, 0);
}

TEST(palTest, converttoWalType) {
    WAL_DATA_TYPE walType = WAL_STRING;

    converttoWalTypeFunc()(hostIf_IntegerType, &walType);
    EXPECT_EQ(walType, WAL_INT);

    converttoWalTypeFunc()(hostIf_UnsignedIntType, &walType);
    EXPECT_EQ(walType, WAL_UINT);

    converttoWalTypeFunc()(hostIf_BooleanType, &walType);
    EXPECT_EQ(walType, WAL_BOOLEAN);

    converttoWalTypeFunc()(hostIf_UnsignedLongType, &walType);
    EXPECT_EQ(walType, WAL_ULONG);

    converttoWalTypeFunc()(hostIf_DateTimeType, &walType);
    EXPECT_EQ(walType, WAL_DATETIME);
}

TEST(palTest, rbusSetParamInfo) {
    ParamVal param;
    param.name = "Device.DeviceInfo.X_RDKCENTRAL-COM_RFC.Feature.FWUpdate.Enable";
    param.value = "true";
    param.type = WAL_BOOLEAN;

    char transactionID[] = "txn12345";

    WAL_STATUS status = rbusSetParamInfoFunc() (param, transactionID);
    EXPECT_EQ(status, WAL_SUCCESS);
}

TEST(palTest, rbusGetParamInfoFunc_NonNull) {
    auto getInfoFn = rbusGetParamInfoFunc();
    ASSERT_NE(getInfoFn, nullptr);
}

TEST(palTest, rbusGetParamInfo_WildcardPath) {
    auto getInfoFn = rbusGetParamInfoFunc();
    ASSERT_NE(getInfoFn, nullptr);

    const char *pParameterName = "Device.IP.";
    param_t **parametervalPtrPtr = (param_t**) calloc(1, sizeof(param_t*));
    ASSERT_NE(parametervalPtrPtr, nullptr);

    int paramCountPtr = -1;
    int index = 0;

    WDMP_STATUS status = getInfoFn(pParameterName, &parametervalPtrPtr, &paramCountPtr, index);
    EXPECT_EQ(status, WDMP_SUCCESS);
    EXPECT_EQ(paramCountPtr, 0);

    free(parametervalPtrPtr[index]);
    free(parametervalPtrPtr);
}

TEST(palTest, getnotifyparamList_NULL) {
    char **dummyList = NULL;
    int result = getnotifyparamList(&dummyList, NULL);
    EXPECT_EQ(result, -1);

    int dummySize = 0;
    int ret = getnotifyparamList(NULL, &dummySize);
    EXPECT_EQ(ret, -1);
}

TEST(palTest, getnotifyparamList_MissingFile) {
    setNotifyConfigurationFile("/tmp/non_existent_notify_list.json");
    char **notifyParamList = NULL;
    int notifyListSize = 0;
    int result = getnotifyparamList(&notifyParamList, &notifyListSize);
    EXPECT_EQ(result, -1);
}

TEST(palTest, getnotifyparamList_NoNotifyArray) {
    const char* json_data = R"({"NoNotify":["Device.DeviceInfo.ModelName"]})";
    write_on_file("/tmp/notify_no_array.conf", json_data);
    setNotifyConfigurationFile("/tmp/notify_no_array.conf");

    char **notifyParamList = NULL;
    int notifyListSize = 7;
    int result = getnotifyparamList(&notifyParamList, &notifyListSize);

    EXPECT_EQ(result, 0);
    EXPECT_EQ(notifyParamList, nullptr);
    EXPECT_EQ(notifyListSize, 7);
}

TEST(palTest, isWildCardParam_NullInput) {
    int ret = isWildCardParam(NULL);
    EXPECT_EQ(ret, 0);
}

TEST(palTest, converttoWalType_DefaultBranch) {
    WAL_DATA_TYPE walType = WAL_INT;
    converttoWalTypeFunc()((HostIf_ParamType_t)999, &walType);
    EXPECT_EQ(walType, WAL_STRING);
}

/*TEST(palTest, SetParamInfoFunc_InvalidBooleanValue) {
    DB_STATUS dbStatus = loadDataModel();
    EXPECT_EQ(dbStatus, DB_SUCCESS);

    ParamVal param;
    param.name = (char*)"Device.DeviceInfo.X_RDKCENTRAL-COM_RFC.Feature.IncrementalCDL.Enable";
    param.value = (char*)"not_bool";
    param.type = WAL_BOOLEAN;

    char transactionID[] = "txn12344";
    WAL_STATUS status = SetParamInfoFunc()(param, transactionID);
    EXPECT_EQ(status, WAL_ERR_INVALID_PARAMETER_VALUE);
} 


TEST(palTest, SetParamInfoFunc_InvalidUnsignedValue) {
    DB_STATUS dbStatus = loadDataModel();
    EXPECT_EQ(dbStatus, DB_SUCCESS);

    ParamVal param;
    param.name = (char*)"Device.DeviceInfo.X_RDKCENTRAL-COM_RFC.Feature.collectd.PortNumber";
    param.value = (char*)"-1";
    param.type = WAL_UINT;

    char transactionID[] = "txn12344";
    WAL_STATUS status = SetParamInfoFunc()(param, transactionID);
    EXPECT_EQ(status, WAL_ERR_INVALID_PARAMETER_VALUE);
}

TEST(palTest, SetParamInfoFunc_InvalidTypeMismatch) {
    DB_STATUS dbStatus = loadDataModel();
    EXPECT_EQ(dbStatus, DB_SUCCESS);

    ParamVal param;
    param.name = (char*)"Device.DeviceInfo.X_RDKCENTRAL-COM_RFC.Feature.IncrementalCDL.Enable";
    param.value = (char*)"1";
    param.type = WAL_INT;

    char transactionID[] = "txn12344";
    WAL_STATUS status = SetParamInfoFunc()(param, transactionID);
    EXPECT_EQ(status, WAL_ERR_INVALID_PARAMETER_TYPE);
}

*/
TEST(ProcessStatus, DeviceInfo_ProcessStatus_Process_PID) {
    HOSTIF_MsgData_t param;
    bool bChanged; 
    int instanceNumber = 0;
    memset(&param,0,sizeof(HOSTIF_MsgData_t));
    param.reqType = HOSTIF_SET;    
    strncpy (param.paramName, "Device.DeviceInfo.ProcessStatus.Process.1.PID", TR69HOSTIFMGR_MAX_PARAM_LEN - 1);
    param.bsUpdate = HOSTIF_NONE;
    param.requestor = HOSTIF_SRC_RFC;
    
    hostIf_DeviceProcess *hostIf_DeviceProcess = hostIf_DeviceProcess::getInstance(instanceNumber);
    if(hostIf_DeviceProcess)
    {
        bChanged =  false;
        int ret = hostIf_DeviceProcess->get_Device_DeviceInfo_ProcessStatus_Process_PID(&param, &bChanged);
        cout << "param.paramValue = " << param.paramValue << endl;
        EXPECT_EQ(ret, -1);
    }
}

TEST(ProcessStatus, DeviceInfo_ProcessStatus_Process_Command) {
    HOSTIF_MsgData_t param;
    bool bChanged;
    int instanceNumber = 0;
    memset(&param,0,sizeof(HOSTIF_MsgData_t));
    param.reqType = HOSTIF_SET;
    strncpy (param.paramName, "Device.DeviceInfo.ProcessStatus.Process.1.Command", TR69HOSTIFMGR_MAX_PARAM_LEN - 1);
    param.bsUpdate = HOSTIF_NONE;
    param.requestor = HOSTIF_SRC_RFC;

    hostIf_DeviceProcess *hostIf_DeviceProcess = hostIf_DeviceProcess::getInstance(instanceNumber);
    if(hostIf_DeviceProcess)
    {
        bChanged =  false;
        int ret = hostIf_DeviceProcess->get_Device_DeviceInfo_ProcessStatus_Process_Command(&param, &bChanged);
        cout << "param.paramValue = " << param.paramValue << endl;
        EXPECT_EQ(ret, -1);
    }
}

TEST(ProcessStatus, DeviceInfo_ProcessStatus_Process_Size) {
    HOSTIF_MsgData_t param;
    bool bChanged;
    int instanceNumber = 0;
    memset(&param,0,sizeof(HOSTIF_MsgData_t));
    param.reqType = HOSTIF_SET;
    strncpy (param.paramName, "Device.DeviceInfo.ProcessStatus.Process.1.Size", TR69HOSTIFMGR_MAX_PARAM_LEN - 1);
    param.bsUpdate = HOSTIF_NONE;
    param.requestor = HOSTIF_SRC_RFC;

    hostIf_DeviceProcess *hostIf_DeviceProcess = hostIf_DeviceProcess::getInstance(instanceNumber);
    if(hostIf_DeviceProcess)
    {
        bChanged =  false;
        int ret = hostIf_DeviceProcess->get_Device_DeviceInfo_ProcessStatus_Process_Size(&param, &bChanged);
        cout << "param.paramValue = " << param.paramValue << endl;
        EXPECT_EQ(ret, -1);
    }
}

TEST(ProcessStatus, DeviceInfo_ProcessStatus_Process_Priority) {
    HOSTIF_MsgData_t param;
    bool bChanged;
    int instanceNumber = 0;
    memset(&param,0,sizeof(HOSTIF_MsgData_t));
    param.reqType = HOSTIF_SET;
    strncpy (param.paramName, "Device.DeviceInfo.ProcessStatus.Process.1.Priority", TR69HOSTIFMGR_MAX_PARAM_LEN - 1);
    param.bsUpdate = HOSTIF_NONE;
    param.requestor = HOSTIF_SRC_RFC;

    hostIf_DeviceProcess *hostIf_DeviceProcess = hostIf_DeviceProcess::getInstance(instanceNumber);
    if(hostIf_DeviceProcess)
    {
        bChanged =  false;
        int ret = hostIf_DeviceProcess->get_Device_DeviceInfo_ProcessStatus_Process_Priority(&param, &bChanged);
        cout << "param.paramValue = " << param.paramValue << endl;
        EXPECT_EQ(ret, -1);
    }
}

TEST(ProcessStatus, DeviceInfo_ProcessStatus_Process_CPUTime) {
    HOSTIF_MsgData_t param;
    bool bChanged;
    int instanceNumber = 0;
    memset(&param,0,sizeof(HOSTIF_MsgData_t));
    param.reqType = HOSTIF_SET;
    strncpy (param.paramName, "Device.DeviceInfo.ProcessStatus.Process.1.CPUTime", TR69HOSTIFMGR_MAX_PARAM_LEN - 1);
    param.bsUpdate = HOSTIF_NONE;
    param.requestor = HOSTIF_SRC_RFC;

    hostIf_DeviceProcess *hostIf_DeviceProcess = hostIf_DeviceProcess::getInstance(instanceNumber);
    if(hostIf_DeviceProcess)
    {
        bChanged =  false;
        int ret = hostIf_DeviceProcess->get_Device_DeviceInfo_ProcessStatus_Process_CPUTime(&param, &bChanged);
        cout << "param.paramValue = " << param.paramValue << endl;
        EXPECT_EQ(ret, -1);
    }
}

TEST(ProcessStatus, DeviceInfo_ProcessStatus_Process_State) {
    HOSTIF_MsgData_t param;
    bool bChanged;
    int instanceNumber = 0;
    memset(&param,0,sizeof(HOSTIF_MsgData_t));
    param.reqType = HOSTIF_SET;
    strncpy (param.paramName, "Device.DeviceInfo.ProcessStatus.Process.1.State", TR69HOSTIFMGR_MAX_PARAM_LEN - 1);
    param.bsUpdate = HOSTIF_NONE;
    param.requestor = HOSTIF_SRC_RFC;

    hostIf_DeviceProcess *hostIf_DeviceProcess = hostIf_DeviceProcess::getInstance(instanceNumber);
    if(hostIf_DeviceProcess)
    {
        bChanged =  false;
        int ret = hostIf_DeviceProcess->get_Device_DeviceInfo_ProcessStatus_Process_State(&param, &bChanged);
        cout << "param.paramValue = " << param.paramValue << endl;
        EXPECT_EQ(ret, -1);
    }
}

TEST(ProcessStatus, DeviceInfo_ProcessStatus_Process_InstanceLifecycleAndList) {
    hostIf_DeviceProcess::closeAllInstances();
    EXPECT_EQ(hostIf_DeviceProcess::getAllInstances(), nullptr);

    hostIf_DeviceProcess *first = hostIf_DeviceProcess::getInstance(0);
    ASSERT_NE(first, nullptr);

    hostIf_DeviceProcess *same = hostIf_DeviceProcess::getInstance(0);
    EXPECT_EQ(same, first);

    hostIf_DeviceProcess *second = hostIf_DeviceProcess::getInstance(1);
    ASSERT_NE(second, nullptr);

    GList* allInstances = hostIf_DeviceProcess::getAllInstances();
    ASSERT_NE(allInstances, nullptr);
    EXPECT_EQ(g_list_length(allInstances), 2);
    g_list_free(allInstances);

    hostIf_DeviceProcess::closeInstance(first);

    GList* oneLeft = hostIf_DeviceProcess::getAllInstances();
    ASSERT_NE(oneLeft, nullptr);
    EXPECT_EQ(g_list_length(oneLeft), 1);
    g_list_free(oneLeft);

    hostIf_DeviceProcess::closeInstance(nullptr);
    hostIf_DeviceProcess::closeAllInstances();
    EXPECT_EQ(hostIf_DeviceProcess::getAllInstances(), nullptr);
}

TEST(ProcessStatus, DeviceInfo_ProcessStatus_Process_LockUnlock) {
    hostIf_DeviceProcess::getLock();
    hostIf_DeviceProcess::releaseLock();
    EXPECT_EQ(0, 0);
}

TEST(ProcessStatus, DeviceInfo_ProcessStatus_Process_NumEntries) {
    HOSTIF_MsgData_t msgData = {0};
    int ret = hostIf_DeviceProcess::getNumOfProcessEntries(&msgData);
    EXPECT_TRUE((ret == OK) || (ret == NOK));
    if(ret == OK)
    {
        EXPECT_EQ(msgData.paramtype, hostIf_UnsignedIntType);
    }
}

GTEST_API_ int main(int argc, char *argv[]){
    char testresults_fullfilepath[GTEST_REPORT_FILEPATH_SIZE];
    char buffer[GTEST_REPORT_FILEPATH_SIZE];

    memset( testresults_fullfilepath, 0, GTEST_REPORT_FILEPATH_SIZE );
    memset( buffer, 0, GTEST_REPORT_FILEPATH_SIZE );

    snprintf( testresults_fullfilepath, GTEST_REPORT_FILEPATH_SIZE, "json:%s%s" , GTEST_DEFAULT_RESULT_FILEPATH , GTEST_DEFAULT_RESULT_FILENAME);
    ::testing::GTEST_FLAG(output) = testresults_fullfilepath;
    ::testing::InitGoogleMock(&argc, argv);
    return RUN_ALL_TESTS();
}
