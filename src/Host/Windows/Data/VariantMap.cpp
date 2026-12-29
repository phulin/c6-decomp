#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantMap.hpp"

#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantContainerTypes.hpp"
#include "Reconstruction/inc/Data/VariantManager.hpp"
#include "Reconstruction/inc/Data/VariantVector.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "ArrayMap.hpp"

#include <cstring>

namespace Platform {
void* memcpy(void* destination, const void* source, std::size_t bytes);
namespace Details {
template<class T> std::size_t impl_strlen(const T* text);
}
} // namespace Platform

// Allocation records name the original source file.
#define DATA_VARIANT_CPP \
    R"(G:\BuildAgent\work\26d31e7d2eca7bbe\CivTech\Libs\DataVariant\Data_Variant.cpp)"

// Civ6's EASTL has no forwarding pair constructors or map insertion. Constant
// operands select the copying overloads in ours.
#define CONST_ENTRY(type, value) \
    static_cast<const type&>(type(static_cast<const unsigned int&>(key), \
                                  static_cast<const type::second_type&>(value)))

namespace Data {

extern VariantManager ms_DefaultManager;

namespace {
using ScalarEntry = eastl::pair<const unsigned int, Variant>;
using ArrayEntry = eastl::pair<const unsigned int, ArrayVariant>;

Variant s_EmptyVariant;
ArrayVariant s_EmptyArrayVariant;

std::size_t Length(const char* text) { return text ? std::strlen(text) : 0; }
std::size_t Length(const char16_t* text) { return text ? Platform::Details::impl_strlen(text) : 0; }
} // namespace

// Linux Civ6 VA 0x396ade0
inline ArrayVariant::ArrayVariant(VariantMap* map, uint flags) { Set(map, flags); }

// Linux Civ6 VA 0x396aec0
inline ArrayVariant::ArrayVariant(VariantVector* vector, uint flags) { Set(vector, flags); }

// Linux Civ6 VA 0x3968610
VariantMap::VariantMap() { SetManager(&ms_DefaultManager); }

// Linux Civ6 VA 0x3968700
VariantMap::VariantMap(VariantManager* value) { SetManager(value); }

// Linux Civ6 VA 0x39687c0 0x3968a90
VariantMap::~VariantMap() { Clear(nullptr); }

// Linux Civ6 VA 0x396b570
VariantContainerTypes VariantMap::GetType() const { return VariantContainerTypes::VARIANT_MAP; }

// Linux Civ6 VA 0x3968830
void VariantMap::Clear(Types::ArrayMap<unsigned, bool, 128, 1, 0, Platform::StaticHeapAllocator>* filter) {
    auto entry = arrays.begin();
    while (entry != arrays.end()) {
        auto& item = *entry;
        if (filter && filter->size() && filter->find(entry->first) == filter->end()) {
            ++entry;
        } else {
            ArrayVariant& value = item.second;
            if (value.HasFlag(Flags::OwnsMemory)) {
                if (value.HasFlag(Flags::IsChildVariantMap) || value.HasFlag(Flags::IsChildVariantVector)) {
                    delete static_cast<VariantContainer*>(value.m_pBuffer);
                } else if (value.m_pBuffer) {
                    if (manager) manager->FreeArrayBuffer(&value);
                    else Platform::Free(value.m_pBuffer);
                }
            }
            arrays.erase(entry++);
        }
    }
    if (filter && filter->size()) {
        // Civ6 advances twice after an erase.
        for (auto scalar = scalars.begin(); scalar != scalars.end(); ++scalar) {
            if (filter->find(scalar->first) != filter->end()) scalars.erase(scalar++);
        }
    } else {
        scalars.clear();
    }
}

// Linux Civ6 VA 0x3968ab0
void VariantMap::SetManager(VariantManager* value) {
    for (auto entry = arrays.begin(); entry != arrays.end(); ++entry) {
        VariantContainer* container = (*entry).second;
        if (container) container->SetManager(value);
    }
    SetManager_Base(value);
}

// Linux Civ6 VA 0x3968b80
const Variant* VariantMap::FindVariant(unsigned int key) const {
    auto entry = scalars.find(key);
    if (entry != scalars.end()) return &(*entry).second;
    return nullptr;
}

// Linux Civ6 VA 0x3968be0
Variant* VariantMap::FindVariant(unsigned int key) {
    auto entry = scalars.find(key);
    if (entry != scalars.end()) return &(*entry).second;
    return nullptr;
}

// Linux Civ6 VA 0x3968c50
const ArrayVariant* VariantMap::FindArrayVariant(unsigned int key) const {
    auto entry = arrays.find(key);
    if (entry != arrays.end()) return &(*entry).second;
    return nullptr;
}

// Linux Civ6 VA 0x3968cb0
ArrayVariant* VariantMap::FindArrayVariant(unsigned int key) {
    auto entry = arrays.find(key);
    if (entry != arrays.end()) return &(*entry).second;
    return nullptr;
}

// Linux Civ6 VA 0x3968d20
const Variant& VariantMap::GetVariant(unsigned int key) const {
    auto entry = scalars.find(key);
    if (entry != scalars.end()) return (*entry).second;
    return s_EmptyVariant;
}

// Linux Civ6 VA 0x3968d80
const ArrayVariant& VariantMap::GetArrayVariant(unsigned int key) const {
    auto entry = arrays.find(key);
    if (entry != arrays.end()) return (*entry).second;
    return s_EmptyArrayVariant;
}

// Linux Civ6 VA 0x3968de0
Variant* VariantMap::SetVariant(unsigned int key, bool value) {
    auto entry = scalars.find(key);
    if (entry != scalars.end()) {
        (*entry).second.m_bValue = value;
        return &(*entry).second;
    }
    return &(*scalars.insert(CONST_ENTRY(ScalarEntry, Variant(value))).first).second;
}

// Linux Civ6 VA 0x3968ea0
Variant* VariantMap::SetVariant(unsigned int key, int value) {
    auto entry = scalars.find(key);
    if (entry != scalars.end()) {
        (*entry).second.m_iValue = value;
        return &(*entry).second;
    }
    return &(*scalars.insert(CONST_ENTRY(ScalarEntry, Variant(value))).first).second;
}

// Linux Civ6 VA 0x3968f60
Variant* VariantMap::SetVariant(unsigned int key, unsigned int value) {
    auto entry = scalars.find(key);
    if (entry != scalars.end()) {
        (*entry).second.m_uiValue = value;
        return &(*entry).second;
    }
    return &(*scalars.insert(CONST_ENTRY(ScalarEntry, Variant(value))).first).second;
}

// Linux Civ6 VA 0x3969020
Variant* VariantMap::SetVariant(unsigned int key, float value) {
    auto entry = scalars.find(key);
    if (entry != scalars.end()) {
        (*entry).second.m_fValue = value;
        return &(*entry).second;
    }
    return &(*scalars.insert(CONST_ENTRY(ScalarEntry, Variant(value))).first).second;
}

// Linux Civ6 VA 0x39690e0
ArrayVariant* VariantMap::SetVariant(unsigned int key, const char* value) {
    if (value && *value) return SetVariant(key, value, 1, Length(value) + 1);
    return SetVariant(key, nullptr, 0, 0);
}

// Linux Civ6 VA 0x3969300
ArrayVariant* VariantMap::SetVariant(unsigned int key, const char16_t* value) {
    if (value && *value) return SetVariant(key, value, 2, Length(value) + 1);
    return SetVariant(key, nullptr, 0, 0);
}

// Linux Civ6 VA 0x3969140
ArrayVariant* VariantMap::SetVariant(unsigned int key, const void* data, unsigned int size, unsigned int count) {
    const unsigned int bytes = count * size;
    auto entry = arrays.find(key);
    if (entry != arrays.end()) {
        ArrayVariant& value = (*entry).second;
        if (data && bytes) {
            if (value.GetElementSize() * value.GetElementCount() < bytes) {
                if (!manager->ResizeArrayBuffer(size, count, &value)
                    && !manager->CreateArrayBuffer(size, count, &value)) return nullptr;
            } else if (!manager->CreateArrayBuffer(size, count, &value)) {
                return nullptr;
            }
            Platform::memcpy(value.m_pBuffer, data, bytes);
        } else {
            manager->FreeArrayBuffer(&value);
        }
        return &(*entry).second;
    }
    ArrayVariant value;
    if (data && bytes) {
        if (!manager->CreateArrayBuffer(size, count, &value)) return nullptr;
        Platform::memcpy(value.m_pBuffer, data, bytes);
    }
    return &(*arrays.insert(CONST_ENTRY(ArrayEntry, value)).first).second;
}

// Linux Civ6 VA 0x3969360
Variant* VariantMap::SetVariant(unsigned int key, const Variant& value) {
    auto entry = scalars.find(key);
    if (entry != scalars.end()) {
        (*entry).second = value;
        return &(*entry).second;
    }
    return &(*scalars.insert(CONST_ENTRY(ScalarEntry, value)).first).second;
}

// Linux Civ6 VA 0x3969410
ArrayVariant* VariantMap::SetVariant(unsigned int key, const ArrayVariant& value) {
    auto entry = arrays.find(key);
    if (entry != arrays.end()) {
        (*entry).second = value;
        return &(*entry).second;
    }
    return &(*arrays.insert(CONST_ENTRY(ArrayEntry, value)).first).second;
}

// Linux Civ6 VA 0x39694c0
bool VariantMap::RemoveVariant(unsigned int key) {
    auto scalar = scalars.find(key);
    if (scalar != scalars.end()) {
        scalars.erase(scalar);
        return true;
    } else {
        auto entry = arrays.find(key);
        if (entry != arrays.end()) {
            ArrayVariant& value = (*entry).second;
            if (value.HasFlag(Flags::OwnsMemory)) {
                if (value.HasFlag(Flags::IsChildVariantMap) || value.HasFlag(Flags::IsChildVariantVector)) {
                    delete static_cast<VariantContainer*>(value.m_pBuffer);
                } else if (value.m_pBuffer) {
                    if (manager) manager->FreeArrayBuffer(&value);
                    else Platform::Free(value.m_pBuffer);
                }
            }
            arrays.erase(entry);
            return true;
        }
    }
    return false;
}

// Linux Civ6 VA 0x39699a0
void VariantMap::Copy(const VariantMap& source,
                      Types::ArrayMap<unsigned, bool, 128, 1, 0, Platform::StaticHeapAllocator>* filter) {
    Clear(filter);
    if (filter && filter->size()) {
        for (auto entry = source.scalars.begin(); entry != source.scalars.end(); ++entry) {
            if (filter->find(entry->first) != filter->end()) SetVariant(entry->first, entry->second);
        }
    } else {
        scalars = source.scalars;
    }
    for (auto entry = source.arrays.begin(); entry != source.arrays.end(); ++entry) {
        auto& item = *entry;
        if (filter && filter->size() && filter->find(entry->first) == filter->end()) continue;
        const ArrayVariant& value = item.second;
        if (value.HasFlag(Flags::IsChildVariantMap)) {
            auto* map = new (Platform::GetMemBlockType(), DATA_VARIANT_CPP, 1090, 1, 0) VariantMap;
            map->Copy(*value.m_pkVariantMap, nullptr);
            ArrayVariant copy(map, static_cast<uint>(Flags::OwnsMemory));
            arrays[(*entry).first] = copy;
        } else if (value.HasFlag(Flags::IsChildVariantVector)) {
            auto* vector = new (Platform::GetMemBlockType(), DATA_VARIANT_CPP, 1099, 1, 0) VariantVector;
            vector->Copy(*value.m_pkVariantVector);
            ArrayVariant copy(vector, static_cast<uint>(Flags::OwnsMemory));
            arrays[(*entry).first] = copy;
        } else if (value.m_pBuffer) {
            ArrayVariant copy;
            const unsigned int bytes = value.GetElementSize() * value.GetElementCount();
            if (manager) {
                manager->CreateArrayBuffer(value.GetElementSize(), value.GetElementCount(), &copy);
            } else {
                void* buffer = Platform::Malloc(bytes, DATA_VARIANT_CPP, 1114, 1, 0);
                if (buffer) {
                    copy.Set(value.GetElementSize(), value.GetElementCount(), buffer,
                             static_cast<uint>(Flags::OwnsMemory));
                }
            }
            if (copy.m_pBuffer) {
                std::memcpy(copy.m_pBuffer, value.m_pBuffer, bytes);
                arrays[(*entry).first] = copy;
            }
        }
    }
    manager = source.manager;
}

} // namespace Data
