#include <js_native_api.h>
#include <node_api.h>

#include <string>

#include "dialog_helper.h"

namespace {

// Helper: extract (char* data, size_t length) from the first Buffer argument.
bool GetHandleArg(napi_env env, napi_callback_info info, size_t expected_argc,
                  napi_value* args, char** data, size_t* length) {
  size_t argc = expected_argc;
  napi_status status = napi_get_cb_info(env, info, &argc, args, NULL, NULL);
  if (status != napi_ok || argc < 1)
    return false;

  bool is_buffer;
  status = napi_is_buffer(env, args[0], &is_buffer);
  if (status != napi_ok || !is_buffer) {
    napi_throw_error(env, NULL, "First argument must be a Buffer (native window handle)");
    return false;
  }

  status = napi_get_buffer_info(env, args[0], (void**)data, length);
  return status == napi_ok;
}

napi_value GetDialogInfo(napi_env env, napi_callback_info info) {
  napi_value args[1];
  char* data;
  size_t length;
  if (!GetHandleArg(env, info, 1, args, &data, &length))
    return NULL;

  dialog_helper::DialogInfo di = dialog_helper::GetDialogInfo(data, length);

  napi_value result, type_val, buttons_val, message_val;
  napi_create_object(env, &result);

  napi_create_string_utf8(env, di.type.c_str(), di.type.size(), &type_val);
  napi_set_named_property(env, result, "type", type_val);

  napi_create_string_utf8(env, di.buttons.c_str(), di.buttons.size(), &buttons_val);
  napi_set_named_property(env, result, "buttons", buttons_val);

  napi_create_string_utf8(env, di.message.c_str(), di.message.size(), &message_val);
  napi_set_named_property(env, result, "message", message_val);

  napi_value detail_val;
  napi_create_string_utf8(env, di.detail.c_str(), di.detail.size(), &detail_val);
  napi_set_named_property(env, result, "detail", detail_val);

  napi_value checkbox_label_val;
  napi_create_string_utf8(env, di.checkbox_label.c_str(),
                          di.checkbox_label.size(), &checkbox_label_val);
  napi_set_named_property(env, result, "checkboxLabel", checkbox_label_val);

  napi_value checkbox_checked_val;
  napi_get_boolean(env, di.checkbox_checked, &checkbox_checked_val);
  napi_set_named_property(env, result, "checkboxChecked", checkbox_checked_val);

  return result;
}

napi_value ClickMessageBoxButton(napi_env env, napi_callback_info info) {
  napi_value args[2];
  char* data;
  size_t length;
  if (!GetHandleArg(env, info, 2, args, &data, &length))
    return NULL;

  int32_t button_index;
  napi_status status = napi_get_value_int32(env, args[1], &button_index);
  if (status != napi_ok) {
    napi_throw_error(env, NULL, "Second argument must be a number (button index)");
    return NULL;
  }

  bool ok = dialog_helper::ClickMessageBoxButton(data, length, button_index);

  napi_value result;
  napi_get_boolean(env, ok, &result);
  return result;
}

napi_value ClickCheckbox(napi_env env, napi_callback_info info) {
  napi_value args[1];
  char* data;
  size_t length;
  if (!GetHandleArg(env, info, 1, args, &data, &length))
    return NULL;

  bool ok = dialog_helper::ClickCheckbox(data, length);

  napi_value result;
  napi_get_boolean(env, ok, &result);
  return result;
}

napi_value CancelFileDialog(napi_env env, napi_callback_info info) {
  napi_value args[1];
  char* data;
  size_t length;
  if (!GetHandleArg(env, info, 1, args, &data, &length))
    return NULL;

  bool ok = dialog_helper::CancelFileDialog(data, length);

  napi_value result;
  napi_get_boolean(env, ok, &result);
  return result;
}

napi_value AcceptFileDialog(napi_env env, napi_callback_info info) {
  napi_value args[2];
  char* data;
  size_t length;
  if (!GetHandleArg(env, info, 2, args, &data, &length))
    return NULL;

  std::string filename;
  // Second argument (filename) is optional.
  napi_valuetype vtype;
  napi_typeof(env, args[1], &vtype);
  if (vtype == napi_string) {
    size_t str_len;
    napi_get_value_string_utf8(env, args[1], NULL, 0, &str_len);
    filename.resize(str_len);
    napi_get_value_string_utf8(env, args[1], &filename[0], str_len + 1,
                               &str_len);
  }

  bool ok = dialog_helper::AcceptFileDialog(data, length, filename);

  napi_value result;
  napi_get_boolean(env, ok, &result);
  return result;
}

napi_value Init(napi_env env, napi_value exports) {
  napi_property_descriptor descriptors[] = {
      {"getDialogInfo", NULL, GetDialogInfo, NULL, NULL, NULL,
       napi_enumerable, NULL},
      {"clickMessageBoxButton", NULL, ClickMessageBoxButton, NULL, NULL, NULL,
       napi_enumerable, NULL},
      {"clickCheckbox", NULL, ClickCheckbox, NULL, NULL, NULL,
       napi_enumerable, NULL},
      {"cancelFileDialog", NULL, CancelFileDialog, NULL, NULL, NULL,
       napi_enumerable, NULL},
      {"acceptFileDialog", NULL, AcceptFileDialog, NULL, NULL, NULL,
       napi_enumerable, NULL},
  };

  napi_define_properties(env, exports,
                         sizeof(descriptors) / sizeof(*descriptors),
                         descriptors);
  return exports;
}

}  // namespace

NAPI_MODULE(NODE_GYP_MODULE_NAME, Init)
