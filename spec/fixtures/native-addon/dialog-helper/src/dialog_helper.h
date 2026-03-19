#ifndef SRC_DIALOG_HELPER_H_
#define SRC_DIALOG_HELPER_H_

#include <cstddef>
#include <string>

namespace dialog_helper {

struct DialogInfo {
  // "message-box", "open-dialog", "save-dialog", or "none"
  std::string type;
  // Button titles for message boxes
  std::string buttons;  // JSON array string, e.g. '["OK","Cancel"]'
  // Message text (NSAlert messageText or panel title)
  std::string message;
  // Detail / informative text (NSAlert informativeText)
  std::string detail;
  // Checkbox (suppression button) label, empty if none
  std::string checkbox_label;
  // Whether the checkbox is checked
  bool checkbox_checked = false;
};

// Get information about the sheet dialog attached to the window identified
// by the given native handle buffer (NSView* on macOS).
DialogInfo GetDialogInfo(char* handle, size_t size);

// Click a button at the given index on an NSAlert sheet attached to the window.
// Returns true if a message box was found and the button was clicked.
bool ClickMessageBoxButton(char* handle, size_t size, int button_index);

// Toggle the checkbox (suppression button) on an NSAlert sheet.
// Returns true if a checkbox was found and clicked.
bool ClickCheckbox(char* handle, size_t size);

// Cancel the file dialog (NSOpenPanel/NSSavePanel) sheet attached to the window.
// Returns true if a file dialog was found and cancelled.
bool CancelFileDialog(char* handle, size_t size);

// Accept the file dialog sheet attached to the window.
// For save dialogs, |filename| is set in the name field before accepting.
// Returns true if a file dialog was found and accepted.
bool AcceptFileDialog(char* handle, size_t size, const std::string& filename);

}  // namespace dialog_helper

#endif  // SRC_DIALOG_HELPER_H_
