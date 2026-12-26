#include "Data/TypedVariantManager.hpp"

#include "Data/Variant.inl"
#include "Data/ArrayVariant.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantMap.hpp"
#include "Data/TypedVariantVector.hpp"
#include "Data/TypedVariantVectorMap.hpp"
#include "Data/VariantValueType.hpp"
#include "Platform/Memory.hpp"

#include <cstring>

namespace Platform { void* memcpy(void* destination, const void* source, std::size_t bytes); }

// Allocation records name the original source file.
#define DATA_TYPED_VARIANT_MANAGER_CPP \
    "../../Public/Mac/../../../CivTech/Libs/DataVariant/../../../CivTech/Libs/DataVariant/Data_TypedVariantManager.cpp"

namespace Data {

TypedVariantManager ms_DefaultTypedManager;

// Linux Civ6 VA 0x395e230
TypedVariantManager::TypedVariantManager() {}

// Linux Civ6 VA 0x395e390
TypedVariant& TypedVariantManager::CreateVariant(TypedVariant& variant, VariantValueType type, const void* data,
                                                 unsigned int size, unsigned int count, unsigned int flags) {
    variant.Clear();
    const unsigned int bytes = count * size;
    if (bytes == 0) {
        variant.m_value.Set(size, 0, nullptr, 0);
    } else if (flags & static_cast<unsigned int>(Flags::OwnsMemory)) {
        const bool created = CreateArrayBuffer(size, count, &variant.m_value);
        if (data && created) Platform::memcpy(variant.m_value.m_pBuffer, data, bytes);
    } else if (data) {
        variant.m_value.Set(size, count, const_cast<void*>(data), 0);
    }
    variant.SetType(type);
    return variant;
}

static std::size_t Length(const char* text) { return text ? std::strlen(text) : 0; }

// Linux Civ6 VA 0x395e310
TypedVariant& TypedVariantManager::CreateVariant(TypedVariant& variant, const char* value) {
    if (value && *value)
        return CreateVariant(variant, VariantValueType::dvt_char8, value, 1, Length(value) + 1,
                             static_cast<unsigned int>(Flags::OwnsMemory));
    return CreateVariant(variant, VariantValueType::dvt_char8, nullptr, 0, 0,
                         static_cast<unsigned int>(Flags::OwnsMemory));
}

// Linux Civ6 VA 0x395e680
TypedVariant& TypedVariantManager::CreateVariantMap(TypedVariant& variant) {
    auto* map = new (Platform::GetMemBlockType(), DATA_TYPED_VARIANT_MANAGER_CPP, 137, 3, 0) TypedVariantMap;
    map->SetManager(this);
    variant.Clear();
    variant.Set(map, static_cast<unsigned int>(Flags::OwnsMemory));
    return variant;
}

// Linux Civ6 VA 0x395e720
TypedVariant& TypedVariantManager::CreateVariantVector(TypedVariant& variant) {
    auto* vector = new (Platform::GetMemBlockType(), DATA_TYPED_VARIANT_MANAGER_CPP, 148, 3, 0) TypedVariantVector;
    vector->SetManager(this);
    variant.Clear();
    variant.Set(vector, static_cast<unsigned int>(Flags::OwnsMemory));
    return variant;
}

// Linux Civ6 VA 0x395e7c0
TypedVariant& TypedVariantManager::CreateVariantVectorMap(TypedVariant& variant) {
    auto* map = new (Platform::GetMemBlockType(), DATA_TYPED_VARIANT_MANAGER_CPP, 159, 3, 0) TypedVariantVectorMap;
    map->SetManager(this);
    variant.Clear();
    variant.Set(map, static_cast<unsigned int>(Flags::OwnsMemory));
    return variant;
}

// Linux Civ6 VA 0x395ebd0
TypedVariant& TypedVariantManager::CreateVariant(TypedVariant& variant, const TypedVariant& source) {
    variant.Clear();
    variant.Copy(source, this);
    return variant;
}

// Linux Civ6 VA 0x395ec00
void TypedVariantManager::DestroyVariant(TypedVariant& variant) { variant.DestroySelf(this); }

// Linux Civ6 VA 0x395ec10
TypedVariantManager& TypedVariantManager::GetDefault() { return ms_DefaultTypedManager; }

} // namespace Data
