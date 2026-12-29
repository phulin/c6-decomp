#include "Reconstruction/inc/Data/VariantManager.hpp"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"

#include "Variant.inl"
#include "CivTech/Libs/Crypto/Common/Crypto_Crc32.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantModifierType.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValueType.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.parts/PaletteAllocator.inl"

#include <cstring>

namespace Platform {
void* memcpy(void* destination, const void* source, std::size_t bytes);
int strcmp(const char* left, const char* right);
char* strcpy(char* destination, const char* source);
} // namespace Platform

namespace Data {

VariantManager ms_DefaultManager;

namespace {
VariantKey (*s_KeyCreator)(const char*) = VariantManager::DefaultKeyCreator;

std::size_t Length(const char* text) { return std::strlen(text); }
char* CopyText(char* destination, const char* source) { return Platform::strcpy(destination, source); }
int CompareText(const char* left, const char* right) { return Platform::strcmp(left, right); }
} // namespace

// Allocation records name the original source file.
#define DATA_VARIANT_CPP \
    R"(G:\BuildAgent\work\26d31e7d2eca7bbe\CivTech\Libs\DataVariant\Data_Variant.cpp)"

// Linux Civ6 VA 0x3968580
VariantKey VariantManager::DefaultKeyCreator(const char* name) {
    static const Crypto::CRC s_kCRC(0xedb88320);
    return s_kCRC.CalcString(name, 0xffffffff);
}

// Linux Civ6 VA 0x395ec20
VariantManager::VariantManager() {}

// Windows XP2 RVA 0x99d7c0 inlines the base constructor.
TypedVariantManager::TypedVariantManager() {}

// Linux Civ6 VA 0x396a0b0 0x396a120
VariantManager::~VariantManager() { allocator.Release(); }

// Linux Civ6 VA 0x396a140
void VariantManager::RegisterKey(VariantKey key, VariantValueType type, VariantModifierType modifiers) {
    types[key] = VariantType(type, modifiers);
}

// Linux Civ6 VA 0x396a180
VariantKey VariantManager::RegisterKey(const char* name, VariantValueType type, VariantModifierType modifiers) {
    const VariantKey key = CreateKey(name);
    RegisterKey(key, name, type, modifiers);
    return key;
}

// Linux Civ6 VA 0x396a1c0
void VariantManager::RegisterKey(VariantKey key, const char* name, VariantValueType type, VariantModifierType modifiers) {
    types[key] = VariantType(type, modifiers);
    if (name && *name) {
        auto found = names.find(key);
        if (found == names.end()) {
            const unsigned int length = Length(name);
            char* copy = static_cast<char*>(allocator.Alloc(length + 1, 1));
            if (copy) {
                CopyText(copy, name);
                names[key] = copy;
            }
        } else {
            CompareText(name, found->second);
        }
    }
}

// Linux Civ6 VA 0x396a2b0
VariantKey VariantManager::RegisterKey(const char* name) {
    const VariantKey key = CreateKey(name);
    if (!FindKey(key, nullptr, nullptr))
        RegisterKey(key, name, static_cast<VariantValueType>(0), static_cast<VariantModifierType>(0));
    return key;
}

// Linux Civ6 VA 0x3967ad0
bool VariantManager::FindKey(VariantKey key, const VariantType** type, const char** name) const {
    auto entry = types.find(key);
    if (entry != types.end()) {
        if (type) *type = &(*entry).second;
        if (name) {
            auto text = names.find(key);
            *name = text != names.end() ? (*text).second : nullptr;
        }
        return true;
    }
    return false;
}

// Linux Civ6 VA 0x396a320
void VariantManager::Clear() {
    names.clear();
    types.clear();
    allocator.Release();
}

// Linux Civ6 VA 0x396a350
VariantKey VariantManager::CreateKey(const char* name) const { return s_KeyCreator(name); }

// Linux Civ6 VA 0x396a360
bool VariantManager::CreateArrayBuffer(unsigned int size, unsigned int count, ArrayVariant* array) {
    void* buffer = Platform::Malloc(size * count, DATA_VARIANT_CPP, 1414, 1, 0);
    if (buffer) {
        array->Set(size, count, buffer, static_cast<unsigned int>(ArrayVariant::ElementFlags::OwnsMemory));
        return true;
    }
    return false;
}

// Linux Civ6 VA 0x396a3c0
bool VariantManager::ResizeArrayBuffer(unsigned int size, unsigned int count, ArrayVariant* array) {
    if (array->HasFlag(ArrayVariant::ElementFlags::OwnsMemory) || !array->m_pBuffer) {
        const unsigned int bytes = size * count;
        const unsigned int oldBytes = array->GetElementCount() * array->GetElementSize();
        void* buffer = Platform::Malloc(bytes, DATA_VARIANT_CPP, 1433, 1, 0);
        if (buffer) {
            if (array->m_pBuffer) {
                Platform::memcpy(buffer, array->m_pBuffer, bytes < oldBytes ? bytes : oldBytes);
                Platform::Free(array->m_pBuffer);
            }
            array->Set(size, count, buffer, static_cast<unsigned int>(ArrayVariant::ElementFlags::OwnsMemory));
            return true;
        }
    }
    return false;
}

// Linux Civ6 VA 0x396a490
bool VariantManager::FreeArrayBuffer(ArrayVariant* array) {
    if (array->HasFlag(ArrayVariant::ElementFlags::OwnsMemory) && array->m_pBuffer) {
        Platform::Free(array->m_pBuffer);
        array->m_pBuffer = nullptr;
        return true;
    }
    return false;
}

// Linux Civ6 VA 0x396a4d0
void VariantManager::RegisterDefaultKeyCreator(VariantKey (*creator)(const char*)) {
    s_KeyCreator = creator ? creator : DefaultKeyCreator;
}

} // namespace Data
