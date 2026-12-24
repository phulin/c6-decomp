#include "Data/TypedVariantVectorMap.hpp"

#include "Data/TypedVariant.hpp"
#include "Data/KeyedContainers.inl"
#include "Data/TypedVariantManager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "Data/TypedVariantVector.hpp"
#include "Data/Variant.inl"
#include "Data/VariantContainerTypes.hpp"
#include "Data/VariantModifierType.hpp"
#include "Data/VariantValueType.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Types/ArrayMap.hpp"

#include <cstring>

namespace Platform {
void* memcpy(void* destination, const void* source, std::size_t bytes);
namespace Details {
template<class T> std::size_t impl_strlen(const T* text);
}
} // namespace Platform

// Allocation records name the original source file.
#define DATA_TYPED_VARIANT_VECTOR_MAP_CPP \
    "../../Public/Mac/../../../CivTech/Libs/DataVariant/../../../CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.cpp"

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
        if (entry->m_key == key) break;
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
        if (entry->m_key == key) break;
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
        if (variant->GetType() == VariantValueType::dvt_Bool) {
            changed = variant->operator bool() != value;
            variant->Set(value);
        } else {
            variant->Set(value);
        }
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
    auto entry = FindEntry(key);
    if (entry != entries.end()) {
        variant = &entry->m_kVariant;
        if (variant->GetType() == VariantValueType::dvt_Int32) {
            const int old = variant->operator int();
            variant->Set(value);
            if (old == value) return variant;
        } else {
            variant->Set(value);
        }
    } else {
        variant = &InsertEntry(key, TypedVariant(value))->m_kVariant;
    }
    SignalKeyValueChanged(key, variant);
    return variant;
}

// Linux Civ6 VA 0x3965180
TypedVariant* TypedVariantVectorMap::SetVariant(unsigned int key, unsigned int value) {
    TypedVariant* variant;
    auto entry = FindEntry(key);
    if (entry != entries.end()) {
        variant = &entry->m_kVariant;
        if (variant->GetType() == VariantValueType::dvt_UInt32) {
            const unsigned int old = variant->operator unsigned int();
            variant->Set(value);
            if (old == value) return variant;
        } else {
            variant->Set(value);
        }
    } else {
        variant = &InsertEntry(key, TypedVariant(value))->m_kVariant;
    }
    SignalKeyValueChanged(key, variant);
    return variant;
}

// Linux Civ6 VA 0x3965250
TypedVariant* TypedVariantVectorMap::SetVariant(unsigned int key, long value) {
    TypedVariant* variant;
    auto entry = FindEntry(key);
    if (entry != entries.end()) {
        variant = &entry->m_kVariant;
        if (variant->GetType() == VariantValueType::dvt_Int64) {
            const long old = variant->operator long();
            variant->Set(value);
            if (old == value) return variant;
        } else {
            variant->Set(value);
        }
    } else {
        variant = &InsertEntry(key, TypedVariant(value))->m_kVariant;
    }
    SignalKeyValueChanged(key, variant);
    return variant;
}

// Linux Civ6 VA 0x3965320
TypedVariant* TypedVariantVectorMap::SetVariant(unsigned int key, unsigned long value) {
    TypedVariant* variant;
    auto entry = FindEntry(key);
    if (entry != entries.end()) {
        variant = &entry->m_kVariant;
        if (variant->GetType() == VariantValueType::dvt_UInt64) {
            const unsigned long old = variant->operator unsigned long();
            variant->Set(value);
            if (old == value) return variant;
        } else {
            variant->Set(value);
        }
    } else {
        variant = &InsertEntry(key, TypedVariant(value))->m_kVariant;
    }
    SignalKeyValueChanged(key, variant);
    return variant;
}

// Linux Civ6 VA 0x39653f0
TypedVariant* TypedVariantVectorMap::SetVariant(unsigned int key, float value) {
    TypedVariant* variant;
    auto entry = FindEntry(key);
    if (entry != entries.end()) {
        variant = &entry->m_kVariant;
        if (variant->GetType() == VariantValueType::dvt_Float) {
            const float old = variant->operator float();
            variant->Set(value);
            if (old == value) return variant;
        } else {
            variant->Set(value);
        }
    } else {
        variant = &InsertEntry(key, TypedVariant(value))->m_kVariant;
    }
    SignalKeyValueChanged(key, variant);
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
    SignalKeyValueChanged(key, variant);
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
    SignalKeyValueChanged(key, variant);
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
    SignalKeyValueChanged(key, variant);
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
    SignalKeyValueChanged(key, variant);
    return variant;
}

// Linux Civ6 VA 0x39657a0
TypedVariant* TypedVariantVectorMap::SetVariant(unsigned int key, const bool* values, unsigned int count) {
    return SetVariant(key, VariantValueType::dvt_Bool, values, sizeof(bool), count,
                      static_cast<unsigned int>(Flags::OwnsMemory));
}

// Linux Civ6 VA 0x39657d0
TypedVariant* TypedVariantVectorMap::SetVariant(unsigned int key, const char* values, unsigned int count) {
    return SetVariant(key, VariantValueType::dvt_char8, values, sizeof(char), count,
                      static_cast<unsigned int>(Flags::OwnsMemory));
}

// Linux Civ6 VA 0x3965800
TypedVariant* TypedVariantVectorMap::SetVariant(unsigned int key, const char16_t* values, unsigned int count) {
    return SetVariant(key, VariantValueType::dvt_char16, values, sizeof(char16_t), count,
                      static_cast<unsigned int>(Flags::OwnsMemory));
}

// Linux Civ6 VA 0x3965830
TypedVariant* TypedVariantVectorMap::SetVariant(unsigned int key, const unsigned char* values, unsigned int count) {
    return SetVariant(key, VariantValueType::dvt_char8, values, sizeof(unsigned char), count,
                      static_cast<unsigned int>(Flags::OwnsMemory));
}

// Linux Civ6 VA 0x3965860
TypedVariant* TypedVariantVectorMap::SetVariant(unsigned int key, const int* values, unsigned int count) {
    return SetVariant(key, VariantValueType::dvt_Int32, values, sizeof(int), count,
                      static_cast<unsigned int>(Flags::OwnsMemory));
}

// Linux Civ6 VA 0x3965890
TypedVariant* TypedVariantVectorMap::SetVariant(unsigned int key, const unsigned int* values, unsigned int count) {
    return SetVariant(key, VariantValueType::dvt_UInt32, values, sizeof(unsigned int), count,
                      static_cast<unsigned int>(Flags::OwnsMemory));
}

// Linux Civ6 VA 0x39658c0
TypedVariant* TypedVariantVectorMap::SetVariant(unsigned int key, const long* values, unsigned int count) {
    return SetVariant(key, VariantValueType::dvt_Int64, values, sizeof(long), count,
                      static_cast<unsigned int>(Flags::OwnsMemory));
}

// Linux Civ6 VA 0x39658f0
TypedVariant* TypedVariantVectorMap::SetVariant(unsigned int key, const unsigned long* values, unsigned int count) {
    return SetVariant(key, VariantValueType::dvt_UInt64, values, sizeof(unsigned long), count,
                      static_cast<unsigned int>(Flags::OwnsMemory));
}

// Linux Civ6 VA 0x3965920
TypedVariant* TypedVariantVectorMap::SetVariant(unsigned int key, const float* values, unsigned int count) {
    return SetVariant(key, VariantValueType::dvt_Float, values, sizeof(float), count,
                      static_cast<unsigned int>(Flags::OwnsMemory));
}

// Linux Civ6 VA 0x3965950
TypedVariant* TypedVariantVectorMap::SetVariant(unsigned int key, const char* value) {
    if (value && *value) {
        const unsigned int length = Length(value);
        return SetVariant(key, VariantValueType::dvt_char8, value, sizeof(char), length + 1,
                          static_cast<unsigned int>(Flags::OwnsMemory));
    }
    return SetVariant(key, VariantValueType::dvt_char8, nullptr, sizeof(char), 0,
                      static_cast<unsigned int>(Flags::OwnsMemory));
}

// Linux Civ6 VA 0x39659e0
TypedVariant* TypedVariantVectorMap::SetVariant(unsigned int key, const char16_t* value) {
    if (value && *value) {
        const unsigned int length = Length(value);
        return SetVariant(key, VariantValueType::dvt_char16, value, sizeof(char16_t), length + 1,
                          static_cast<unsigned int>(Flags::OwnsMemory));
    }
    return SetVariant(key, VariantValueType::dvt_char16, nullptr, sizeof(char16_t), 0,
                      static_cast<unsigned int>(Flags::OwnsMemory));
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
    SignalKeyValueChanged(key, variant);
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
    SignalKeyValueChanged(key, variant);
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
    SignalKeyValueChanged(key, variant);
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
