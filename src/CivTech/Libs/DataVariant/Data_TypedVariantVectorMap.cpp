#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantContainerTypes.hpp"

namespace Data {

VariantContainerTypes TypedVariantVectorMap::GetType() const {
    return VariantContainerTypes::TYPED_VARIANT_VECTOR_MAP;
}

template TypedVariant* TypedVariantVectorMap::SetVariant(
    unsigned, const GameCore::PlotCoord&, VariantValueType, unsigned);

} // namespace Data

#include <utility>

namespace Data {

// Linux Civ6 VA 0x3964a00
KeyedTypedVariant::KeyedTypedVariant() : m_key(0) {}

// Linux Civ6 VA 0x3964a10
KeyedTypedVariant::KeyedTypedVariant(const KeyedTypedVariant& source)
    : m_key(source.m_key), m_kVariant(source.m_kVariant) {}

// Linux Civ6 VA 0x3964a90
KeyedTypedVariant::KeyedTypedVariant(VariantKey key, const TypedVariant& value) : m_key(key), m_kVariant(value) {}

// Linux Civ6 VA 0x3964ac0
KeyedTypedVariant& KeyedTypedVariant::operator=(const KeyedTypedVariant& source) {
    m_key = source.m_key;
    m_kVariant = source.m_kVariant;
    return *this;
}

} // namespace Data

// XP2 compares float values without a separate unordered branch.
#pragma float_control(precise, off, push)

#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantVector.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantModifierType.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValueType.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Types/Types_ArrayMap.h"

#include <cstring>

namespace Platform {
void* memcpy(void* destination, const void* source, std::size_t bytes);
namespace Details {
template<class T> std::size_t impl_strlen(const T* text);
}
} // namespace Platform

// Allocation records name the original source file.
#define DATA_TYPED_VARIANT_VECTOR_MAP_CPP \
    R"(G:\BuildAgent\work\26d31e7d2eca7bbe\CivTech\Libs\DataVariant\Data_TypedVariantVectorMap.cpp)"

namespace Data {

extern TypedVariantManager ms_DefaultTypedManager;

namespace {
TypedVariant s_EmptyVariant;

std::size_t Length(const char* text) { return text ? std::strlen(text) : 0; }
std::size_t Length(const char16_t* text) { return text ? Platform::Details::impl_strlen(text) : 0; }
} // namespace

// Linux Civ6 VA 0x3964b20
TypedVariantVectorMap::TypedVariantVectorMap() { SetManager(&ms_DefaultTypedManager); }

// Linux Civ6 VA 0x3964b80
TypedVariantVectorMap::TypedVariantVectorMap(TypedVariantManager* value) { SetManager(value); }

// Linux Civ6 VA 0x3964be0
TypedVariantVectorMap::TypedVariantVectorMap(const TypedVariantVectorMap& source) {
    SetManager(nullptr);
    Copy(source, nullptr, false);
}

// Linux Civ6 VA 0x3964c50
TypedVariantVectorMap::TypedVariantVectorMap(TypedVariantVectorMap&& source) {
    SetManager(nullptr);
    MoveFrom(source, nullptr, false);
}

// Linux Civ6 VA 0x3964cc0 0x3964d10
TypedVariantVectorMap::~TypedVariantVectorMap() { Clear(nullptr); }

// Linux Civ6 VA 0x3964d30
void TypedVariantVectorMap::SetManager(VariantManager* value) {
    for (auto entry = entries.begin(); entry != entries.end(); ++entry) {
        VariantContainer* container = entry->m_kVariant;
        if (container) container->SetManager(value);
    }
    SetManager_Base(value);
}

// Linux Civ6 VA 0x3964da0
const TypedVariant* TypedVariantVectorMap::FindVariant(unsigned int key) const {
    auto entry = FindEntry(key);
    return entry != entries.end() ? &entry->m_kVariant : nullptr;
}

// Linux Civ6 VA 0x3964dd0
const KeyedTypedVariant* TypedVariantVectorMap::FindEntry(unsigned int key) const {
    auto entry = entries.begin();
    for (; entry != entries.end(); ++entry) {
        if (key == entry->m_key) break;
    }
    return entry;
}

// Linux Civ6 VA 0x3964e10
TypedVariant* TypedVariantVectorMap::FindVariant(unsigned int key) {
    auto entry = FindEntry(key);
    return entry != entries.end() ? &entry->m_kVariant : nullptr;
}

// Linux Civ6 VA 0x3964e40
KeyedTypedVariant* TypedVariantVectorMap::FindEntry(unsigned int key) {
    auto entry = entries.begin();
    for (; entry != entries.end(); ++entry) {
        if (key == entry->m_key) break;
    }
    return entry;
}

// Linux Civ6 VA 0x3964e80
const TypedVariant& TypedVariantVectorMap::GetVariant(unsigned int key) const {
    auto entry = FindEntry(key);
    return entry != entries.end() ? entry->m_kVariant : s_EmptyVariant;
}

// Linux Civ6 VA 0x3964ec0
const TypedVariant* TypedVariantVectorMap::GetVariantAtIndex(unsigned int index, unsigned int* key) const {
    if (index < static_cast<unsigned int>(entries.size())) {
        if (key) *key = entries[index].m_key;
        return &entries[index].m_kVariant;
    }
    return &s_EmptyVariant;
}

// Linux Civ6 VA 0x3964f10
TypedVariant* TypedVariantVectorMap::GetVariantAtIndex(unsigned int index, unsigned int* key) {
    if (index < static_cast<unsigned int>(entries.size())) {
        if (key) *key = entries[index].m_key;
        return &entries[index].m_kVariant;
    }
    return &s_EmptyVariant;
}

// Linux Civ6 VA 0x3964f60
TypedVariant* TypedVariantVectorMap::SetVariant(unsigned int key, bool value) {
    TypedVariant* variant;
    bool changed = true;
    auto entry = FindEntry(key);
    if (entry != entries.end()) {
        variant = &entry->m_kVariant;
        changed = variant->GetType() != VariantValueType::dvt_Bool || value != variant->operator bool();
        variant->Set(value);
    } else {
        variant = &InsertEntry(key, TypedVariant(value))->m_kVariant;
    }
    if (changed) SignalKeyValueChanged(key, variant);
    return variant;
}

// Linux Civ6 VA 0x3965040
KeyedTypedVariant* TypedVariantVectorMap::InsertEntry(unsigned int key, TypedVariant&& value) {
    KeyedTypedVariant entry(key);
    entry.m_kVariant = std::move(value);
    entries.push_back(std::move(entry));
    return &entries.back();
}

// Linux Civ6 VA 0x39650b0
TypedVariant* TypedVariantVectorMap::SetVariant(unsigned int key, int value) {
    TypedVariant* variant;
    bool changed = true;
    auto entry = FindEntry(key);
    if (entry != entries.end()) {
        variant = &entry->m_kVariant;
        changed = variant->GetType() != VariantValueType::dvt_Int32 || value != variant->operator int();
        variant->Set(value);
    } else {
        variant = &InsertEntry(key, TypedVariant(value))->m_kVariant;
    }
    if (changed) SignalKeyValueChanged(key, variant);
    return variant;
}

// Linux Civ6 VA 0x3965180
TypedVariant* TypedVariantVectorMap::SetVariant(unsigned int key, unsigned int value) {
    TypedVariant* variant;
    bool changed = true;
    auto entry = FindEntry(key);
    if (entry != entries.end()) {
        variant = &entry->m_kVariant;
        changed = variant->GetType() != VariantValueType::dvt_UInt32 || value != variant->operator unsigned int();
        variant->Set(value);
    } else {
        variant = &InsertEntry(key, TypedVariant(value))->m_kVariant;
    }
    if (changed) SignalKeyValueChanged(key, variant);
    return variant;
}

// Linux Civ6 VA 0x3965250
TypedVariant* TypedVariantVectorMap::SetVariant(unsigned int key, std::int64_t value) {
    TypedVariant* variant;
    bool changed = true;
    auto entry = FindEntry(key);
    if (entry != entries.end()) {
        variant = &entry->m_kVariant;
        changed = variant->GetType() != VariantValueType::dvt_Int64 || value != variant->operator std::int64_t();
        variant->Set(value);
    } else {
        variant = &InsertEntry(key, TypedVariant(value))->m_kVariant;
    }
    if (changed) SignalKeyValueChanged(key, variant);
    return variant;
}

// Linux Civ6 VA 0x3965320
TypedVariant* TypedVariantVectorMap::SetVariant(unsigned int key, std::uint64_t value) {
    TypedVariant* variant;
    bool changed = true;
    auto entry = FindEntry(key);
    if (entry != entries.end()) {
        variant = &entry->m_kVariant;
        changed = variant->GetType() != VariantValueType::dvt_UInt64 || value != variant->operator std::uint64_t();
        variant->Set(value);
    } else {
        variant = &InsertEntry(key, TypedVariant(value))->m_kVariant;
    }
    if (changed) SignalKeyValueChanged(key, variant);
    return variant;
}

// Linux Civ6 VA 0x39653f0
TypedVariant* TypedVariantVectorMap::SetVariant(unsigned int key, float value) {
    TypedVariant* variant;
    bool changed = true;
    auto entry = FindEntry(key);
    if (entry != entries.end()) {
        variant = &entry->m_kVariant;
        changed = variant->GetType() != VariantValueType::dvt_Float || value != variant->operator float();
        variant->Set(value);
    } else {
        variant = &InsertEntry(key, TypedVariant(value))->m_kVariant;
    }
    if (changed) SignalKeyValueChanged(key, variant);
    return variant;
}

// Linux Civ6 VA 0x39654d0
TypedVariant* TypedVariantVectorMap::SetVariant(unsigned int key, TypedVariantVectorMap* value) {
    TypedVariant* variant;
    auto entry = FindEntry(key);
    if (entry != entries.end()) {
        variant = &entry->m_kVariant;
        Clear(*variant);
        variant->Set(value, static_cast<unsigned int>(Flags::OwnsMemory));
    } else {
        TypedVariant source(value, static_cast<unsigned int>(Flags::OwnsMemory));
        variant = &InsertEntry(key, std::move(source))->m_kVariant;
    }
    if (variant) SignalKeyValueChanged(key, variant);
    return variant;
}

// Linux Civ6 VA 0x3965580
void TypedVariantVectorMap::Clear(TypedVariant& variant) { variant.DestroySelf(manager); }

// Linux Civ6 VA 0x3965590
TypedVariant* TypedVariantVectorMap::SetVariant(unsigned int key, TypedVariantMap* value) {
    TypedVariant* variant;
    auto entry = FindEntry(key);
    if (entry != entries.end()) {
        variant = &entry->m_kVariant;
        Clear(*variant);
        variant->Set(value, static_cast<unsigned int>(Flags::OwnsMemory));
    } else {
        TypedVariant source(value, static_cast<unsigned int>(Flags::OwnsMemory));
        variant = &InsertEntry(key, std::move(source))->m_kVariant;
    }
    if (variant) SignalKeyValueChanged(key, variant);
    return variant;
}

// Linux Civ6 VA 0x3965640
TypedVariant* TypedVariantVectorMap::SetVariant(unsigned int key, VariantMap* value) {
    TypedVariant* variant;
    auto entry = FindEntry(key);
    if (entry != entries.end()) {
        variant = &entry->m_kVariant;
        Clear(*variant);
        variant->Set(value, static_cast<unsigned int>(Flags::OwnsMemory));
    } else {
        TypedVariant source(value, static_cast<unsigned int>(Flags::OwnsMemory));
        variant = &InsertEntry(key, std::move(source))->m_kVariant;
    }
    if (variant) SignalKeyValueChanged(key, variant);
    return variant;
}

// Linux Civ6 VA 0x39656f0
TypedVariant* TypedVariantVectorMap::SetVariant(unsigned int key, TypedVariantVector* value) {
    TypedVariant* variant;
    auto entry = FindEntry(key);
    if (entry != entries.end()) {
        variant = &entry->m_kVariant;
        Clear(*variant);
        variant->Set(value, static_cast<unsigned int>(Flags::OwnsMemory));
    } else {
        TypedVariant source(value, static_cast<unsigned int>(Flags::OwnsMemory));
        variant = &InsertEntry(key, std::move(source))->m_kVariant;
    }
    if (variant) SignalKeyValueChanged(key, variant);
    return variant;
}

// Linux Civ6 VA 0x3965a70
TypedVariant* TypedVariantVectorMap::SetVariant(unsigned int key, VariantValueType type, const void* data,
                                                unsigned int size, unsigned int count, unsigned int flags) {
    TypedVariant* variant;
    auto entry = FindEntry(key);
    if (entry != entries.end()) {
        variant = &entry->m_kVariant;
        if (!(flags & static_cast<unsigned int>(Flags::OwnsMemory))) {
            GetManager()->FreeArrayBuffer(&variant->m_value);
            GetManager()->CreateVariant(*variant, type, data, size, count, flags);
        } else {
            const unsigned int bytes = count * size;
            variant->SetType(type);
            if (bytes) {
                if (variant->GetValue().HasFlag(Flags::OwnsMemory) && variant->GetValue().m_pBuffer) {
                    if (variant->GetElementSize() * variant->GetElementCount() < bytes) {
                        if (!manager->ResizeArrayBuffer(size, count, &variant->m_value)
                            && !manager->CreateArrayBuffer(size, count, &variant->m_value)) return nullptr;
                    }
                } else if (!manager->CreateArrayBuffer(size, count, &variant->m_value)) {
                    return nullptr;
                }
                if (data) Platform::memcpy(variant->m_value.m_pBuffer, data, bytes);
            } else {
                manager->FreeArrayBuffer(&variant->m_value);
                variant->m_value.Set(0, 0, nullptr, 0);
            }
        }
    } else {
        TypedVariant source;
        GetManager()->CreateVariant(source, type, data, size, count, flags);
        variant = &InsertEntry(key, std::move(source))->m_kVariant;
    }
    if (variant) SignalKeyValueChanged(key, variant);
    return variant;
}

// Linux Civ6 VA 0x3965ca0
TypedVariant* TypedVariantVectorMap::SetVariant(unsigned int key, const TypedVariant& value) {
    TypedVariant* variant;
    auto entry = FindEntry(key);
    if (entry != entries.end()) {
        TypedVariant source;
        source.Copy(value, GetManager());
        variant = &entry->m_kVariant;
        // Civ6 copies here, where the tree map clears the old value and moves.
        *variant = source;
    } else {
        TypedVariant source;
        source.Copy(value, GetManager());
        variant = &InsertEntry(key, std::move(source))->m_kVariant;
    }
    if (variant) SignalKeyValueChanged(key, variant);
    return variant;
}

// Linux Civ6 VA 0x3965d70
TypedVariant* TypedVariantVectorMap::SetVariant(unsigned int key, TypedVariant&& value) {
    TypedVariant* variant;
    auto entry = FindEntry(key);
    if (entry != entries.end()) {
        variant = &entry->m_kVariant;
        variant->DestroySelf(GetManager());
        *variant = std::move(value);
    } else {
        TypedVariant source;
        source = std::move(value);
        variant = &InsertEntry(key, std::move(source))->m_kVariant;
    }
    if (variant) SignalKeyValueChanged(key, variant);
    return variant;
}

// Linux Civ6 VA 0x3965e30
TypedVariant* TypedVariantVectorMap::Copy(unsigned int key, const TypedVariant* source) {
    if (source) return SetVariant(key, *source);
    RemoveVariant(key);
    return nullptr;
}

// Linux Civ6 VA 0x3965e50
TypedVariant* TypedVariantVectorMap::MoveFrom(unsigned int key, TypedVariant* source) {
    if (source) return SetVariant(key, std::move(*source));
    RemoveVariant(key);
    return nullptr;
}

// Linux Civ6 VA 0x3965e70
bool TypedVariantVectorMap::RemoveVariant(unsigned int key) {
    auto entry = FindEntry(key);
    if (entry != entries.end()) {
        Clear(entry->m_kVariant);
        entries.erase(entry);
        SignalKeyValueChanged(key, static_cast<const TypedVariant*>(nullptr));
        return true;
    }
    return false;
}

// Linux Civ6 VA 0x3965ed0
TypedVariant* TypedVariantVectorMap::CreateVariantType(unsigned int key, VariantValueType type) {
    TypedVariant* variant = FindVariant(key);
    if (!variant) {
        TypedVariant source(false);
        variant = &InsertEntry(key, std::move(source))->m_kVariant;
        variant->SetType(type);
        switch (type) {
        case VariantValueType::dvt_TypedVariantVectorMap: GetManager()->CreateVariantVectorMap(*variant); break;
        case VariantValueType::dvt_TypedVariantMap: GetManager()->CreateVariantMap(*variant); break;
        case VariantValueType::dvt_TypedVariantVector: GetManager()->CreateVariantVector(*variant); break;
        default: break;
        }
    }
    return variant;
}

// Linux Civ6 VA 0x3965fa0
TypedVariant* TypedVariantVectorMap::CreateVariant(unsigned int key, VariantValueType type,
                                                   VariantModifierType modifiers) {
    TypedVariant* found = FindVariant(key);
    if (!found) {
        TypedVariant source(false);
        TypedVariant* variant = &InsertEntry(key, std::move(source))->m_kVariant;
        variant->SetType(type);
        if (modifiers == static_cast<VariantModifierType>(1)) {
            variant->m_type.m_modifiers = static_cast<VariantModifierType>(1);
        }
    }
    // Civ6 returns null for the entry that it has just created.
    return found;
}

// Linux Civ6 VA 0x3966030
TypedVariant* TypedVariantVectorMap::CreateRegisteredVariant(unsigned int key) {
    if (manager) {
        const VariantType* type = nullptr;
        if (manager->FindKey(key, &type, nullptr) && type) {
            return CreateVariant(key, type->GetType(), type->GetModifiers());
        }
    }
    return nullptr;
}

// Linux Civ6 VA 0x3966250
void TypedVariantVectorMap::Clear(const KeyFilter* filter) {
    for (auto entry = entries.begin(); entry != entries.end();) {
        if (!filter || filter->find(entry->m_key) != filter->end()) {
            Clear(entry->m_kVariant);
            entry = entries.erase(entry);
        } else {
            ++entry;
        }
    }
}

// Linux Civ6 VA 0x39662d0
void TypedVariantVectorMap::Copy(const TypedVariantVectorMap& source, const KeyFilter* filter, bool merge) {
    if (!merge) Clear(filter);
    for (auto entry = source.entries.begin(); entry != source.entries.end(); ++entry) {
        if (filter && filter->find(entry->m_key) == filter->end()) continue;
        const TypedVariant& value = entry->m_kVariant;
        if (value.m_value.HasFlag(Flags::IsChildTypedVariantMap) || value.m_value.HasFlag(Flags::IsChildTypedVariantVector)
            || value.m_value.HasFlag(Flags::IsChildTypedVariantVectorMap)) {
            TypedVariant copy;
            GetManager()->CreateVariant(copy, value);
            InsertEntry(entry->m_key, std::move(copy));
        } else {
            TypedVariant copy;
            copy.SetType(value.GetType());
            if (value.IsArray()) {
                const unsigned int bytes = value.GetElementSize() * value.GetElementCount();
                if (bytes == 0) {
                    copy.m_value.Set(value.GetElementSize(), 0, nullptr, 0);
                } else if (manager) {
                    manager->CreateArrayBuffer(value.GetElementSize(), value.GetElementCount(), &copy.m_value);
                } else {
                    void* buffer = Platform::Malloc(bytes, DATA_TYPED_VARIANT_VECTOR_MAP_CPP, 858, 1, 0);
                    if (buffer) {
                        copy.m_value.Set(value.GetElementSize(), value.GetElementCount(), buffer,
                                         static_cast<unsigned int>(Flags::OwnsMemory));
                    }
                }
                if (copy.m_value.m_pBuffer) std::memcpy(copy.m_value.m_pBuffer, value.m_value.m_pBuffer, bytes);
                InsertEntry(entry->m_key, std::move(copy));
            } else {
                copy.m_value.m_ilValue = value.m_value.m_ilValue;
                InsertEntry(entry->m_key, std::move(copy));
            }
        }
    }
    manager = source.manager;
}

// Linux Civ6 VA 0x3966570
void TypedVariantVectorMap::Copy(const TypedVariantMap& source, const KeyFilter* filter, bool merge) {
    if (!merge) Clear(filter);
    for (auto entry = source.GetMap().begin(); entry != source.GetMap().end(); ++entry) {
        if (filter && filter->find((*entry).first) == filter->end()) continue;
        const TypedVariant& value = (*entry).second;
        if (value.m_value.HasFlag(Flags::IsChildTypedVariantMap) || value.m_value.HasFlag(Flags::IsChildTypedVariantVector)
            || value.m_value.HasFlag(Flags::IsChildTypedVariantVectorMap)) {
            TypedVariant copy;
            GetManager()->CreateVariant(copy, value);
            InsertEntry((*entry).first, std::move(copy));
        } else {
            TypedVariant copy;
            copy.SetType(value.GetType());
            if (value.IsArray()) {
                const unsigned int bytes = value.GetElementSize() * value.GetElementCount();
                if (bytes == 0) {
                    copy.m_value.Set(value.GetElementSize(), 0, nullptr, 0);
                } else if (manager) {
                    manager->CreateArrayBuffer(value.GetElementSize(), value.GetElementCount(), &copy.m_value);
                } else {
                    void* buffer = Platform::Malloc(bytes, DATA_TYPED_VARIANT_VECTOR_MAP_CPP, 932, 1, 0);
                    if (buffer) {
                        copy.m_value.Set(value.GetElementSize(), value.GetElementCount(), buffer,
                                         static_cast<unsigned int>(Flags::OwnsMemory));
                    }
                }
                if (copy.m_value.m_pBuffer) std::memcpy(copy.m_value.m_pBuffer, value.m_value.m_pBuffer, bytes);
                InsertEntry((*entry).first, std::move(copy));
            } else {
                copy.m_value.m_ilValue = value.m_value.m_ilValue;
                InsertEntry((*entry).first, std::move(copy));
            }
        }
    }
}

// Linux Civ6 VA 0x3966870
void TypedVariantVectorMap::Copy(const TypedVariantKeyedContainer& source, const KeyFilter* filter, bool merge) {
    if (source.GetType() == VariantContainerTypes::TYPED_VARIANT_MAP) {
        Copy(static_cast<const TypedVariantMap&>(source), filter, merge);
    } else if (source.GetType() == VariantContainerTypes::TYPED_VARIANT_VECTOR_MAP) {
        Copy(static_cast<const TypedVariantVectorMap&>(source), filter, merge);
    }
}

// Linux Civ6 VA 0x39668e0
void TypedVariantVectorMap::MoveFrom(TypedVariantVectorMap& source, KeyFilter* filter, bool merge) {
    if (!merge) Clear(filter);
    for (auto entry = source.entries.begin(); entry != source.entries.end(); ++entry) {
        if (filter && filter->find(entry->m_key) == filter->end()) continue;
        TypedVariant value;
        value = std::move(entry->m_kVariant);
        InsertEntry(entry->m_key, std::move(value));
    }
    manager = source.manager;
}

// Linux Civ6 VA 0x39669c0
void TypedVariantVectorMap::MoveFrom(TypedVariantMap& source, KeyFilter* filter, bool merge) {
    if (!merge) Clear(filter);
    for (auto entry = source.EditMap().begin(); entry != source.EditMap().end(); ++entry) {
        if (filter && filter->find((*entry).first) == filter->end()) continue;
        *entry;
        TypedVariant value;
        value = std::move((*entry).second);
        InsertEntry((*entry).first, std::move(value));
    }
    manager = source.GetManager();
}

// Linux Civ6 VA 0x3966b10
void TypedVariantVectorMap::MoveFrom(TypedVariantKeyedContainer& source, KeyFilter* filter, bool merge) {
    if (source.GetType() == VariantContainerTypes::TYPED_VARIANT_MAP) {
        MoveFrom(static_cast<TypedVariantMap&>(source), filter, merge);
    } else if (source.GetType() == VariantContainerTypes::TYPED_VARIANT_VECTOR_MAP) {
        MoveFrom(static_cast<TypedVariantVectorMap&>(source), filter, merge);
    }
}

// Linux Civ6 VA 0x3966b80
bool TypedVariantVectorMap::Validate() const {
    for (auto entry = entries.begin(); entry != entries.end(); ++entry) {
        const TypedVariant& value = entry->m_kVariant;
        if (value.IsArray()) {
            value.GetElementSize();
            value.GetElementCount();
            value.GetAs<void*>();
        } else if (value.GetType() == VariantValueType::dvt_TypedVariantVectorMap) {
            const TypedVariantVectorMap* map = value;
            if (map) map->Validate();
        } else {
            value.GetElementSize();
        }
    }
    return true;
}

// Linux Civ6 VA 0x3966c30
void TypedVariantVectorMap::Serialize(Serialization::OStream& stream, VariantSerializationOptions options) const {
    SerializeHeader(stream, options);
    for (auto entry = entries.begin(); entry != entries.end(); ++entry) {
        SerializeMember(stream, entry->m_key, entry->m_kVariant, options);
    }
}

// Linux Civ6 VA 0x3966cb0
Serialization::OStream& operator<<(Serialization::OStream& stream, const TypedVariantVectorMap& value) {
    value.Serialize(stream, VariantSerializationOptions::NoOptions);
    return stream;
}

// Linux Civ6 VA 0x3966cd0
Serialization::IStream& operator>>(Serialization::IStream& stream, TypedVariantVectorMap& value) {
    value.Unserialize(stream, nullptr);
    return stream;
}

} // namespace Data

#pragma float_control(pop)

#include "CivTech/Libs/Platform/Common/Platform_String.h"

namespace Data {

#define C6_VARIANT_ARRAY(T, tag) \
    TypedVariant* TypedVariantVectorMap::SetVariant(unsigned key, const T* data, unsigned count) { \
        return SetVariant(key, VariantValueType::tag, data, sizeof(T), count, 0x01000000); \
    }

C6_VARIANT_ARRAY(bool, dvt_Bool)
C6_VARIANT_ARRAY(int, dvt_Int32)
C6_VARIANT_ARRAY(unsigned, dvt_UInt32)
C6_VARIANT_ARRAY(std::int64_t, dvt_Int64)
C6_VARIANT_ARRAY(std::uint64_t, dvt_UInt64)
C6_VARIANT_ARRAY(float, dvt_Float)
C6_VARIANT_ARRAY(char, dvt_char8)
C6_VARIANT_ARRAY(unsigned char, dvt_char8)
C6_VARIANT_ARRAY(char16_t, dvt_char16)
#undef C6_VARIANT_ARRAY

TypedVariant* TypedVariantVectorMap::SetVariant(unsigned key, const char* text) {
    if (text && *text)
        return SetVariant(key, VariantValueType::dvt_char8, text, 1,
                          static_cast<unsigned>(Platform::strlen(text)) + 1, 0x01000000);
    return SetVariant(key, VariantValueType::dvt_char8, nullptr, 1, 0, 0x01000000);
}

TypedVariant* TypedVariantVectorMap::SetVariant(unsigned key, const char16_t* text) {
    if (text && *text)
        return SetVariant(key, VariantValueType::dvt_char16, text, 2,
                          static_cast<unsigned>(Platform::strlen(text)) + 1, 0x01000000);
    return SetVariant(key, VariantValueType::dvt_char16, nullptr, 2, 0, 0x01000000);
}

} // namespace Data
