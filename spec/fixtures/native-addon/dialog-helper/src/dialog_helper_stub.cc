// Stub implementation for non-macOS platforms.
#include "dialog_helper.h"

namespace dialog_helper {

DialogInfo GetDialogInfo(char* /*handle*/, size_t /*size*/) {
  DialogInfo info;
  info.type = "none";
  return info;
}

bool ClickMessageBoxButton(char* /*handle*/, size_t /*size*/,
                            int /*button_index*/) {
  return false;
}

bool ClickCheckbox(char* /*handle*/, size_t /*size*/) {
  return false;
}

bool CancelFileDialog(char* /*handle*/, size_t /*size*/) {
  return false;
}

bool AcceptFileDialog(char* /*handle*/, size_t /*size*/,
                       const std::string& /*filename*/) {
  return false;
}

}  // namespace dialog_helper
