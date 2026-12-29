#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.hpp"

#include "Variant.inl"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantVector.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantMap.hpp"
#include "Reconstruction/inc/Data/VariantVector.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

// Allocation records name the original source file.
#define DATA_VARIANT_CPP \
    R"(G:\BuildAgent\work\26d31e7d2eca7bbe\CivTech\Libs\DataVariant\Data_Variant.cpp)"

namespace Data {

// Linux XP2 RVA 0x2724960
ArrayVariant::operator float() const { return m_fValue; }

Serialization::OStream& operator<<(Serialization::OStream& stream, const VariantVector& value);
Serialization::OStream& operator<<(Serialization::OStream& stream, const ArrayVariant& value);
Serialization::IStream& operator>>(Serialization::IStream& stream, VariantMap& value);
Serialization::IStream& operator>>(Serialization::IStream& stream, ArrayVariant& value);

// Linux Civ6 VA 0x3967da0
void ArrayVariant::Serialize(Serialization::OStream& stream, VariantSerializationOptions options) const {
    stream << m_uiElementCount;
    stream << m_uiElementSize;
    if (HasFlag(Flags::IsChildVariantMap)) {
        stream << *m_pkVariantMap;
    } else if (HasFlag(Flags::IsChildVariantVector)) {
        // Civ6 writes nothing for an untyped vector.
    } else if (HasFlag(Flags::IsChildTypedVariantMap)) {
        m_pkTypedVariantMap->Serialize(stream, options);
    } else if (HasFlag(Flags::IsChildTypedVariantVector)) {
        m_pkTypedVariantVector->Serialize(stream, options);
    } else if (HasFlag(Flags::IsChildTypedVariantVectorMap)) {
        m_pkTypedVariantVectorMap->Serialize(stream, options);
    } else if (HasFlag(Flags::OwnsMemory)) {
        const uint bytes = GetElementSize() * GetElementCount();
        stream.Write(m_pBuffer, bytes);
    } else if (HasFlag(Flags::ValueIsLong)) {
        stream << m_uilValue;
    } else {
        stream << m_uiValue;
    }
}

// Linux Civ6 VA 0x3967ec0
Serialization::OStream& operator<<(Serialization::OStream& stream, const VariantMap& value) {
    int count = value.scalars.size();
    stream << count;
    for (auto entry = value.scalars.begin(); entry != value.scalars.end(); ++entry) {
        stream << entry->first;
        stream << entry->second.m_uiValue;
    }
    count = value.arrays.size();
    stream << count;
    for (auto entry = value.arrays.begin(); entry != value.arrays.end(); ++entry) {
        stream << entry->first;
        stream << entry->second;
    }
    return stream;
}

// Linux Civ6 VA 0x3968030
Serialization::OStream& operator<<(Serialization::OStream& stream, const VariantVector&) { return stream; }

// Linux Civ6 VA 0x3968040
Serialization::OStream& operator<<(Serialization::OStream& stream, const ArrayVariant& value) {
    value.Serialize(stream, VariantSerializationOptions::NoOptions);
    return stream;
}

// Linux Civ6 VA 0x3968060
void ArrayVariant::Unserialize(Serialization::IStream& stream, VariantManager* manager) {
    Clear();
    stream >> m_uiElementCount;
    stream >> m_uiElementSize;
    if (HasFlag(Flags::IsChildVariantMap)) {
        auto* map = new (Platform::GetMemBlockType(), DATA_VARIANT_CPP, 544, 1, 0) VariantMap;
        map->SetManager(manager);
        stream >> *map;
        Set(map, static_cast<uint>(Flags::OwnsMemory));
    } else if (HasFlag(Flags::IsChildVariantVector)) {
        auto* vector = new (Platform::GetMemBlockType(), DATA_VARIANT_CPP, 551, 1, 0) VariantVector;
        Set(vector, static_cast<uint>(Flags::OwnsMemory));
    } else if (HasFlag(Flags::IsChildTypedVariantMap)) {
        auto* map = new (Platform::GetMemBlockType(), DATA_VARIANT_CPP, 557, 1, 0) TypedVariantMap;
        map->Unserialize(stream, static_cast<TypedVariantManager*>(manager));
        Set(map, static_cast<uint>(Flags::OwnsMemory));
    } else if (HasFlag(Flags::IsChildTypedVariantVector)) {
        auto* vector = new (Platform::GetMemBlockType(), DATA_VARIANT_CPP, 563, 1, 0) TypedVariantVector;
        vector->Unserialize(stream, static_cast<TypedVariantManager*>(manager));
        Set(vector, static_cast<uint>(Flags::OwnsMemory));
    } else if (HasFlag(Flags::IsChildTypedVariantVectorMap)) {
        auto* map = new (Platform::GetMemBlockType(), DATA_VARIANT_CPP, 569, 1, 0) TypedVariantVectorMap;
        map->Unserialize(stream, static_cast<TypedVariantManager*>(manager));
        Set(map, static_cast<uint>(Flags::OwnsMemory));
    } else if (HasFlag(Flags::OwnsMemory)) {
        const uint bytes = GetElementSize() * GetElementCount();
        void* buffer = Platform::Malloc(bytes, DATA_VARIANT_CPP, 576, 1, 0);
        if (buffer) {
            stream.Read(Serialization::IStream::ReadRequest(bytes, 16), buffer, bytes);
            Set(GetElementSize(), GetElementCount(), buffer, static_cast<uint>(Flags::OwnsMemory));
        } else {
            stream.Skip(bytes);
        }
    } else if (HasFlag(Flags::ValueIsLong)) {
        stream >> m_uilValue;
    } else {
        stream >> m_uiValue;
        // An unowned array wrote only its address.
        if (HasFlag(Flags::ValueIsArray)) {
            m_pBuffer = nullptr;
            m_uiElementCount = 0;
        }
    }
}

// Linux Civ6 VA 0x3968470
Serialization::IStream& operator>>(Serialization::IStream& stream, VariantMap& value) {
    value.Clear(nullptr);
    int count;
    int key;
    unsigned int scalar;
    stream >> count;
    for (int i = 0; i < count; ++i) {
        stream >> key;
        stream >> scalar;
        value.SetVariant(key, scalar);
    }
    ArrayVariant array;
    stream >> count;
    for (int i = 0; i < count; ++i) {
        stream >> key;
        stream >> array;
        value.SetVariant(key, array);
    }
    return stream;
}

// Linux Civ6 VA 0x3968550
Serialization::IStream& operator>>(Serialization::IStream& stream, VariantVector&) { return stream; }

// Linux Civ6 VA 0x3968560
Serialization::IStream& operator>>(Serialization::IStream& stream, ArrayVariant& value) {
    value.Unserialize(stream, nullptr);
    return stream;
}

} // namespace Data
