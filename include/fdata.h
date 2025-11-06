#pragma once
#include "cJSON.h"
#include <stdbool.h>

// Your JSON object type
typedef cJSON* fdata;

// Creation / Destruction
fdata f_create();
fdata f_deserialize(char* buffer);
char* f_serialize(fdata data); // caller must free
void f_free(fdata data);

// Getters
char* f_str(fdata data, const char* key);
int f_int(fdata data, const char* key);
bool f_bool(fdata data, const char* key);
char** f_arr_str(fdata data, const char* key, int* out_len);
int* f_arr_int(fdata data, const char* key, int* out_len);
fdata* f_arr(fdata data, const char* key, int* out_len);
fdata f_obj(fdata data, const char* key);

// Setters
void f_set_str(fdata data, const char* key, const char* value);
void f_set_int(fdata data, const char* key, int value);
void f_set_bool(fdata data, const char* key, bool value);
void f_set_arr(fdata data, const char* key, fdata* arr, int arr_len); // array of objects
void f_set_obj(fdata data, const char* key, fdata obj);
