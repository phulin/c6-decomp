#include <EASTL/utility.h>
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Platform/Common/Platform_String.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

namespace Data {

template TypedVariant* TypedVariantMap::SetVariant(
    unsigned, const int&, VariantValueType, unsigned);
template TypedVariant* TypedVariantMap::SetVariant(
    unsigned, const float&, VariantValueType, unsigned);
template TypedVariant* TypedVariantMap::SetVariant(
    unsigned, const GameCore::Player::DistrictID&, VariantValueType, unsigned);
template TypedVariant* TypedVariantMap::SetVariant(
    unsigned, const GameCore::Player::CityID&, VariantValueType, unsigned);
template TypedVariant* TypedVariantMap::SetVariant(
    unsigned, const GameCore::Player::ComponentID&, VariantValueType, unsigned);
template TypedVariant* TypedVariantMap::SetVariant(
    unsigned, const GameCore::PlotCoord&, VariantValueType, unsigned);
template TypedVariant* TypedVariantMap::SetVariant(
    unsigned, const GameCore::Player::ComponentID*, unsigned, VariantValueType, unsigned);
template TypedVariant* TypedVariantMap::SetVariant(
    unsigned, const GameCore::Events::BuildingEvent::BuildingVisState1*, unsigned,
    VariantValueType, unsigned);

} // namespace Data

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include <cstring>

namespace Platform { void* memcpy(void*, const void*, std::size_t); }

#include "CivTech/Libs/String/Common/String_Buffer.h"

namespace Data {

// Linux XP2 RVA 0x2724970
template GameCore::PlotCoord* ArrayVariant::GetAs() const;
// Linux XP2 RVA 0x2724980
template GameCore::Player::UnitID* ArrayVariant::GetAs() const;
// Linux XP2 RVA 0x27249a0
template GameCore::Player::CityID* ArrayVariant::GetAs() const;
// Linux XP2 RVA 0x27249b0
template GameCore::Player::DistrictID* ArrayVariant::GetAs() const;
// Linux XP2 RVA 0x27249c0
template GameCore::Player::ComponentID* ArrayVariant::GetAs() const;

} // namespace Data

#include "CivTech/Libs/Types/Types_ArrayMap.h"
#include "CivTech/Libs/Types/Types_Vector.h"

// The set of keys that Data copies and clears are limited to.
namespace Types {
using Entry = pair<unsigned, bool>;
using Filter = ArrayMap<unsigned, bool, 128, 1, 0, Platform::StaticHeapAllocator>;
using Storage = Vector<Entry, LinearAlloc::DefaultInlineStatic<Entry, 128, Platform::StaticHeapAllocator<1, 0>>>;

template Filter::const_iterator Filter::find(const unsigned&) const;
// Linux Civ6 VA 0x31eddc0
template const Entry* Storage::end() const;
// Linux Civ6 VA 0x31edde0
template const Entry* Storage::begin() const;
// Linux Civ6 VA 0x31ede50
template Entry* Storage::end();
// Linux Civ6 VA 0x31edee0
template Entry* Storage::begin();
// Linux Civ6 VA 0x31ee160
template unsigned Storage::size() const;
} // namespace Types

#include "CivTech/Libs/Crypto/Common/Crypto_Crc32.h"

namespace Platform {
void* memcpy(void* destination, const void* source, std::size_t bytes);
int strcmp(const char* left, const char* right);
char* strcpy(char* destination, const char* source);
} // namespace Platform

namespace Data {

VariantManager ms_DefaultManager;

namespace {
VariantKey (*s_KeyCreator)(const char*) = VariantManager::DefaultKeyCreator;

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
            const unsigned int length = std::strlen(name);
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
            if (text != names.end()) *name = (*text).second;
            else *name = 0;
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

extern VariantManager ms_DefaultManager;

// The slots follow the calls at Civ6 VA 0x396a500 to 0x396a620. BeginChanges
// and EndChanges both call the same slot.
class VariantChangedSignal {
public:
    virtual ~VariantChangedSignal();
    virtual void KeysChanged(unsigned int count, const unsigned int* keys, const TypedVariant* value,
                             VariantContainer* container) = 0;
    virtual void KeysChanged(unsigned int count, const unsigned int* keys, const Variant* value,
                             VariantContainer* container) = 0;
    virtual void BeginChanges() = 0;
    virtual void EndChanges() = 0;
    virtual bool SetState(bool enabled) = 0;
};

// Linux Civ6 VA 0x39686c0
VariantContainer::VariantContainer() : parent(nullptr), manager(nullptr) {}

// Linux Civ6 VA 0x39686e0 0x396a4f0
VariantContainer::~VariantContainer() {}

// Linux Civ6 VA 0x396a500
void VariantContainer::SignalKeyValueChanged(unsigned int key, const TypedVariant* value) {
    if (changed) changed->KeysChanged(1, &key, value, this);
    else if (parent) parent->SignalKeyValueChanged(key, value);
}

// Linux Civ6 VA 0x396a550
void VariantContainer::SignalKeyValueChanged(unsigned int key, const Variant* value) {
    if (changed) changed->KeysChanged(1, &key, value, this);
    else if (parent) parent->SignalKeyValueChanged(key, value);
}

// Linux Civ6 VA 0x396a5a0
void VariantContainer::SetChangedSignalHandler(std::shared_ptr<VariantChangedSignal> handler) {
    if (changed != handler) changed = handler;
}

// Linux Civ6 VA 0x396a600
void VariantContainer::BeginChanges() {
    if (changed) changed->BeginChanges();
}

// Linux Civ6 VA 0x396a610
void VariantContainer::EndChanges() {
    if (changed) changed->BeginChanges();
}

// Linux Civ6 VA 0x396a620
bool VariantContainer::SetChangedSignalState(bool enabled) { return changed ? changed->SetState(enabled) : false; }

// Linux Civ6 VA 0x3968b60
void VariantContainer::SetManager_Base(VariantManager* value) { manager = value ? value : &ms_DefaultManager; }

// Linux Civ6 VA 0x396b580
VariantManager* VariantContainer::GetManager() { return manager; }

// Linux Civ6 VA 0x396b590
const VariantManager* VariantContainer::GetManager() const { return manager; }

// Linux Civ6 VA 0x3963320
VariantManager* VariantContainer::EditManager() const { return manager; }

} // namespace Data

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

namespace Data {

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

// Linux Civ6 VA 0x3969dd0
void VariantVector::Copy(const VariantVector& source) {
    Clear();
    for (auto entry = source.entries.begin(); entry != source.entries.end(); ++entry) entries.push_back(*entry);
}

// Linux Civ6 VA 0x3969e30
VariantVector::VariantVector() {}

// Linux Civ6 VA 0x396b5a0 0x396b5d0
VariantVector::~VariantVector() = default;

// Linux Civ6 VA 0x396b5f0
VariantContainerTypes VariantVector::GetType() const { return VariantContainerTypes::VARIANT_VECTOR; }

// Linux Civ6 VA 0x3969e70
void VariantVector::SetManager(VariantManager* value) { SetManager_Base(value); }

// Linux Civ6 VA 0x3969e80
Variant* VariantVector::AddVariant(bool value) {
    entries.push_back(Variant(value));
    return &entries.back();
}

// Linux Civ6 VA 0x3969ec0
Variant* VariantVector::AddVariant(int value) {
    entries.push_back(Variant(value));
    return &entries.back();
}

// Linux Civ6 VA 0x3969f00
Variant* VariantVector::AddVariant(unsigned int value) {
    entries.push_back(Variant(value));
    return &entries.back();
}

// Linux Civ6 VA 0x3969f40
Variant* VariantVector::AddVariant(float value) {
    entries.push_back(Variant(value));
    return &entries.back();
}

// Linux Civ6 VA 0x3969f80
Variant* VariantVector::AddVariant(unsigned int, const Variant& value) {
    entries.push_back(Variant(value));
    return &entries.back();
}

// Linux Civ6 VA 0x3969fb0
Variant* VariantVector::GetVariant(unsigned int index) {
    if (index < entries.size()) return &entries[index];
    return nullptr;
}

// Linux Civ6 VA 0x3969fe0
bool VariantVector::RemoveVariant(Variant* variant) {
    for (auto entry = entries.begin(); entry != entries.end(); ++entry) {
        if (entry == variant) {
            entries.erase(entry);
            return true;
        }
    }
    return false;
}

// Linux Civ6 VA 0x396a040
bool VariantVector::RemoveVariant(unsigned int index) {
    if (index < entries.size()) {
        for (auto entry = entries.begin(); entry != entries.end(); --index, ++entry) {
            if (index == 0) {
                entries.erase(entry);
                return true;
            }
        }
    }
    return false;
}

// Linux Civ6 VA 0x396a0a0
void VariantVector::Clear() { entries.clear(); }

} // namespace Data

namespace Platform {
void* memcpy(void* destination, const void* source, std::size_t bytes);
} // namespace Platform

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

} // namespace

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
    if (value && *value) return SetVariant(key, value, 1, static_cast<unsigned>(Platform::strlen(value)) + 1);
    return SetVariant(key, nullptr, 0, 0);
}

// Linux Civ6 VA 0x3969300
ArrayVariant* VariantMap::SetVariant(unsigned int key, const char16_t* value) {
    if (value && *value) return SetVariant(key, value, 2, static_cast<unsigned>(Platform::strlen(value)) + 1);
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

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

namespace Data {
namespace {

// Linux Civ6 VA 0x39673a0
const char* TypeName(VariantValueType type) {
    static const char* const names[] = {
        "None", "Bool", "Int", "UInt", "Float", "Char", "Char16", "GUID",
        "VariantMap", "VariantVector", "TypedVariantMap", "TypedVariantVector",
        "Coord2DInt16", "Coord2DInt32", "Coord2DFloat", "Coord3DInt16", "Coord3DInt32",
        "Coord3DFloat", "PairInt16", "PairInt32", "Int64", "UInt64"
    };
    const auto index = static_cast<unsigned>(type);
    return index < sizeof(names) / sizeof(*names) ? names[index] : "UndefinedType";
}

template<class T>
T Read(const void* bytes) {
    T value;
    std::memcpy(&value, bytes, sizeof(value));
    return value;
}

// Linux Civ6 VA 0x39677a0
void AppendElement(AutoVariableString& text, VariantValueType type, const void* bytes) {
    using T = VariantValueType;
    switch (type) {
    case T::dvt_None: text += "No Value"; break;
    case T::dvt_Bool: text += Read<bool>(bytes) ? "true" : "false"; break;
    case T::dvt_Int32: text.append_sprintf("%i", Read<int>(bytes)); break;
    case T::dvt_UInt32: text.append_sprintf("%u", Read<unsigned>(bytes)); break;
    case T::dvt_Float: text.append_sprintf("%f", Read<float>(bytes)); break;
    case T::dvt_char8: text += Read<char>(bytes); break;
    case T::dvt_UInt64: text.append_sprintf("%llu", Read<uint64>(bytes)); break;
    case T::dvt_TypedVariantMap:
        if (auto map = Read<TypedVariantMap*>(bytes)) text += map->toString();
        break;
    case T::dvt_TypedVariantVector:
        if (auto vector = Read<TypedVariantVector*>(bytes)) text += vector->toString();
        break;
    default: text += "Unparsed VarType"; break;
    }
}

void AppendArray(AutoVariableString& text, const ArrayVariant& value, VariantValueType type) {
    const auto count = value.GetElementCount();
    const auto size = value.GetElementSize();
    if (!count || !value.m_pBuffer) return;
    if (type == VariantValueType::dvt_char8 && size == 1) {
        text.append(value.m_pchBuffer, strnlen(value.m_pchBuffer, count));
        return;
    }
    for (unsigned i = 0; i < count; ++i)
        AppendElement(text, type, value.m_pchBuffer + i * size);
}

} // namespace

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

// Linux Civ6 VA 0x396b550, 0x39675a0
AutoVariableString TypedVariant::toString() const {
    AutoVariableString text(TypeName(GetType()));
    if (IsArray()) {
        text += '{';
        AppendArray(text, m_value, GetType());
        text += '}';
    } else {
        text += '(';
        AppendElement(text, GetType(), &m_value);
        text += ')';
    }
    return text;
}

// Linux Civ6 VA 0x3969620, 0x39696a0
AutoVariableString VariantMap::toString() const {
    AutoVariableString text;
    for (const auto& entry : scalars) {
        const char* name = nullptr;
        const VariantType* type = nullptr;
        const auto& value = entry.second;
        if (!manager || !manager->FindKey(entry.first, &type, &name) || !name) {
            text.append_sprintf("Unknown Variant Key(%u), Int Value(%i), ", entry.first, value.m_iValue);
            continue;
        }
        using T = VariantValueType;
        switch (type->GetType()) {
        case T::dvt_None: text.append_sprintf("%s = No Value, ", name); break;
        case T::dvt_Bool: text.append_sprintf("%s = Bool(%s), ", name, value.m_bValue ? "True" : "False"); break;
        case T::dvt_Int32: text.append_sprintf("%s = Int(%i), ", name, value.m_iValue); break;
        case T::dvt_UInt32: text.append_sprintf("%s = UInt(%u), ", name, value.m_uiValue); break;
        case T::dvt_Float: text.append_sprintf("%s = Float(%f), ", name, value.m_fValue); break;
        case T::dvt_char8: text.append_sprintf("%s = Char(%c), ", name, value.m_iValue); break;
        case T::dvt_GUID: text.append_sprintf("%s = GUID(%u), ", name, value.m_uiValue); break;
        default: break;
        }
    }
    for (const auto& entry : arrays) {
        const char* name = nullptr;
        const VariantType* type = nullptr;
        if (!manager || !manager->FindKey(entry.first, &type, &name) || !name) {
            text.append_sprintf("Unknown Variant Key(%u), ", entry.first);
            continue;
        }
        text.append_sprintf("%s = %s(", name, TypeName(type->GetType()));
        AppendArray(text, entry.second, type->GetType());
        text += "), ";
    }
    if (text.size() > 0x807) text.resize(0x807);
    return text;
}

} // namespace Data

AutoVariableString& operator<<(AutoVariableString& text, const Data::VariantMap& map) {
    text += map.toString();
    return text;
}

// Linux Civ6 VA 0x396a690
AutoVariableString& operator<<(AutoVariableString& text, const Data::TypedVariant& value) {
    text += value.toString();
    return text;
}
