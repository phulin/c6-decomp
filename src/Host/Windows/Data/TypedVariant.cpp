#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"

#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.hpp"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantVector.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Variant.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantMap.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantType.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValueType.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

// Allocation records name the original source file.
#define DATA_TYPED_VARIANT_CPP \
    R"(G:\BuildAgent\work\26d31e7d2eca7bbe\CivTech\Libs\DataVariant\Data_TypedVariant.cpp)"

namespace Data {

// Linux Civ6 VA 0x395dcf0
TypedVariant::~TypedVariant() { DestroySelf(nullptr); }

// Linux Civ6 VA 0x395dd10
void TypedVariant::DestroySelf(VariantManager* manager) {
    if (m_value.HasFlag(Flags::OwnsMemory)) {
        if (m_type.GetType() == VariantValueType::dvt_VariantMap
            || m_type.GetType() == VariantValueType::dvt_TypedVariantMap
            || m_type.GetType() == VariantValueType::dvt_TypedVariantVector
            || m_type.GetType() == VariantValueType::dvt_TypedVariantVectorMap) {
            delete static_cast<VariantContainer*>(m_value.m_pBuffer);
        } else if (m_value.HasFlag(Flags::ValueIsArray) && m_value.m_pBuffer) {
            if (manager) manager->FreeArrayBuffer(&m_value);
            else Platform::Free(m_value.m_pBuffer);
        }
    }
    m_type.Clear();
    m_value.Clear();
}

// Linux Civ6 VA 0x395ddd0
void TypedVariant::Copy(const TypedVariant& source, TypedVariantManager* manager) {
    DestroySelf(manager);
    if (source.GetType() == VariantValueType::dvt_VariantMap) {
        // Civ6 does not copy an untyped map.
    } else if (source.GetType() == VariantValueType::dvt_TypedVariantMap) {
        SetType(source.GetType());
        auto* map = new (Platform::GetMemBlockType(), DATA_TYPED_VARIANT_CPP, 73, 1, 0) TypedVariantMap;
        map->SetManager(manager);
        if (source.m_value.m_pkTypedVariantMap) *map = *source.m_value.m_pkTypedVariantMap;
        Set(map, static_cast<uint>(Flags::OwnsMemory));
    } else if (source.GetType() == VariantValueType::dvt_TypedVariantVector) {
        SetType(source.GetType());
        auto* vector = new (Platform::GetMemBlockType(), DATA_TYPED_VARIANT_CPP, 84, 1, 0) TypedVariantVector;
        vector->SetManager(manager);
        if (source.m_value.m_pkTypedVariantVector) *vector = *source.m_value.m_pkTypedVariantVector;
        Set(vector, static_cast<uint>(Flags::OwnsMemory));
    } else if (source.GetType() == VariantValueType::dvt_TypedVariantVectorMap) {
        SetType(source.GetType());
        auto* map = new (Platform::GetMemBlockType(), DATA_TYPED_VARIANT_CPP, 94, 1, 0) TypedVariantVectorMap;
        map->SetManager(manager);
        if (source.m_value.m_pkTypedVariantVectorMap) *map = *source.m_value.m_pkTypedVariantVectorMap;
        Set(map, static_cast<uint>(Flags::OwnsMemory));
    } else if (source.m_value.HasFlag(Flags::ValueIsArray)) {
        const void* buffer = source.m_value.m_pBuffer;
        if (manager && buffer) {
            manager->CreateVariant(*this, source.GetType(), source.m_value.m_pBuffer, source.GetElementSize(),
                                   source.GetElementCount(), static_cast<uint>(Flags::OwnsMemory));
        }
    } else {
        SetType(source.GetType());
        m_value.m_ilValue = source.m_value.m_ilValue;
        if (source.m_value.HasFlag(Flags::ValueIsLong)) m_value.SetFlags(Flags::ValueIsLong);
    }
}

// Linux Civ6 VA 0x395e0d0
TypedVariant& TypedVariant::operator=(TypedVariant&& source) {
    m_type = source.m_type;
    m_value = source.m_value;
    source.Clear();
    return *this;
}

// Linux Civ6 VA 0x395e0f0
TypedVariant& TypedVariant::operator=(const TypedVariant& source) {
    m_type = source.m_type;
    m_value = source.m_value;
    return *this;
}

// Linux Civ6 VA 0x395e100
TypedVariant::TypedVariant(const TypedVariant& source) {
    m_type = source.m_type;
    m_value = source.m_value;
}

// Linux Civ6 VA 0x395e130
TypedVariant::TypedVariant(TypedVariant&& source) {
    m_type = source.m_type;
    m_value = source.m_value;
    source.Clear();
}

// Linux Civ6 VA 0x395e1a0
inline TypedVariantVector& TypedVariantVector::operator=(const TypedVariantVector& source) {
    Copy(source);
    return *this;
}

// Linux Civ6 VA 0x395eeb0
TypedVariant::TypedVariant(TypedVariantMap* map, uint flags) {
    m_type.m_type = VariantValueType::dvt_TypedVariantMap;
    m_value.Set(map, flags);
}

// Linux Civ6 VA 0x395eef0
TypedVariant::TypedVariant(VariantMap* map, uint flags) {
    m_type.m_type = VariantValueType::dvt_VariantMap;
    m_value.Set(map, flags);
}

// Linux Civ6 VA 0x395ef30
TypedVariant::TypedVariant(TypedVariantVector* vector, uint flags) {
    m_type.m_type = VariantValueType::dvt_TypedVariantVector;
    m_value.Set(vector, flags);
}

// Linux Civ6 VA 0x395ef70
void TypedVariant::Serialize(Serialization::OStream& stream, VariantSerializationOptions options) const {
    const short type = static_cast<short>(m_type.m_type);
    stream << type;
    const short modifiers = static_cast<short>(m_type.m_modifiers);
    stream << modifiers;
    m_value.Serialize(stream, options);
}

// Linux Civ6 VA 0x395efd0
Serialization::OStream& operator<<(Serialization::OStream& stream, const TypedVariant& value) {
    value.Serialize(stream, VariantSerializationOptions::NoOptions);
    return stream;
}

// Linux Civ6 VA 0x395eff0
void TypedVariant::Unserialize(Serialization::IStream& stream, TypedVariantManager* manager) {
    Clear();
    short value;
    stream >> value;
    m_type.m_type = static_cast<VariantValueType>(value);
    stream >> value;
    m_type.m_modifiers = static_cast<VariantModifierType>(value);
    m_value.Unserialize(stream, manager);
}

// Linux Civ6 VA 0x395f050
Serialization::IStream& operator>>(Serialization::IStream& stream, TypedVariant& value) {
    value.Unserialize(stream, nullptr);
    return stream;
}

// Linux Civ6 VA 0x39673c0
TypedVariant::operator const TypedVariantKeyedContainer*() const {
    if (m_type.GetType() == VariantValueType::dvt_TypedVariantMap || m_type.GetType() == VariantValueType::dvt_TypedVariantVectorMap)
        return static_cast<const TypedVariantKeyedContainer*>(m_value.m_pBuffer);
    return nullptr;
}

// Linux Civ6 VA 0x39673f0
TypedVariant::operator TypedVariantKeyedContainer*() {
    if (m_type.GetType() == VariantValueType::dvt_TypedVariantMap || m_type.GetType() == VariantValueType::dvt_TypedVariantVectorMap)
        return static_cast<TypedVariantKeyedContainer*>(m_value.m_pBuffer);
    return nullptr;
}

// Linux Civ6 VA 0x3967420
TypedVariant::operator const VariantContainer*() const {
    if (m_type.GetType() == VariantValueType::dvt_VariantMap || m_type.GetType() == VariantValueType::dvt_VariantVector
        || m_type.GetType() == VariantValueType::dvt_TypedVariantMap
        || m_type.GetType() == VariantValueType::dvt_TypedVariantVector
        || m_type.GetType() == VariantValueType::dvt_TypedVariantVectorMap) {
        return static_cast<const VariantContainer*>(m_value.m_pBuffer);
    }
    return nullptr;
}

// Linux Civ6 VA 0x3967480
TypedVariant::operator VariantContainer*() {
    if (m_type.GetType() == VariantValueType::dvt_VariantMap || m_type.GetType() == VariantValueType::dvt_VariantVector
        || m_type.GetType() == VariantValueType::dvt_TypedVariantMap
        || m_type.GetType() == VariantValueType::dvt_TypedVariantVector
        || m_type.GetType() == VariantValueType::dvt_TypedVariantVectorMap) {
        return static_cast<VariantContainer*>(m_value.m_pBuffer);
    }
    return nullptr;
}

// Linux Civ6 VA 0x39674e0
ArrayVariant::operator const VariantContainer*() const {
    if (HasFlag(Flags::IsChildVariantMap) || HasFlag(Flags::IsChildTypedVariantMap) || HasFlag(Flags::IsChildVariantVector)
        || HasFlag(Flags::IsChildTypedVariantVector) || HasFlag(Flags::IsChildTypedVariantVectorMap)) {
        return static_cast<const VariantContainer*>(m_pBuffer);
    }
    return nullptr;
}

// Linux Civ6 VA 0x3967540
ArrayVariant::operator VariantContainer*() {
    if (HasFlag(Flags::IsChildVariantMap) || HasFlag(Flags::IsChildTypedVariantMap) || HasFlag(Flags::IsChildVariantVector)
        || HasFlag(Flags::IsChildTypedVariantVector) || HasFlag(Flags::IsChildTypedVariantVectorMap)) {
        return static_cast<VariantContainer*>(m_pBuffer);
    }
    return nullptr;
}

} // namespace Data
