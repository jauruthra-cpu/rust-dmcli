#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ccsp_memory.h"
#include "ccsp_base_api.h"
#include "ccsp_message_bus.h"
#include "logger.h"

void* bus_handle = NULL;

int dmcli_init()
{
int ret;


logtofile(
    "entering dmcli_init"
);

ret = CCSP_Message_Bus_Init(
    "ccsp.busclient",
    "/tmp/ccsp_msg.cfg",
    &bus_handle,
    NULL,
    NULL
);

printf(
    "ret=%d CCSP_SUCCESS=%d\n",
    ret,
    CCSP_SUCCESS
);

if (ret != 0)
{
    logtofile(
        "CCSP_Message_Bus_Init failed"
    );

    return -1;
}

logtofile(
    "CCSP_Message_Bus_Init successful"
);

return 0;


}

int dmcli_get_value(
const char* param,
char* output,
int size
)
{
componentStruct_t **components = NULL;


int compSize = 0;

parameterValStruct_t **val = NULL;

int valSize = 0;

int ret;

logtofile(
    "entered dmcli_get_value"
);

printf(
    "get parameter: %s\n",
    param
);

ret =
CcspBaseIf_discComponentSupportingNamespace(
    bus_handle,
    "eRT.com.cisco.spvtg.ccsp.CR",
    param,
    "eRT.",
    &components,
    &compSize
);

printf(
    "discovery ret=%d compSize=%d\n",
    ret,
    compSize
);

if (
    ret != CCSP_SUCCESS ||
    compSize <= 0
)
{
    logtofile(
        "component discovery failed"
    );

    return -1;
}

char* paramArray[1];

paramArray[0] = (char*)param;

ret = CcspBaseIf_getParameterValues(
    bus_handle,
    components[0]->componentName,
    components[0]->dbusPath,
    paramArray,
    1,
    &valSize,
    &val
);

printf(
    "GetParameterValues ret=%d valSize=%d\n",
    ret,
    valSize
);

if (
    ret != CCSP_SUCCESS ||
    valSize <= 0 ||
    val == NULL
)
{
    logtofile(
        "GetParameterValues failed"
    );

    return -1;
}

if (
    val[0] == NULL ||
    val[0]->parameterValue == NULL
)
{
    logtofile(
        "parameter value is NULL"
    );

    return -1;
}

snprintf(
    output,
    size,
    "%s",
    val[0]->parameterValue
);

logtofile(
    "get operation completed"
);

return 0;


}

int dmcli_set_value(
const char* param,
const char* type,
const char* value
)
{
componentStruct_t **components = NULL;

int compSize = 0;

parameterValStruct_t val[1];

int ret;

logtofile(
    "entered dmcli_set_value"
);

printf(
    "set parameter=%s type=%s value=%s\n",
    param,
    type,
    value
);

ret =
CcspBaseIf_discComponentSupportingNamespace(
    bus_handle,
    "eRT.com.cisco.spvtg.ccsp.CR",
    param,
    "eRT.",
    &components,
    &compSize
);

printf(
    "discovery ret=%d compSize=%d\n",
    ret,
    compSize
);

if (
    ret != CCSP_SUCCESS ||
    compSize <= 0
)
{
    logtofile(
        "component discovery failed"
    );

    return -1;
}

val[0].parameterName =
    (char*)param;

val[0].parameterValue =
    (char*)value;

val[0].type =
    ccsp_string;

if (strcmp(type, "int") == 0)
{
    val[0].type =
        ccsp_int;
}
else if (
    strcmp(type, "uint") == 0
)
{
    val[0].type =
        ccsp_unsignedInt;
}
else if (
    strcmp(type, "bool") == 0
)
{
    val[0].type =
        ccsp_boolean;
}

char* invalidParam = NULL;

ret = CcspBaseIf_setParameterValues(
    bus_handle,
    components[0]->componentName,
    components[0]->dbusPath,
    0,
    0,
    val,
    1,
    TRUE,
    &invalidParam
);

printf(
    "SetParameterValues ret=%d\n",
    ret
);

if (ret != CCSP_SUCCESS)
{
    logtofile(
        "SetParameterValues failed"
    );

    if (invalidParam != NULL)
    {
        printf(
            "invalid parameter: %s\n",
            invalidParam
        );
    }

    return -1;
}

logtofile(
    "set operation completed"
);

return 0;

}

int dmcli_get_namespace_values(
    const char* param_name
)
{
logtofile(
    "entered dmcli_get_namespace_values"
);
    int ret = 0;
    int val_size = 0;
    int i = 0;

    parameterValStruct_t **param_val = NULL;

    char *param_names[1];
    param_names[0] = (char*)param_name;

    componentStruct_t **components = NULL;
    int comp_size = 0;
     char discoveryParam[256];
    printf("namespace query: %s\n", param_name);
if (
strcmp(
param_name,
"Device.DeviceInfo."
) == 0
)
{
snprintf(
discoveryParam,
sizeof(discoveryParam),
"Device.DeviceInfo.SerialNumber"
);
}
else if (
strcmp(
param_name,
"Device.DHCPv4."
) == 0
)
{
snprintf(
discoveryParam,
sizeof(discoveryParam),
"Device.DHCPv4.ClientNumberOfEntries"
);
}
else if (
strcmp(
param_name,
"Device.IP."
) == 0
)
{
snprintf(
discoveryParam,
sizeof(discoveryParam),
"Device.IP.InterfaceNumberOfEntries"
);
}
else
{
snprintf(
discoveryParam,
sizeof(discoveryParam),
"%s",
param_name
);
}


    ret = CcspBaseIf_discComponentSupportingNamespace(
                bus_handle,
                CCSP_DBUS_INTERFACE_CR,
                discoveryParam,
                "",
                &components,
                &comp_size);

    printf("discovery ret=%d compSize=%d\n", ret, comp_size);

    if(ret != CCSP_SUCCESS || comp_size <= 0)
    {
        printf("component discovery failed\n");
        return -1;
    }

    printf("component=%s Path=%s\n",
            components[0]->componentName,
            components[0]->dbusPath);

    ret = CcspBaseIf_getParameterValues(
                bus_handle,
                components[0]->componentName,
                components[0]->dbusPath,
                param_names,
                1,
                &val_size,
                &param_val);

    printf("GetParameterValues ret=%d valSize=%d\n",
            ret,
            val_size);

    if(ret != CCSP_SUCCESS)
    {
        printf("GetParameterValues failed\n");

        if(components)
        {
            free_componentStruct_t(bus_handle,
                                   comp_size,
                                   components);
        }

        return -1;
    }

    printf("\nnamespace query:\n%s\n\n", param_name);

    for(i = 0; i < val_size; i++)
    {
        if(param_val[i] &&
           param_val[i]->parameterName &&
           param_val[i]->parameterValue)
        {
            printf("%s = %s\n",
                    param_val[i]->parameterName,
                    param_val[i]->parameterValue);
        }
    }




    if(param_val)
    {
        free_parameterValStruct_t(
                bus_handle,
                val_size,
                param_val);
    }

    if(components)
    {
        free_componentStruct_t(
                bus_handle,
                comp_size,
                components);
    }
logtofile(
    "namespace query completed"
);
    return 0;
}
