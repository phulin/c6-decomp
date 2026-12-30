#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include <cstring>

namespace Platform { void* memcpy(void* destination, const void* source, std::size_t bytes); }

// Allocation records name the original source file.
#define DATA_TYPED_VARIANT_MANAGER_CPP \
    R"(G:\BuildAgent\work\26d31e7d2eca7bbe\CivTech\Libs\DataVariant\Data_TypedVariantManager.cpp)"

namespace Data {

// Windows XP2 RVA 0x99d7c0 inlines the base constructor.
TypedVariantManager::TypedVariantManager() {}

TypedVariantManager ms_DefaultTypedManager;
static TypedVariant ms_EmptyTypedVariant;

// Linux Civ6 VA 0x395e390
TypedVariant& TypedVariantManager::CreateVariant(TypedVariant& variant, VariantValueType type, const void* data,
                                                 unsigned int size, unsigned int count, unsigned int flags) {
    variant.Clear();
    const unsigned int bytes = count * size;
    if (bytes) {
        if (flags & static_cast<unsigned int>(Flags::OwnsMemory)) {
            const bool created = CreateArrayBuffer(size, count, &variant.m_value);
            if (created && data) Platform::memcpy(variant.m_value.m_pBuffer, data, bytes);
        } else if (data) {
            variant.m_value.Set(size, count, const_cast<void*>(data), 0);
        }
    } else {
        variant.m_value.Set(size, 0, nullptr, 0);
    }
    variant.SetType(type);
    return variant;
}

// Linux Civ6 VA 0x395e310
TypedVariant& TypedVariantManager::CreateVariant(TypedVariant& variant, const char* value) {
    if (value && *value)
        return CreateVariant(variant, VariantValueType::dvt_char8, value, 1, static_cast<unsigned>(Platform::strlen(value)) + 1,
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

// Windows XP2 RVA 0x99dcc0
TypedVariant& TypedVariantManager::CreateVariantContainer(TypedVariant& value, VariantContainerTypes type) {
    auto* container = CreateVariantContainer(type);
    value.Clear();
    if (container) {
        constexpr unsigned flags = static_cast<unsigned>(Flags::OwnsMemory);
        switch (type) {
        case VariantContainerTypes::VARIANT_MAP:
            value.Set(static_cast<VariantMap*>(container), flags);
            break;
        case VariantContainerTypes::VARIANT_VECTOR:
            value.Set(static_cast<VariantVector*>(container), flags);
            break;
        case VariantContainerTypes::TYPED_VARIANT_MAP:
            value.Set(static_cast<TypedVariantMap*>(container), flags);
            break;
        case VariantContainerTypes::TYPED_VARIANT_VECTOR_MAP:
            value.Set(static_cast<TypedVariantVectorMap*>(container), flags);
            break;
        case VariantContainerTypes::TYPED_VARIANT_VECTOR:
            value.Set(static_cast<TypedVariantVector*>(container), flags);
            break;
        default:
            break;
        }
    }
    return value;
}

// Windows XP2 RVA 0x99dd60
VariantContainer* TypedVariantManager::CreateVariantContainer(VariantContainerTypes type) {
    switch (type) {
    case VariantContainerTypes::VARIANT_MAP: {
        VariantContainer* container = new (Platform::GetMemBlockType(), DATA_TYPED_VARIANT_MANAGER_CPP, 209, 3, 0) VariantMap;
        container->SetManager(this);
        return container;
    }
    case VariantContainerTypes::VARIANT_VECTOR: {
        VariantContainer* container = new (Platform::GetMemBlockType(), DATA_TYPED_VARIANT_MANAGER_CPP, 217, 3, 0) VariantVector;
        container->SetManager(this);
        return container;
    }
    case VariantContainerTypes::TYPED_VARIANT_MAP: {
        VariantContainer* container = new (Platform::GetMemBlockType(), DATA_TYPED_VARIANT_MANAGER_CPP, 224, 3, 0) TypedVariantMap;
        container->SetManager(this);
        return container;
    }
    case VariantContainerTypes::TYPED_VARIANT_VECTOR_MAP: {
        VariantContainer* container = new (Platform::GetMemBlockType(), DATA_TYPED_VARIANT_MANAGER_CPP, 232, 3, 0) TypedVariantVectorMap;
        container->SetManager(this);
        return container;
    }
    case VariantContainerTypes::TYPED_VARIANT_VECTOR: {
        VariantContainer* container = new (Platform::GetMemBlockType(), DATA_TYPED_VARIANT_MANAGER_CPP, 239, 3, 0) TypedVariantVector;
        container->SetManager(this);
        return container;
    }
    case VariantContainerTypes::TYPED_VARIANT_SINGLE: {
        VariantContainer* container = new (Platform::GetMemBlockType(), DATA_TYPED_VARIANT_MANAGER_CPP, 247, 3, 0) TypedVariantSingle;
        container->SetManager(this);
        return container;
    }
    default:
        return nullptr;
    }
}

// Windows XP2 RVA 0x99d860
TypedVariantKeyedContainer* TypedVariantManager::CreateKeyedTypedVariantContainer(VariantContainerTypes type) {
    switch (type) {
    case VariantContainerTypes::TYPED_VARIANT_MAP: {
        TypedVariantKeyedContainer* container = new (Platform::GetMemBlockType(), DATA_TYPED_VARIANT_MANAGER_CPP, 264, 3, 0) TypedVariantMap;
        container->SetManager(this);
        return container;
    }
    case VariantContainerTypes::TYPED_VARIANT_VECTOR_MAP: {
        TypedVariantKeyedContainer* container = new (Platform::GetMemBlockType(), DATA_TYPED_VARIANT_MANAGER_CPP, 272, 3, 0) TypedVariantVectorMap;
        container->SetManager(this);
        return container;
    }
    default:
        return nullptr;
    }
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

TypedVariant& TypedVariantManager::CreateVariant(TypedVariant& value, const int* data, unsigned count) {
    return CreateVariant(value, VariantValueType::dvt_Int32, data, sizeof(*data), count,
                         static_cast<unsigned>(Flags::OwnsMemory));
}

TypedVariant& TypedVariantManager::CreateVariant(TypedVariant& value, const unsigned* data, unsigned count) {
    return CreateVariant(value, VariantValueType::dvt_UInt32, data, sizeof(*data), count,
                         static_cast<unsigned>(Flags::OwnsMemory));
}

TypedVariant& TypedVariantManager::CreateVariant(TypedVariant& value, const std::int64_t* data, unsigned count) {
    return CreateVariant(value, VariantValueType::dvt_Int64, data, sizeof(*data), count,
                         static_cast<unsigned>(Flags::OwnsMemory));
}

TypedVariant& TypedVariantManager::CreateVariant(TypedVariant& value, const std::uint64_t* data, unsigned count) {
    return CreateVariant(value, VariantValueType::dvt_UInt64, data, sizeof(*data), count,
                         static_cast<unsigned>(Flags::OwnsMemory));
}

TypedVariant& TypedVariantManager::CreateVariant(TypedVariant& value, const float* data, unsigned count) {
    return CreateVariant(value, VariantValueType::dvt_Float, data, sizeof(*data), count,
                         static_cast<unsigned>(Flags::OwnsMemory));
}

TypedVariant& TypedVariantManager::CreateVariant(TypedVariant& value, const bool* data, unsigned count) {
    return CreateVariant(value, VariantValueType::dvt_Bool, data, sizeof(*data), count,
                         static_cast<unsigned>(Flags::OwnsMemory));
}

} // namespace Data
