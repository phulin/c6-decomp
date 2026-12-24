#include "Data/TypedVariantMap.hpp"

#include "Data/TypedVariant.hpp"
#include "Data/KeyedContainers.inl"
#include "Data/TypedVariantManager.hpp"
#include "Data/TypedVariantVector.hpp"
#include "Data/TypedVariantVectorMap.hpp"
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
#define DATA_TYPED_VARIANT_MAP_CPP \
    "../../Public/Mac/../../../CivTech/Libs/DataVariant/../../../CivTech/Libs/DataVariant/Data_TypedVariantMap.cpp"

// Civ6's EASTL has no forwarding pair constructors or map insertion. Constant
// operands select the copying overloads in ours.
#define CONST_ENTRY(key, value) \
    static_cast<const Entry&>(Entry(static_cast<const unsigned int&>(key), static_cast<const TypedVariant&>(value)))

namespace Data {

extern TypedVariantManager ms_DefaultTypedManager;

namespace {
using Entry = eastl::pair<const unsigned int, TypedVariant>;

TypedVariant s_EmptyVariant;

std::size_t Length(const char* text) { return text ? std::strlen(text) : 0; }
std::size_t Length(const char16_t* text) { return text ? Platform::Details::impl_strlen(text) : 0; }
} // namespace

// Linux Civ6 VA 0x395f070
TypedVariantMap::TypedVariantMap() { SetManager(&ms_DefaultTypedManager); }

// Linux Civ6 VA 0x395f0f0
TypedVariantMap::TypedVariantMap(TypedVariantManager* value) { SetManager(value); }

// Linux Civ6 VA 0x395f170
TypedVariantMap::TypedVariantMap(const TypedVariantMap& source) {
    SetManager(nullptr);
    Copy(source, nullptr, false);
}

// Linux Civ6 VA 0x395f200
TypedVariantMap::TypedVariantMap(TypedVariantMap&& source) {
    SetManager(nullptr);
    MoveFrom(source, nullptr, false);
}

// Linux Civ6 VA 0x395f290 0x395f2e0
TypedVariantMap::~TypedVariantMap() { Clear(nullptr); }

// Linux Civ6 VA 0x395f300
void TypedVariantMap::SetManager(VariantManager* value) {
    for (auto entry = variants.begin(); entry != variants.end(); ++entry) {
        VariantContainer* container = (*entry).second;
        if (container) container->SetManager(value);
    }
    SetManager_Base(value);
}

// Linux Civ6 VA 0x395f3b0
const TypedVariant* TypedVariantMap::FindVariant(unsigned int key) const {
    auto entry = variants.find(key);
    if (entry != variants.end()) return &(*entry).second;
    return nullptr;
}

// Linux Civ6 VA 0x395f410
TypedVariant* TypedVariantMap::FindVariant(unsigned int key) {
    auto entry = variants.find(key);
    if (entry != variants.end()) return &(*entry).second;
    return nullptr;
}

// Linux Civ6 VA 0x395f480
const TypedVariant& TypedVariantMap::GetVariant(unsigned int key) const {
    auto entry = variants.find(key);
    if (entry != variants.end()) return (*entry).second;
    return s_EmptyVariant;
}

// Linux Civ6 VA 0x395f4e0
const TypedVariant* TypedVariantMap::GetVariantAtIndex(unsigned int index, unsigned int* key) const {
    if (index < variants.size()) {
        for (auto entry = variants.begin(); entry != variants.end(); ++entry, --index) {
            if (index == 0) {
                if (key) *key = (*entry).first;
                return &(*entry).second;
            }
        }
    }
    return &s_EmptyVariant;
}

// Linux Civ6 VA 0x395f5c0
TypedVariant* TypedVariantMap::GetVariantAtIndex(unsigned int index, unsigned int* key) {
    if (index < variants.size()) {
        for (auto entry = variants.begin(); entry != variants.end(); ++entry, --index) {
            if (index == 0) {
                if (key) *key = (*entry).first;
                return &(*entry).second;
            }
        }
    }
    return &s_EmptyVariant;
}

// Linux Civ6 VA 0x395f690
TypedVariant* TypedVariantMap::SetVariant(unsigned int key, bool value) {
    TypedVariant* variant;
    bool changed = true;
    auto entry = variants.find(key);
    if (entry != variants.end()) {
        variant = &(*entry).second;
        if (variant->GetType() == VariantValueType::dvt_Bool) {
            changed = variant->operator bool() != value;
            variant->Set(value);
        } else {
            variant->Set(value);
        }
    } else {
        auto added = variants.insert(CONST_ENTRY(key, TypedVariant(value)));
        variant = &(*added.first).second;
    }
    if (changed) SignalKeyValueChanged(key, variant);
    return variant;
}

// Linux Civ6 VA 0x395f7d0
TypedVariant* TypedVariantMap::SetVariant(unsigned int key, int value) {
    TypedVariant* variant;
    auto entry = variants.find(key);
    if (entry != variants.end()) {
        variant = &(*entry).second;
        if (variant->GetType() == VariantValueType::dvt_Int32) {
            const int old = variant->operator int();
            variant->Set(value);
            if (old == value) return variant;
        } else {
            variant->Set(value);
        }
    } else {
        auto added = variants.insert(CONST_ENTRY(key, TypedVariant(value)));
        variant = &(*added.first).second;
    }
    SignalKeyValueChanged(key, variant);
    return variant;
}

// Linux Civ6 VA 0x395f910
TypedVariant* TypedVariantMap::SetVariant(unsigned int key, unsigned int value) {
    TypedVariant* variant;
    auto entry = variants.find(key);
    if (entry != variants.end()) {
        variant = &(*entry).second;
        if (variant->GetType() == VariantValueType::dvt_UInt32) {
            const unsigned int old = variant->operator unsigned int();
            variant->Set(value);
            if (old == value) return variant;
        } else {
            variant->Set(value);
        }
    } else {
        auto added = variants.insert(CONST_ENTRY(key, TypedVariant(value)));
        variant = &(*added.first).second;
    }
    SignalKeyValueChanged(key, variant);
    return variant;
}

// Linux Civ6 VA 0x395fa50
TypedVariant* TypedVariantMap::SetVariant(unsigned int key, long value) {
    TypedVariant* variant;
    auto entry = variants.find(key);
    if (entry != variants.end()) {
        variant = &(*entry).second;
        if (variant->GetType() == VariantValueType::dvt_Int64) {
            const long old = variant->operator long();
            variant->Set(value);
            if (old == value) return variant;
        } else {
            variant->Set(value);
        }
    } else {
        auto added = variants.insert(CONST_ENTRY(key, TypedVariant(value)));
        variant = &(*added.first).second;
    }
    SignalKeyValueChanged(key, variant);
    return variant;
}

// Linux Civ6 VA 0x395fb90
TypedVariant* TypedVariantMap::SetVariant(unsigned int key, unsigned long value) {
    auto entry = variants.find(key);
    if (entry != variants.end()) {
        TypedVariant& variant = (*entry).second;
        // Civ6 tests for a boolean, sets the value twice and signals nothing.
        if (variant.GetType() == VariantValueType::dvt_Bool) variant.operator unsigned long();
        variant.Set(value);
        (*entry).second.Set(value);
        return &(*entry).second;
    }
    auto added = variants.insert(CONST_ENTRY(key, TypedVariant(value)));
    return &(*added.first).second;
}

// Linux Civ6 VA 0x395fcc0
TypedVariant* TypedVariantMap::SetVariant(unsigned int key, float value) {
    TypedVariant* variant;
    auto entry = variants.find(key);
    if (entry != variants.end()) {
        variant = &(*entry).second;
        if (variant->GetType() == VariantValueType::dvt_Float) {
            const float old = variant->operator float();
            variant->Set(value);
            if (old == value) return variant;
        } else {
            variant->Set(value);
        }
    } else {
        auto added = variants.insert(CONST_ENTRY(key, TypedVariant(value)));
        variant = &(*added.first).second;
    }
    SignalKeyValueChanged(key, variant);
    return variant;
}

// Linux Civ6 VA 0x395fe10
TypedVariant* TypedVariantMap::SetVariant(unsigned int key, TypedVariantMap* value) {
    TypedVariant* variant;
    auto entry = variants.find(key);
    if (entry != variants.end()) {
        Clear((*entry).second);
        (*entry).second.Set(value, static_cast<unsigned int>(Flags::OwnsMemory));
        variant = &(*entry).second;
    } else {
        TypedVariant source(value, static_cast<unsigned int>(Flags::OwnsMemory));
        auto added = variants.insert(CONST_ENTRY(key, TypedVariant()));
        variant = &(*added.first).second;
        *variant = std::move(source);
    }
    SignalKeyValueChanged(key, variant);
    return variant;
}

// Linux Civ6 VA 0x395ff90
TypedVariant* TypedVariantMap::SetVariant(unsigned int key, TypedVariantVectorMap* value) {
    TypedVariant* variant;
    auto entry = variants.find(key);
    if (entry != variants.end()) {
        Clear((*entry).second);
        (*entry).second.Set(value, static_cast<unsigned int>(Flags::OwnsMemory));
        variant = &(*entry).second;
    } else {
        TypedVariant source(value, static_cast<unsigned int>(Flags::OwnsMemory));
        auto added = variants.insert(CONST_ENTRY(key, TypedVariant()));
        variant = &(*added.first).second;
        *variant = std::move(source);
    }
    SignalKeyValueChanged(key, variant);
    return variant;
}

// Linux Civ6 VA 0x3960100
TypedVariant* TypedVariantMap::SetVariant(unsigned int key, VariantMap* value) {
    TypedVariant* variant;
    auto entry = variants.find(key);
    if (entry != variants.end()) {
        Clear((*entry).second);
        (*entry).second.Set(value, static_cast<unsigned int>(Flags::OwnsMemory));
        variant = &(*entry).second;
    } else {
        TypedVariant source(value, static_cast<unsigned int>(Flags::OwnsMemory));
        auto added = variants.insert(CONST_ENTRY(key, TypedVariant()));
        variant = &(*added.first).second;
        *variant = std::move(source);
    }
    SignalKeyValueChanged(key, variant);
    return variant;
}

// Linux Civ6 VA 0x3960270
TypedVariant* TypedVariantMap::SetVariant(unsigned int key, TypedVariantVector* value) {
    TypedVariant* variant;
    auto entry = variants.find(key);
    if (entry != variants.end()) {
        Clear((*entry).second);
        (*entry).second.Set(value, static_cast<unsigned int>(Flags::OwnsMemory));
        variant = &(*entry).second;
    } else {
        TypedVariant source(value, static_cast<unsigned int>(Flags::OwnsMemory));
        auto added = variants.insert(CONST_ENTRY(key, TypedVariant()));
        variant = &(*added.first).second;
        *variant = std::move(source);
    }
    SignalKeyValueChanged(key, variant);
    return variant;
}

// Linux Civ6 VA 0x395ff80
void TypedVariantMap::Clear(TypedVariant& variant) { variant.DestroySelf(manager); }

// Linux Civ6 VA 0x39603e0
TypedVariant* TypedVariantMap::SetVariant(unsigned int key, const bool* values, unsigned int count) {
    return SetVariant(key, VariantValueType::dvt_Bool, values, sizeof(bool), count,
                      static_cast<unsigned int>(Flags::OwnsMemory));
}

// Linux Civ6 VA 0x3960410
TypedVariant* TypedVariantMap::SetVariant(unsigned int key, const char* values, unsigned int count) {
    return SetVariant(key, VariantValueType::dvt_char8, values, sizeof(char), count,
                      static_cast<unsigned int>(Flags::OwnsMemory));
}

// Linux Civ6 VA 0x3960440
TypedVariant* TypedVariantMap::SetVariant(unsigned int key, const char16_t* values, unsigned int count) {
    return SetVariant(key, VariantValueType::dvt_char16, values, sizeof(char16_t), count,
                      static_cast<unsigned int>(Flags::OwnsMemory));
}

// Linux Civ6 VA 0x3960470
TypedVariant* TypedVariantMap::SetVariant(unsigned int key, const unsigned char* values, unsigned int count) {
    return SetVariant(key, VariantValueType::dvt_char8, values, sizeof(unsigned char), count,
                      static_cast<unsigned int>(Flags::OwnsMemory));
}

// Linux Civ6 VA 0x39604a0
TypedVariant* TypedVariantMap::SetVariant(unsigned int key, const int* values, unsigned int count) {
    return SetVariant(key, VariantValueType::dvt_Int32, values, sizeof(int), count,
                      static_cast<unsigned int>(Flags::OwnsMemory));
}

// Linux Civ6 VA 0x39604d0
TypedVariant* TypedVariantMap::SetVariant(unsigned int key, const unsigned int* values, unsigned int count) {
    return SetVariant(key, VariantValueType::dvt_UInt32, values, sizeof(unsigned int), count,
                      static_cast<unsigned int>(Flags::OwnsMemory));
}

// Linux Civ6 VA 0x3960500
TypedVariant* TypedVariantMap::SetVariant(unsigned int key, const long* values, unsigned int count) {
    return SetVariant(key, VariantValueType::dvt_Int64, values, sizeof(long), count,
                      static_cast<unsigned int>(Flags::OwnsMemory));
}

// Linux Civ6 VA 0x3960530
TypedVariant* TypedVariantMap::SetVariant(unsigned int key, const unsigned long* values, unsigned int count) {
    return SetVariant(key, VariantValueType::dvt_UInt64, values, sizeof(unsigned long), count,
                      static_cast<unsigned int>(Flags::OwnsMemory));
}

// Linux Civ6 VA 0x3960560
TypedVariant* TypedVariantMap::SetVariant(unsigned int key, const float* values, unsigned int count) {
    return SetVariant(key, VariantValueType::dvt_Float, values, sizeof(float), count,
                      static_cast<unsigned int>(Flags::OwnsMemory));
}

// Linux Civ6 VA 0x3960590
TypedVariant* TypedVariantMap::SetVariant(unsigned int key, const char* value) {
    if (value && *value) {
        const unsigned int length = Length(value);
        return SetVariant(key, VariantValueType::dvt_char8, value, sizeof(char), length + 1,
                          static_cast<unsigned int>(Flags::OwnsMemory));
    }
    return SetVariant(key, VariantValueType::dvt_char8, nullptr, sizeof(char), 0,
                      static_cast<unsigned int>(Flags::OwnsMemory));
}

// Linux Civ6 VA 0x3960620
TypedVariant* TypedVariantMap::SetVariant(unsigned int key, const char16_t* value) {
    if (value && *value) {
        const unsigned int length = Length(value);
        return SetVariant(key, VariantValueType::dvt_char16, value, sizeof(char16_t), length + 1,
                          static_cast<unsigned int>(Flags::OwnsMemory));
    }
    return SetVariant(key, VariantValueType::dvt_char16, nullptr, sizeof(char16_t), 0,
                      static_cast<unsigned int>(Flags::OwnsMemory));
}

// Linux Civ6 VA 0x39606b0
TypedVariant* TypedVariantMap::SetVariant(unsigned int key, VariantValueType type, const void* data, unsigned int size,
                                          unsigned int count, unsigned int flags) {
    TypedVariant* variant;
    auto entry = variants.find(key);
    if (entry != variants.end()) {
        TypedVariant& stored = (*entry).second;
        if (!(flags & static_cast<unsigned int>(Flags::OwnsMemory))) {
            GetManager()->FreeArrayBuffer(&stored.m_value);
            GetManager()->CreateVariant(stored, type, data, size, count, flags);
            variant = &(*entry).second;
        } else {
            const unsigned int bytes = count * size;
            stored.SetType(type);
            if (bytes) {
                if (stored.GetValue().HasFlag(Flags::OwnsMemory) && stored.GetValue().m_pBuffer) {
                    if (stored.GetElementSize() * stored.GetElementCount() < bytes) {
                        if (!manager->ResizeArrayBuffer(size, count, &stored.m_value)
                            && !manager->CreateArrayBuffer(size, count, &stored.m_value)) return nullptr;
                    }
                } else if (!manager->CreateArrayBuffer(size, count, &stored.m_value)) {
                    return nullptr;
                }
                if (data) {
                    Platform::memcpy(stored.m_value.m_pBuffer, data, bytes);
                    variant = &(*entry).second;
                } else {
                    variant = &(*entry).second;
                }
            } else {
                manager->FreeArrayBuffer(&stored.m_value);
                stored.m_value.Set(0, 0, nullptr, 0);
                variant = &(*entry).second;
            }
        }
    } else {
        TypedVariant source;
        GetManager()->CreateVariant(source, type, data, size, count, flags);
        auto added = variants.insert(CONST_ENTRY(key, TypedVariant()));
        variant = &(*added.first).second;
        *variant = std::move(source);
    }
    SignalKeyValueChanged(key, variant);
    return variant;
}

// Linux Civ6 VA 0x3960980
TypedVariant* TypedVariantMap::SetVariant(unsigned int key, const TypedVariant& value) {
    TypedVariant* variant;
    auto entry = variants.find(key);
    if (entry != variants.end()) {
        // The source may belong to the value being replaced.
        TypedVariant source;
        source.Copy(value, GetManager());
        Clear((*entry).second);
        (*entry).second = std::move(source);
        variant = &(*entry).second;
    } else {
        TypedVariant source;
        source.Copy(value, GetManager());
        auto added = variants.insert(CONST_ENTRY(key, TypedVariant()));
        variant = &(*added.first).second;
        *variant = std::move(source);
    }
    SignalKeyValueChanged(key, variant);
    return variant;
}

// Linux Civ6 VA 0x3960b40
TypedVariant* TypedVariantMap::SetVariant(unsigned int key, TypedVariant&& value) {
    TypedVariant* variant;
    auto entry = variants.find(key);
    if (entry != variants.end()) {
        Clear((*entry).second);
        (*entry).second = std::move(value);
        variant = &(*entry).second;
    } else {
        auto added = variants.insert(CONST_ENTRY(key, TypedVariant()));
        variant = &(*added.first).second;
        *variant = std::move(value);
    }
    SignalKeyValueChanged(key, variant);
    return variant;
}

// Linux Civ6 VA 0x3960c80
TypedVariant* TypedVariantMap::Copy(unsigned int key, const TypedVariant* source) {
    if (source) return SetVariant(key, *source);
    RemoveVariant(key);
    return nullptr;
}

// Linux Civ6 VA 0x3960ca0
TypedVariant* TypedVariantMap::MoveFrom(unsigned int key, TypedVariant* source) {
    if (source) return SetVariant(key, std::move(*source));
    RemoveVariant(key);
    return nullptr;
}

// Linux Civ6 VA 0x3960cc0
bool TypedVariantMap::RemoveVariant(unsigned int key) {
    auto entry = variants.find(key);
    if (entry != variants.end()) {
        Clear((*entry).second);
        variants.erase(entry);
        SignalKeyValueChanged(key, static_cast<const TypedVariant*>(nullptr));
        return true;
    }
    return false;
}

// Linux Civ6 VA 0x3960d70
TypedVariant* TypedVariantMap::CreateVariantType(unsigned int key, VariantValueType type) {
    TypedVariant* variant = FindVariant(key);
    if (!variant) {
        auto added = variants.insert(CONST_ENTRY(key, TypedVariant()));
        variant = &(*added.first).second;
        variant->SetType(type);
        switch (type) {
        case VariantValueType::dvt_TypedVariantVectorMap: GetManager()->CreateVariantVectorMap(*variant); break;
        case VariantValueType::dvt_TypedVariantVector: GetManager()->CreateVariantVector(*variant); break;
        case VariantValueType::dvt_TypedVariantMap: GetManager()->CreateVariantMap(*variant); break;
        default: break;
        }
    }
    return variant;
}

// Linux Civ6 VA 0x3960e90
TypedVariant* TypedVariantMap::CreateVariant(unsigned int key, VariantValueType type, VariantModifierType modifiers) {
    TypedVariant* variant = FindVariant(key);
    if (!variant) {
        auto added = variants.insert(CONST_ENTRY(key, TypedVariant()));
        variant = &(*added.first).second;
        variant->SetType(type);
        if (modifiers == static_cast<VariantModifierType>(1)) {
            variant->m_type.m_modifiers = static_cast<VariantModifierType>(1);
        }
    }
    return variant;
}

// Linux Civ6 VA 0x3960f60
TypedVariant* TypedVariantMap::CreateRegisteredVariant(unsigned int key) {
    if (manager) {
        const VariantType* type = nullptr;
        if (manager->FindKey(key, &type, nullptr) && type) {
            return CreateVariant(key, type->GetType(), type->GetModifiers());
        }
    }
    return nullptr;
}

// Linux Civ6 VA 0x39611c0
void TypedVariantMap::Clear(const KeyFilter* filter) {
    for (auto entry = variants.begin(); entry != variants.end();) {
        if (!filter || filter->find((*entry).first) != filter->end()) {
            Clear((*entry).second);
            entry = variants.erase(entry);
        } else {
            ++entry;
        }
    }
}

// Linux Civ6 VA 0x39612d0
void TypedVariantMap::Copy(const TypedVariantMap& source, const KeyFilter* filter, bool merge) {
    if (!merge) Clear(filter);
    for (auto entry = source.variants.begin(); entry != source.variants.end(); ++entry) {
        if (filter && filter->find((*entry).first) == filter->end()) continue;
        const TypedVariant& value = (*entry).second;
        if (value.m_value.HasFlag(Flags::IsChildTypedVariantMap) || value.m_value.HasFlag(Flags::IsChildTypedVariantVector)
            || value.m_value.HasFlag(Flags::IsChildTypedVariantVectorMap)) {
            TypedVariant copy;
            source.EditManager()->CreateVariant(copy, value);
            auto added = variants.insert(CONST_ENTRY((*entry).first, TypedVariant(false)));
            (*added.first).second = std::move(copy);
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
                    void* buffer = Platform::Malloc(bytes, DATA_TYPED_VARIANT_MAP_CPP, 885, 1, 0);
                    if (buffer) {
                        copy.m_value.Set(value.GetElementSize(), value.GetElementCount(), buffer,
                                         static_cast<unsigned int>(Flags::OwnsMemory));
                    }
                }
                if (copy.m_value.m_pBuffer) std::memcpy(copy.m_value.m_pBuffer, value.m_value.m_pBuffer, bytes);
                variants[(*entry).first] = std::move(copy);
            } else {
                copy.m_value.m_ilValue = value.m_value.m_ilValue;
                if (value.m_value.HasFlag(Flags::ValueIsLong)) copy.m_value.SetFlags(Flags::ValueIsLong);
                variants[(*entry).first] = std::move(copy);
            }
        }
    }
    SetManager(source.manager);
}

// Linux Civ6 VA 0x39616d0
void TypedVariantMap::Copy(const TypedVariantVectorMap& source, const KeyFilter* filter, bool merge) {
    if (!merge) Clear(filter);
    for (auto entry = source.GetMap().begin(); entry != source.GetMap().end(); ++entry) {
        if (filter && filter->find(entry->m_key) == filter->end()) continue;
        const TypedVariant& value = entry->m_kVariant;
        if (value.m_value.HasFlag(Flags::IsChildTypedVariantMap) || value.m_value.HasFlag(Flags::IsChildTypedVariantVector)
            || value.m_value.HasFlag(Flags::IsChildTypedVariantVectorMap)) {
            TypedVariant copy;
            source.EditManager()->CreateVariant(copy, value);
            auto added = variants.insert(CONST_ENTRY(entry->m_key, TypedVariant(false)));
            (*added.first).second = std::move(copy);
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
                    void* buffer = Platform::Malloc(bytes, DATA_TYPED_VARIANT_MAP_CPP, 964, 1, 0);
                    if (buffer) {
                        copy.m_value.Set(value.GetElementSize(), value.GetElementCount(), buffer,
                                         static_cast<unsigned int>(Flags::OwnsMemory));
                    }
                }
                if (copy.m_value.m_pBuffer) std::memcpy(copy.m_value.m_pBuffer, value.m_value.m_pBuffer, bytes);
                variants[entry->m_key] = std::move(copy);
            } else {
                copy.m_value.m_ilValue = value.m_value.m_ilValue;
                if (value.m_value.HasFlag(Flags::ValueIsLong)) copy.m_value.SetFlags(Flags::ValueIsLong);
                variants[entry->m_key] = std::move(copy);
            }
        }
    }
    SetManager(const_cast<TypedVariantVectorMap&>(source).GetManager());
}

// Linux Civ6 VA 0x3961a80
void TypedVariantMap::Copy(const TypedVariantKeyedContainer& source, const KeyFilter* filter, bool merge) {
    if (source.GetType() == VariantContainerTypes::TYPED_VARIANT_MAP) {
        Copy(static_cast<const TypedVariantMap&>(source), filter, merge);
    } else if (source.GetType() == VariantContainerTypes::TYPED_VARIANT_VECTOR_MAP) {
        Copy(static_cast<const TypedVariantVectorMap&>(source), filter, merge);
    }
}

// Linux Civ6 VA 0x3961af0
void TypedVariantMap::MoveFrom(TypedVariantMap& source, KeyFilter* filter, bool merge) {
    if (!merge) Clear(filter);
    for (auto entry = source.variants.begin(); entry != source.variants.end(); ++entry) {
        if (filter && filter->find((*entry).first) == filter->end()) continue;
        *entry;
        TypedVariant& value = (*entry).second;
        variants[(*entry).first] = std::move(value);
    }
    manager = source.manager;
}

// Linux Civ6 VA 0x3961c10
void TypedVariantMap::MoveFrom(TypedVariantVectorMap& source, KeyFilter* filter, bool merge) {
    if (!merge) Clear(filter);
    for (auto entry = source.EditMap().begin(); entry != source.EditMap().end(); ++entry) {
        if (filter && filter->find(entry->m_key) == filter->end()) continue;
        TypedVariant& value = entry->m_kVariant;
        variants[entry->m_key] = std::move(value);
    }
    manager = source.GetManager();
}

// Linux Civ6 VA 0x3961ce0
void TypedVariantMap::MoveFrom(TypedVariantKeyedContainer& source, KeyFilter* filter, bool merge) {
    if (source.GetType() == VariantContainerTypes::TYPED_VARIANT_MAP) {
        MoveFrom(static_cast<TypedVariantMap&>(source), filter, merge);
    } else if (source.GetType() == VariantContainerTypes::TYPED_VARIANT_VECTOR_MAP) {
        MoveFrom(static_cast<TypedVariantVectorMap&>(source), filter, merge);
    }
}

// Linux Civ6 VA 0x3961d50
bool TypedVariantMap::Validate() const {
    for (auto entry = variants.begin(); entry != variants.end(); ++entry) {
        const TypedVariant& value = (*entry).second;
        if (value.IsArray()) {
            value.GetElementSize();
            value.GetElementCount();
            value.GetAs<void*>();
        } else if (value.GetType() == VariantValueType::dvt_TypedVariantMap) {
            const TypedVariantMap* map = value;
            if (map) map->Validate();
        } else {
            value.GetElementSize();
        }
    }
    return true;
}

// Linux Civ6 VA 0x3961e50
void TypedVariantMap::Serialize(Serialization::OStream& stream, VariantSerializationOptions options) const {
    SerializeHeader(stream, options);
    for (auto entry = variants.begin(); entry != variants.end(); ++entry) {
        SerializeMember(stream, entry->first, entry->second, options);
    }
}

// Linux Civ6 VA 0x3961f20
Serialization::OStream& operator<<(Serialization::OStream& stream, const TypedVariantMap& value) {
    value.Serialize(stream, VariantSerializationOptions::NoOptions);
    return stream;
}

// Linux Civ6 VA 0x3961f40
Serialization::IStream& operator>>(Serialization::IStream& stream, TypedVariantMap& value) {
    value.Unserialize(stream, nullptr);
    return stream;
}

} // namespace Data
