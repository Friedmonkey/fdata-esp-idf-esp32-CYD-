#include "fdata.h"
#include <stdio.h>
#include <stdlib.h>

// Creation / Destruction
fdata f_create() {
    fdata data = cJSON_CreateObject();
    if (!data)
    {
        printf("Unable to create fdata");
        return NULL;
    }
    return data;
}

fdata f_deserialize(char* buffer) {
    fdata json = cJSON_Parse(buffer);
    if (!json) {
        const char* err = cJSON_GetErrorPtr();
        if (err) printf("Error: %s\n", err);
        return NULL;
    }
    return json;
}

char* f_serialize(fdata data) {
    if (!data) return NULL;
    return cJSON_PrintUnformatted(data);
}

void f_free(fdata data) {
    if (data) cJSON_Delete(data);
}

// Getters
char* f_str(fdata data, const char* key) {
    cJSON* val = cJSON_GetObjectItemCaseSensitive(data, key);
    if (cJSON_IsString(val) && val->valuestring != NULL)
        return val->valuestring;
    return "";
}

int f_int(fdata data, const char* key) {
    cJSON* val = cJSON_GetObjectItemCaseSensitive(data, key);
    if (cJSON_IsNumber(val)) return val->valueint;
    return 0;
}

bool f_bool(fdata data, const char* key) {
    cJSON* val = cJSON_GetObjectItemCaseSensitive(data, key);
    if (cJSON_IsBool(val)) return cJSON_IsTrue(val);
    return false;
}

char** f_arr_str(fdata data, const char* key, int* out_len) {
    cJSON* arr = cJSON_GetObjectItemCaseSensitive(data, key);
    if (!cJSON_IsArray(arr)) { *out_len = 0; return NULL; }

    int size = cJSON_GetArraySize(arr);
    *out_len = size;
    char** result = malloc(sizeof(char*) * size);
    for (int i = 0; i < size; i++) {
        cJSON* item = cJSON_GetArrayItem(arr, i);
        result[i] = (cJSON_IsString(item) && item->valuestring) ? item->valuestring : "";
    }
    return result;
}

int* f_arr_int(fdata data, const char* key, int* out_len) {
    cJSON* arr = cJSON_GetObjectItemCaseSensitive(data, key);
    if (!cJSON_IsArray(arr)) { *out_len = 0; return NULL; }

    int size = cJSON_GetArraySize(arr);
    *out_len = size;
    int* result = malloc(sizeof(int) * size);
    for (int i = 0; i < size; i++) {
        cJSON* item = cJSON_GetArrayItem(arr, i);
        result[i] = cJSON_IsNumber(item) ? item->valueint : 0;
    }
    return result;
}

fdata* f_arr(fdata data, const char* key, int* out_len) {
    cJSON* arr = cJSON_GetObjectItemCaseSensitive(data, key);
    if (!cJSON_IsArray(arr)) { *out_len = 0; return NULL; }

    int size = cJSON_GetArraySize(arr);
    *out_len = size;
    fdata* result = malloc(sizeof(fdata) * size);
    for (int i = 0; i < size; i++) result[i] = cJSON_GetArrayItem(arr, i);
    return result;
}
fdata f_obj(fdata data, const char* key) {
    cJSON* val = cJSON_GetObjectItemCaseSensitive(data, key);
    if (cJSON_IsObject(val)) return val;
    return NULL;
}

// Setters
void f_set_str(fdata data, const char* key, const char* value) {
    cJSON* val = cJSON_CreateString(value);
    if (cJSON_HasObjectItem(data, key))
        cJSON_ReplaceItemInObject(data, key, val);
    else
        cJSON_AddItemToObject(data, key, val);
}

void f_set_int(fdata data, const char* key, int value) {
    cJSON* val = cJSON_CreateNumber(value);
    if (cJSON_HasObjectItem(data, key))
        cJSON_ReplaceItemInObject(data, key, val);
    else
        cJSON_AddItemToObject(data, key, val);
}

void f_set_bool(fdata data, const char* key, bool value) {
    cJSON* val = value ? cJSON_CreateTrue() : cJSON_CreateFalse();
    if (cJSON_HasObjectItem(data, key))
        cJSON_ReplaceItemInObject(data, key, val);
    else
        cJSON_AddItemToObject(data, key, val);
}

void f_set_arr(fdata data, const char* key, fdata* arr, int arr_len) {
    cJSON* json_arr = cJSON_CreateArray();
    for (int i = 0; i < arr_len; i++)
        cJSON_AddItemToArray(json_arr, arr[i]);
    if (cJSON_HasObjectItem(data, key))
        cJSON_ReplaceItemInObject(data, key, json_arr);
    else
        cJSON_AddItemToObject(data, key, json_arr);
}

void f_set_obj(fdata data, const char* key, fdata obj) {
    if (!obj) return;
    if (cJSON_HasObjectItem(data, key))
        cJSON_ReplaceItemInObject(data, key, obj);
    else
        cJSON_AddItemToObject(data, key, obj);
}

