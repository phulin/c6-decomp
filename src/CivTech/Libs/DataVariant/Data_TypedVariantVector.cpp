#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantVector.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantContainerTypes.hpp"

namespace Data {

VariantContainerTypes TypedVariantVector::GetType() const {
    return VariantContainerTypes::TYPED_VARIANT_VECTOR;
}

} // namespace Data

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValueType.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

#include <cstring>

namespace Platform { namespace Details {
template<class T> std::size_t impl_strlen(const T* text);
} }

// Linux Civ6 VA 0x396a690
AutoVariableString& operator<<(AutoVariableString& text, const Data::TypedVariant& value) {
    text += value.toString();
    return text;
}

namespace Data {

extern TypedVariantManager ms_DefaultTypedManager;

namespace {
std::size_t Length(const char* text) { return text ? std::strlen(text) : 0; }
std::size_t Length(const char16_t* text) { return text ? Platform::Details::impl_strlen(text) : 0; }

void CreateType(TypedVariantManager* manager, TypedVariant& variant, VariantValueType type) {
    variant.SetType(type);
    switch (type) {
    case VariantValueType::dvt_TypedVariantVector: manager->CreateVariantVector(variant); break;
    case VariantValueType::dvt_TypedVariantMap: manager->CreateVariantMap(variant); break;
    case VariantValueType::dvt_TypedVariantVectorMap: manager->CreateVariantVectorMap(variant); break;
    default: break;
    }
}
} // namespace

// Linux Civ6 VA 0x3963330
void TypedVariantVector::Serialize(Serialization::OStream& stream, VariantSerializationOptions options) const {
    const unsigned int count = entries.size();
    stream << count;
    for (auto entry = entries.begin(); entry != entries.end(); ++entry) entry->Serialize(stream, options);
}

using ::operator<<;

// Linux Civ6 VA 0x39633a0
Serialization::OStream& operator<<(Serialization::OStream& stream, const TypedVariantVector& value) {
    value.Serialize(stream, VariantSerializationOptions::NoOptions);
    return stream;
}

// Linux Civ6 VA 0x39633c0
void TypedVariantVector::Unserialize(Serialization::IStream& stream, TypedVariantManager* value) {
    Clear();
    if (value) SetManager(value);
    unsigned int count;
    stream >> count;
    for (unsigned int i = 0; i < count; ++i) {
        TypedVariant& variant = entries.push_back();
        variant.Unserialize(stream, GetManager());
    }
}

// Linux Civ6 VA 0x3963450
void TypedVariantVector::Clear() {
    for (auto entry = entries.begin(); entry != entries.end(); ++entry) Clear(*entry);
    entries.clear();
}

// Linux Civ6 VA 0x39634a0
Serialization::IStream& operator>>(Serialization::IStream& stream, TypedVariantVector& value) {
    value.Unserialize(stream, nullptr);
    return stream;
}

// Linux Civ6 VA 0x39634c0
TypedVariantVector::TypedVariantVector() { SetManager(&ms_DefaultTypedManager); }

// Linux Civ6 VA 0x3963520
TypedVariantVector::TypedVariantVector(TypedVariantManager* value) {
    SetManager(value);
}

// Linux Civ6 VA 0x3963580 0x39635d0
TypedVariantVector::~TypedVariantVector() { Clear(); }

// Linux Civ6 VA 0x39635f0
void TypedVariantVector::SetManager(VariantManager* value) {
    for (auto entry = entries.begin(); entry != entries.end(); ++entry) {
        VariantContainer* container = *entry;
        if (container) container->SetManager(value);
    }
    SetManager_Base(value);
}

// Linux Civ6 VA 0x3963660
TypedVariant* TypedVariantVector::AddVariant(bool value) {
    entries.push_back(TypedVariant(value));
    return &entries.back();
}

// Linux Civ6 VA 0x39636b0
TypedVariant* TypedVariantVector::AddVariant(int value) {
    entries.push_back(TypedVariant(value));
    return &entries.back();
}

// Linux Civ6 VA 0x3963700
TypedVariant* TypedVariantVector::AddVariant(unsigned int value) {
    entries.push_back(TypedVariant(value));
    return &entries.back();
}

// Linux Civ6 VA 0x3963750
TypedVariant* TypedVariantVector::AddVariant(float value) {
    entries.push_back(TypedVariant(value));
    return &entries.back();
}

// Linux Civ6 VA 0x39637a0
TypedVariant* TypedVariantVector::AddVariant(const char* value) {
    if (value && *value) return AddVariant(VariantValueType::dvt_char8, value, 1, Length(value) + 1);
    return AddVariant(VariantValueType::dvt_char8, nullptr, 0, 0);
}

// Linux Civ6 VA 0x3963800
TypedVariant* TypedVariantVector::AddVariant(VariantValueType type, const void* data, unsigned int size,
                                             unsigned int count) {
    TypedVariant variant;
    GetManager()->CreateVariant(variant, type, data, size, count,
                                static_cast<unsigned int>(ArrayVariant::ElementFlags::OwnsMemory));
    entries.push_back(std::move(variant));
    return &entries.back();
}

// Linux Civ6 VA 0x39638a0
TypedVariant* TypedVariantVector::AddVariant(const char16_t* value) {
    if (value && *value) return AddVariant(VariantValueType::dvt_char16, value, 2, Length(value) + 1);
    return AddVariant(VariantValueType::dvt_char16, nullptr, 0, 0);
}

// Linux Civ6 VA 0x3963900
TypedVariant* TypedVariantVector::AddVariant(const bool* values, unsigned int count) {
    return AddVariant(VariantValueType::dvt_Bool, values, sizeof(bool), count);
}

// Linux Civ6 VA 0x3963920
TypedVariant* TypedVariantVector::AddVariant(const int* values, unsigned int count) {
    return AddVariant(VariantValueType::dvt_Int32, values, sizeof(int), count);
}

// Linux Civ6 VA 0x3963940
TypedVariant* TypedVariantVector::AddVariant(const unsigned int* values, unsigned int count) {
    return AddVariant(VariantValueType::dvt_UInt32, values, sizeof(unsigned int), count);
}

// Linux Civ6 VA 0x3963960
TypedVariant* TypedVariantVector::AddVariant(const float* values, unsigned int count) {
    return AddVariant(VariantValueType::dvt_Float, values, sizeof(float), count);
}

// Linux Civ6 VA 0x3963980
TypedVariant* TypedVariantVector::AddVariant(const TypedVariant& value) {
    TypedVariant variant;
    entries.push_back(variant);
    GetManager()->CreateVariant(entries.back(), value);
    return &entries.back();
}

// Linux Civ6 VA 0x3963a10
TypedVariant* TypedVariantVector::AddVariant(TypedVariant&& value) {
    TypedVariant variant;
    entries.push_back(variant);
    entries.back() = std::move(value);
    return &entries.back();
}

// Linux Civ6 VA 0x3963a90
TypedVariant* TypedVariantVector::AddVariantType(VariantValueType type) {
    TypedVariant variant;
    entries.push_back(variant);
    CreateType(GetManager(), entries.back(), type);
    return &entries.back();
}

// Linux Civ6 VA 0x3963b80
TypedVariant* TypedVariantVector::InsertVariant(unsigned int index, const TypedVariant& value) {
    if (index < entries.size()) {
        TypedVariant variant;
        entries.push_back(variant);
        unsigned int i = entries.size() - 2;
        do {
            entries[i + 1] = std::move(entries[i]);
        } while (i-- != index);
        entries[index].Copy(value, GetManager());
        return &entries[index];
    }
    entries.push_back(value);
    return &entries.back();
}

// Linux Civ6 VA 0x3963c80
TypedVariant* TypedVariantVector::InsertVariantType(unsigned int index, VariantValueType type) {
    if (index < entries.size()) {
        TypedVariant variant;
        entries.push_back(variant);
        unsigned int i = entries.size() - 2;
        do {
            entries[i + 1] = std::move(entries[i]);
        } while (i-- != index);
        CreateType(GetManager(), entries[index], type);
        return &entries[index];
    }
    AddVariantType(type);
    return &entries.back();
}

// Linux Civ6 VA 0x3963d80
TypedVariant* TypedVariantVector::GetVariant(unsigned int index) {
    if (index < entries.size()) return &entries.at(index);
    return nullptr;
}

// Linux Civ6 VA 0x3963db0
const TypedVariant* TypedVariantVector::GetVariant(unsigned int index) const {
    if (index < entries.size()) return &entries.at(index);
    return nullptr;
}

// Linux Civ6 VA 0x3963de0
bool TypedVariantVector::RemoveVariant(TypedVariant* variant) {
    for (auto entry = entries.begin(); entry != entries.end(); ++entry) {
        if (entry == variant) {
            Clear(*entry);
            entries.erase(entry);
            return true;
        }
    }
    return false;
}

// Linux Civ6 VA 0x3963e50
void TypedVariantVector::Clear(TypedVariant& variant) { variant.DestroySelf(manager); }

// Linux Civ6 VA 0x3963e60
bool TypedVariantVector::RemoveVariant(unsigned int index) {
    if (index < entries.size()) {
        for (auto entry = entries.begin(); entry != entries.end(); ++entry, --index) {
            if (index == 0) {
                Clear(*entry);
                entries.erase(entry);
                return true;
            }
        }
    }
    return false;
}

// Linux Civ6 VA 0x3963ee0
void TypedVariantVector::Copy(const TypedVariantVector& source) {
    Clear();
    for (auto entry = source.entries.begin(); entry != source.entries.end(); ++entry) {
        TypedVariant& variant = entries.push_back();
        GetManager()->CreateVariant(variant, *entry);
    }
}

// Linux Civ6 VA 0x3963f60
void TypedVariantVector::MoveFrom(TypedVariantVector& source, bool append) {
    if (append) {
        for (auto entry = source.entries.begin(); entry != source.entries.end(); ++entry) {
            entries.push_back() = std::move(*entry);
        }
    } else {
        Clear();
        entries = std::move(source.entries);
    }
}

// Linux Civ6 VA 0x3963fe0
AutoVariableString TypedVariantVector::toString() const {
    AutoVariableString text;
    for (auto entry = entries.begin(); entry != entries.end(); ++entry) {
        if (entry != entries.begin()) text += ", ";
        text << *entry;
    }
    return text;
}

// Linux Civ6 VA 0x39643f0
TypedVariantManager* TypedVariantVector::GetManager() { return static_cast<TypedVariantManager*>(manager); }

// Linux Civ6 VA 0x3964400
const TypedVariantManager* TypedVariantVector::GetManager() const { return static_cast<TypedVariantManager*>(manager); }

} // namespace Data
