#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "CivTech/Libs/Crypto/Common/Crypto_Crc32.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Math/Common/Math_Hex.h"
#include "CivTech/Libs/Math/Common/Math_Random.h"
#include "CivTech/Libs/Platform/Common/Platform_IO.h"
#include "CivTech/Libs/Platform/Common/Platform_MemoryBuffer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include <cassert>
#include <cstdio>
#include <cwchar>
#include <memory>

namespace Serialization {
template IStream& IStream::operator>>(int&);
template IStream& IStream::operator>>(unsigned&);
template IStream& IStream::operator>>(short&);
template IStream& IStream::operator>>(unsigned short&);
template OStream& OStream::operator<<(const int&);
template OStream& OStream::operator<<(const unsigned&);
template OStream& OStream::operator<<(const short&);
template OStream& OStream::operator<<(const unsigned short&);
}

namespace Path {
void GetFileTitle(const wchar_t*, wchar_t*, size_t);
void GetFileExtension(const wchar_t*, wchar_t*, size_t);
void GetFilePath(const wchar_t*, wchar_t*, size_t);
void Concat(const wchar_t*, const wchar_t*, wchar_t*, size_t);
}

namespace Platform {
IO_RESULT OpenFile(const wchar_t*, FileData&);
IO_RESULT ReadFileAt(FileData&, size_t, size_t, MemoryBuffer&);
IO_RESULT CloseFile(FileData&);
}

static void CheckPlotProperties() {
    Data::TypedVariantVectorMap cache;
    Data::TypedVariantMap live;
    live.SetVariant(1, "before");
    {
        std::unique_ptr<Data::VariantContainer> single(
            live.EditManager()->CreateVariantContainer(Data::VariantContainerTypes::TYPED_VARIANT_SINGLE));
        static_cast<Data::TypedVariantSingle&>(*single).SetVariant(live.GetVariant(1));
        live.SetVariant(1, "after");
        Data::CopyPlotProperty(cache, 1, *single);
    }
    assert(std::strcmp(cache.GetVariant(1).GetValue().m_pchBuffer, "before") == 0);
    live.SetVariant(2, 45);
    Data::CopyPlotProperty(cache, 1, live);
    live.SetVariant(2, 70);
    const auto* nested = static_cast<const Data::TypedVariantMap*>(cache.GetVariant(1));
    assert(nested && static_cast<int>(nested->GetVariant(2)) == 45);
    Data::TypedVariantVector vector;
    vector.AddVariant(12);
    Data::CopyPlotProperty(cache, 1, vector);
    vector.Clear();
    const auto* entries = static_cast<const Data::TypedVariantVector*>(cache.GetVariant(1));
    assert(entries && static_cast<int>(*entries->GetVariant(0)) == 12);
    Data::TypedVariantVectorMap map;
    map.SetVariant(4, -1);
    Data::CopyPlotProperty(cache, 1, map);
    map.RemoveVariant(4);
    const auto* child = static_cast<const Data::TypedVariantVectorMap*>(cache.GetVariant(1));
    assert(child && static_cast<int>(child->GetVariant(4)) == -1);
}

static void CheckVariantFactories() {
    using Kind = Data::VariantContainerTypes;
    Data::TypedVariantManager manager;
    for (auto type : {Kind::TYPED_VARIANT_MAP, Kind::TYPED_VARIANT_VECTOR_MAP}) {
        auto* keyed = manager.CreateKeyedTypedVariantContainer(type);
        assert(keyed && keyed->GetType() == type && keyed->GetManager() == &manager);
        delete keyed;
    }
    assert(!manager.CreateKeyedTypedVariantContainer(Kind::TYPED_VARIANT_VECTOR));
    Data::TypedVariant value;
    auto& result = manager.CreateVariantContainer(value, Kind::TYPED_VARIANT_MAP);
    assert(&result == &value && value.GetType() == Data::VariantValueType::dvt_TypedVariantMap);
    auto* child = static_cast<Data::TypedVariantMap*>(value);
    assert(child && child->GetManager() == &manager);
    manager.DestroyVariant(value);
    value.Set(17);
    manager.CreateVariantContainer(value, static_cast<Kind>(-1));
    assert(value.GetType() == Data::VariantValueType::dvt_None);
}

int main() {
    CheckVariantFactories();
    CheckPlotProperties();
    Math::RandomPCG32 random;
    random.Seed(42);
    assert(random.Rand() == 0x4df1ccf9);
    assert(random.Rand() == 0xe5838752);
    assert(random.Rand() == 0x58ed9e10);
    assert(HEXVec_i::TRANSLATIONS[1].i == -1);
    assert(HEXVec_i::TRANSLATIONS_CLOCKWISE[1].j == 1);
    Crypto::CRC crc(0xedb88320);
    assert(crc.Calc("123456789", 9, 0xffffffff) == 0x340bc6d9);

    FAutoArchiveHeader header(AutoVariableString("Player"));
    assert(header.GetID() == 0xffffffff);
    assert(header.GetDebugName() == "Player -1--1-0");

    Data::TypedVariant value;
    value.Clear();
    assert(!value.operator bool() && !value.operator const Data::TypedVariantMap*());
    value.Set(11);
    assert(static_cast<unsigned>(value) == 11 && static_cast<int>(value) == 11);
    value.Set(2.5f);
    assert(static_cast<float>(value) == 2.5f);

    Data::TypedVariantMap map;
    map.SetVariant(17, 43);
    assert(map.GetSize() == 1 && map.FindVariant(17));
    assert(map.GetVariant(17).GetValue().m_iValue == 43);
    assert(map.toString() == "Unknown Variant Key(17)=Int(43)");
    Data::TypedVariantMap copy(map);
    map.SetVariant(17, -2);
    assert(copy.GetVariant(17).GetValue().m_iValue == 43);
    map.SetVariant(42, "text");
    assert(std::strcmp(map.GetVariant(42).GetValue().m_pchBuffer, "text") == 0);

    String::Buffer<16, String::ASCII> small;
    assert(small.Format("x=%d", 42));
    assert(!small.Format("%020d", 0));
    assert(std::strcmp(small.c_str(), "x=42") == 0);
    String::Buffer<260, String::UTF8> utf8;
    assert(utf8.TranslateFrom<String::WIDE_CHAR>(L"Caf\u00e9") == Platform::ConvertString_OK);
    assert(std::strcmp(utf8.c_str(), "Caf\xc3\xa9") == 0);
    String::Buffer<260, String::WIDE_CHAR> wide;
    assert(wide.TranslateFrom<String::UTF8>(utf8.c_str()) == Platform::ConvertString_OK);
    assert(std::wcscmp(wide.c_str(), L"Caf\u00e9") == 0);

    wchar_t path[64] = {};
    Path::Concat(L"root\\", L"/thing.test.lua", path, 64);
    assert(std::wcscmp(path, L"root\\thing.test.lua") == 0);
    wchar_t part[32] = {};
    Path::GetFileTitle(path, part, 32);
    assert(std::wcscmp(part, L"thing.test") == 0);
    Path::GetFileExtension(path, part, 32);
    assert(std::wcscmp(part, L".lua") == 0);
    Path::GetFilePath(path, part, 6);
    assert(std::wcscmp(part, L"root\\") == 0);

    FILE* output = std::fopen("range.bin", "wb");
    assert(output && std::fwrite("abcdef", 1, 6, output) == 6);
    std::fclose(output);
    Platform::FileData file;
    file.m_Flags = Platform::IO_FLAG_READ;
    assert(Platform::OpenFile(L"range.bin", file) == Platform::IO_OK && file.m_uiSize == 6);
    assert(Platform::OpenFile(L"range.bin", file) == Platform::IO_FAILED);
    unsigned char storage[5] = {};
    Platform::MemoryBuffer buffer(storage, sizeof(storage));
    assert(Platform::ReadFileAt(file, 2, 3, buffer) == Platform::IO_OK);
    assert(file.m_uiPos == 5 && buffer.GetOffset() == 3 && !std::memcmp(storage, "cde", 3));
    assert(Platform::CloseFile(file) == Platform::IO_OK && file.m_uiSize == 0);
    std::remove("range.bin");
}
