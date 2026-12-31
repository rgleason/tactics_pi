// See local_file.h

#include "local_file.h"

#include <string>

#include <wx/wx.h>
#include <wx/file.h>
#include <wx/filename.h>

#include "ocpn_plugin.h"

#ifdef __OCPN__ANDROID__
#include <unistd.h>

#include <QtAndroidExtras/QAndroidJniEnvironment>
#include <QtAndroidExtras/QAndroidJniObject>
#endif

wxString ContentAddress(const wxString& path)
{
    // A file dialog can put a folder in front, and then leave out one of the slashes
    const int start = path.Find("content:/");
    if (start == wxNOT_FOUND || (start > 0 && path[start - 1] != '/')) return wxEmptyString;
    wxString rest = path.Mid(start + 9);
    while (rest.StartsWith("/", &rest)) {}
    return "content://" + rest;
}

// The last part of the address, without its %3A and %2F: primary:Download/a.pol
static wxString DocumentId(const wxString& address)
{
    const std::string coded(address.AfterLast('/').utf8_str());
    std::string id;
    for (size_t i = 0; i < coded.size(); i++) {
        long value;
        if (coded[i] == '%' && i + 2 < coded.size() &&
            wxString::FromUTF8(coded.substr(i + 1, 2).c_str()).ToLong(&value, 16)) {
            id += (char)value;
            i += 2;
        }
        else
            id += coded[i];
    }
    return wxString::FromUTF8(id.c_str());
}

wxString ContentName(const wxString& address)
{
    // Without the folders; AfterLast returns all of it if there are none
    wxString name = DocumentId(address).AfterLast('/').AfterLast(':');
    const wxString forbidden = wxFileName::GetForbiddenChars();
    for (size_t i = 0; i < forbidden.length(); i++)
        name.Replace(wxString(forbidden[i]), "_");
    return name.IsEmpty() || name == "." || name == ".." ? wxString("file") : name;
}

wxString ContentPath(const wxString& address)
{
    if (!address.StartsWith("content://com.android.externalstorage.documents/"))
        return wxEmptyString;
    const wxString id = DocumentId(address);
    const wxString volume = id.BeforeFirst(':'), path = id.AfterFirst(':');
    if (volume.IsEmpty() || path.IsEmpty()) return wxEmptyString;
    return "/storage/" + (volume == "primary" ? wxString("emulated/0") : volume) + "/" + path;
}

#ifdef __OCPN__ANDROID__
// Asks Android to open the file, and reads it
static bool ReadContent(const wxString& address, std::string *bytes)
{
    QAndroidJniEnvironment env;
    // True if the last call has failed. Java must not be called again before the
    // exception is cleared.
    auto failed = [&env]() {
        if (!env->ExceptionCheck()) return false;
        env->ExceptionClear();
        return true;
    };
    const QAndroidJniObject activity = QAndroidJniObject::callStaticObjectMethod(
        "org/qtproject/qt5/android/QtNative", "activity", "()Landroid/app/Activity;");
    if (failed() || !activity.isValid()) return false;
    const QAndroidJniObject resolver = activity.callObjectMethod(
        "getContentResolver", "()Landroid/content/ContentResolver;");
    if (failed() || !resolver.isValid()) return false;
    const QAndroidJniObject text =
        QAndroidJniObject::fromString(QString::fromUtf8(address.utf8_str().data()));
    const QAndroidJniObject uri = QAndroidJniObject::callStaticObjectMethod(
        "android/net/Uri", "parse", "(Ljava/lang/String;)Landroid/net/Uri;",
        text.object<jstring>());
    if (failed() || !uri.isValid()) return false;
    const QAndroidJniObject mode = QAndroidJniObject::fromString("r");
    const QAndroidJniObject opened = resolver.callObjectMethod("openFileDescriptor",
        "(Landroid/net/Uri;Ljava/lang/String;)Landroid/os/ParcelFileDescriptor;",
        uri.object(), mode.object<jstring>());
    if (failed() || !opened.isValid()) return false;
    const int file = opened.callMethod<jint>("detachFd");
    if (failed() || file < 0) return false;

    char buffer[4096];
    ssize_t count;
    while ((count = read(file, buffer, sizeof buffer)) > 0) bytes->append(buffer, count);
    close(file);
    return count == 0 && !bytes->empty();
}
#endif

wxString LocalFile(const wxString& path)
{
    const wxString address = ContentAddress(path);
    if (address.IsEmpty()) return path;
#ifdef __OCPN__ANDROID__
    std::string bytes;
    if (!ReadContent(address, &bytes)) {
        // Android forgets the permission when OpenCPN ends. OpenCPN may be allowed to
        // read the file itself.
        const wxString direct = ContentPath(address);
        return !direct.IsEmpty() && wxFileName::IsFileReadable(direct) ? direct : wxString();
    }
    const wxString folder =
        *GetpPrivateApplicationDataLocation() + wxFileName::GetPathSeparator() + "tactics_pi";
    if (!wxDirExists(folder) && !wxFileName::Mkdir(folder, wxS_DIR_DEFAULT, wxPATH_MKDIR_FULL))
        return wxEmptyString;
    const wxString copy = folder + wxFileName::GetPathSeparator() + ContentName(address);
    wxFile file;
    if (!file.Create(copy, true) || file.Write(bytes.data(), bytes.size()) != bytes.size() ||
        !file.Close())
        return wxEmptyString;
    return copy;
#else
    return wxEmptyString;
#endif
}
