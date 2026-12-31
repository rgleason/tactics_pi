// Files that the user has chosen, on Android too

#ifndef LOCAL_FILE_H_
#define LOCAL_FILE_H_

#include <wx/string.h>

// The path of a file that can be opened. On Android the file dialog returns an
// address like content://com.android.externalstorage.documents/document/... that
// only Android itself can read, and only until OpenCPN ends. So this makes a copy
// in the folder of the plugin and returns its path. Empty if it cannot be read.
// Any other path is returned as it is.
wxString LocalFile(const wxString& path);

// The parts of such an address, public for tests: the address without a folder in
// front of it, or empty if there is none; the name of the file; and the
// path in the storage of the device, or empty if the address does not tell it.
wxString ContentAddress(const wxString& path);
wxString ContentName(const wxString& address);
wxString ContentPath(const wxString& address);

#endif  // LOCAL_FILE_H_
