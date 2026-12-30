#include "CivTech/Libs/FileSystem/Common/Path_Builder.h"

#include <cassert>
#include <string>

int main() {
    using namespace Path;
    char16_t out[32] = u"unchanged";
    const auto path = u"a.b\\dir/file.mod.lua";
    assert(GetFileExtension(u"a.b/file", out, 32) == -1);
    assert(GetFileExtension(path, out, 4) == 4);
    assert(std::u16string(out) == u"unchanged");
    assert(GetFileExtension(path, out, 5) == 4 && std::u16string(out) == u".lua");
    assert(GetFileName(path, nullptr, 0) == 12);
    assert(GetFileName(path, out, 32) == 12 && std::u16string(out) == u"file.mod.lua");
    assert(GetFileTitle(path, out, 32) == 8 && std::u16string(out) == u"file.mod");
    assert(GetFileTitle(u"dir/.mod", out, 32) == 0 && !out[0]);
    assert(GetFileTitle(u"a.b/file", out, 32) == 4 && std::u16string(out) == u"file");
    assert(GetFileName(u"C:file", out, 32) == 4 && std::u16string(out) == u"file");
    assert(GetFileName(u"dir/", out, 32) == 0 && !out[0]);
    assert(GetFileName(u"", out, 32) == 0 && !out[0]);
    assert(GetFilePath(u"C:file", out, 32) == -1);
    assert(GetFilePath(u"file", out, 32) == 4 && std::u16string(out) == u"file");
    out[8] = out[9] = out[10] = u'x';
    assert(GetFilePath(path, out, 9) == 8 && std::u16string(out) == u"a.b\\dir/");
    assert(!out[9] && out[10] == u'x');
    assert(Concat(u"one", u"two", nullptr, 0) == 7);
    assert(Concat(u"one", u"two", out, 8) == 7 && std::u16string(out) == u"one/two");
    assert(Concat(u"one\\", u"/two", out, 8) == 7 && std::u16string(out) == u"one\\two");
    assert(Concat(u"one/", u"two", out, 7) == 7 && std::u16string(out) == u"one\\two");
    assert(Concat(u"", u"two", out, 4) == 3 && std::u16string(out) == u"two");
    assert(Concat(u"one", u"", out, 4) == 3 && std::u16string(out) == u"one");

    wchar_t wide[32] = {};
    assert(GetFileTitle(L"maps/test.lua", wide, 32) == 4 && std::wstring(wide) == L"test");
    assert(Concat(L"maps", L"test.lua", wide, 32) == 13 && std::wstring(wide) == L"maps/test.lua");
}
