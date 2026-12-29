#pragma once

#include "CivTech/Libs/String/Common/String_Buffer.h"

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantSerializationOptions.hpp"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include <cstddef>
#include <EASTL/map.h>

namespace Serialization { class OStream; }

class AutoVariableString;

namespace Data {

class TypedVariantVectorMap;
enum class VariantValueType : short;

// Civ6 VA 0x395f070 constructs the base then calls the EASTL map
// constructor at 0x3961ff0. XP2 Data_Variant.h:1239,1305,1310 and
// the iterator and assignment DIEs supply the inline declarations.
class TypedVariantMap : public TypedVariantKeyedContainer {
public:
    TypedVariantMap();
    TypedVariantMap(TypedVariantManager*);
    TypedVariantMap(const TypedVariantMap&);
    TypedVariantMap(TypedVariantMap&&);
    ~TypedVariantMap() override;
    // XP2 declaration 0x27bde50
    VariantContainerTypes GetType() const override;
    void SetManager(VariantManager*) override;
    const TypedVariant* FindVariant(unsigned int) const override;
    TypedVariant* FindVariant(unsigned int) override;
    const TypedVariant& GetVariant(unsigned int) const override;
    const TypedVariant* GetVariantAtIndex(unsigned int, unsigned int*) const override;
    TypedVariant* GetVariantAtIndex(unsigned int, unsigned int*) override;
    TypedVariant* SetVariant(unsigned int, bool) override;
    TypedVariant* SetVariant(unsigned int, int) override;
    TypedVariant* SetVariant(unsigned int, unsigned int) override;
    TypedVariant* SetVariant(unsigned int, float) override;
    TypedVariant* SetVariant(unsigned int, std::int64_t) override;
    TypedVariant* SetVariant(unsigned int, std::uint64_t) override;
    TypedVariant* SetVariant(unsigned int, char const*) override;
    TypedVariant* SetVariant(unsigned int, char16_t const*) override;
    TypedVariant* SetVariant(unsigned int, char16_t const*, unsigned int) override;
    TypedVariant* SetVariant(unsigned int, char const*, unsigned int) override;
    TypedVariant* SetVariant(unsigned int, unsigned char const*, unsigned int) override;
    TypedVariant* SetVariant(unsigned int, bool const*, unsigned int) override;
    TypedVariant* SetVariant(unsigned int, int const*, unsigned int) override;
    TypedVariant* SetVariant(unsigned int, unsigned int const*, unsigned int) override;
    TypedVariant* SetVariant(unsigned int, std::int64_t const*, unsigned int) override;
    TypedVariant* SetVariant(unsigned int, std::uint64_t const*, unsigned int) override;
    TypedVariant* SetVariant(unsigned int, float const*, unsigned int) override;
    TypedVariant* SetVariant(unsigned int, VariantValueType, void const*, unsigned int, unsigned int, unsigned int) override;
    TypedVariant* SetVariant(unsigned int, TypedVariantMap*) override;
    TypedVariant* SetVariant(unsigned int, TypedVariantVector*) override;
    TypedVariant* SetVariant(unsigned int, TypedVariantVectorMap*) override;
    TypedVariant* SetVariant(unsigned int, VariantMap*) override;
    TypedVariant* SetVariant(unsigned int, TypedVariant const&) override;
    TypedVariant* SetVariant(unsigned int, TypedVariant&&) override;
    bool RemoveVariant(unsigned int) override;
    // XP2 declaration 0x24233a0
    // XP2 declaration 0x24233d0
    // XP2 declaration 0x28698c0
    // XP2 declaration 0x28698f0
    // XP2 declaration 0x28e3c40
    // XP2 declaration 0x28e3c90
    template<class T>
    TypedVariant* SetVariant(unsigned int key, const T& value, VariantValueType type, unsigned int flags);
    // XP2 declaration 0x2869920
    // XP2 declaration 0x2d818b0
    template<class T>
    TypedVariant* SetVariant(unsigned int key, const T* value, unsigned int count,
                             VariantValueType type, unsigned int flags);
    TypedVariant* CreateVariant(unsigned int, VariantValueType, VariantModifierType) override;
    TypedVariant* CreateVariantType(unsigned int, VariantValueType) override;
    TypedVariant* CreateRegisteredVariant(unsigned int) override;
    void Clear(const KeyFilter*) override;
    void Copy(const TypedVariantVectorMap&, const KeyFilter*, bool) override;
    void Copy(const TypedVariantMap&, const KeyFilter*, bool) override;
    void Copy(const TypedVariantKeyedContainer&, const KeyFilter*, bool) override;
    TypedVariant* Copy(unsigned int, const TypedVariant*) override;
    void MoveFrom(TypedVariantVectorMap&, KeyFilter*, bool) override;
    void MoveFrom(TypedVariantMap&, KeyFilter*, bool) override;
    void MoveFrom(TypedVariantKeyedContainer&, KeyFilter*, bool) override;
    TypedVariant* MoveFrom(unsigned int, TypedVariant*) override;
    // XP2 declaration 0x270bb50
    TypedVariantMap& operator=(const TypedVariantMap&) override;
    // XP2 declaration 0x2693db0
    TypedVariantMap& operator=(TypedVariantMap&&) override;
    // XP2 declaration 0x2d4b280
    TypedVariantMap& operator=(const TypedVariantVectorMap&) override;
    TypedVariantMap& operator=(TypedVariantVectorMap&&) override;
    TypedVariantMap& operator=(const TypedVariantKeyedContainer&) override;
    TypedVariantMap& operator=(TypedVariantKeyedContainer&&) override;
    // XP2 declaration 0x27754c0
    unsigned int GetSize() const override;
    bool Validate() const override;
    void Serialize(::Serialization::OStream&, VariantSerializationOptions) const override;

    using const_iterator = eastl::map<unsigned int, TypedVariant>::const_iterator;
    // XP2 declaration 0x27248d0
    const_iterator Begin() const;
    // XP2 declaration 0x27248f0
    const_iterator End() const;
    // XP2 declaration 0x28e8db0
    const_iterator begin() const;
    // XP2 declaration 0x28e8dc0
    const_iterator end() const;

    // Civ6 0x3966de0 and 0x3966df0 return the storage at 0x28.
    const eastl::map<unsigned int, TypedVariant>& GetMap() const;
    eastl::map<unsigned int, TypedVariant>& EditMap();
    // Civ6 0x3960fd0 and 0x3961150.
    AutoVariableString toString() const;
    int DebugPrint(char*, std::size_t) const;

private:
    // Civ6 0x395ff80
    void Clear(TypedVariant&);

    eastl::map<unsigned int, TypedVariant> variants; // 0x28, inferred name and access
};

C6_ASSERT(sizeof(TypedVariantMap) == 0x58);

} // namespace Data

#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantType.hpp"

namespace Data {

// Linux XP2 RVA 0x206fd20
inline VariantValueType VariantType::GetType() const { return m_type; }

inline VariantType::VariantType()
    : m_type(VariantValueType::dvt_None), m_modifiers(VariantModifierType::dvt_NoModifiers) {}
}

#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.hpp"
namespace Data {
inline ArrayVariant::ArrayVariant()
    : m_pBuffer(nullptr), m_uiElementSize(0), m_uiElementCount(0) {}
}
namespace Data {
inline bool ArrayVariant::HasFlag(ElementFlags flags) const {
    return (m_uiElementCount & static_cast<uint>(flags)) != 0;
}
}
namespace Data {
inline uint ArrayVariant::GetElementSize() const { return m_uiElementSize; }
}
namespace Data {
inline uint ArrayVariant::GetElementCount() const {
    return m_uiElementCount & static_cast<uint>(ElementFlags::ElementMask);
}
}
namespace Data {
inline void ArrayVariant::Clear() {
    m_pBuffer = nullptr;
    m_uiElementSize = 0;
    m_uiElementCount = 0;
}
}
namespace Data {
inline void ArrayVariant::Set(bool value) {
    m_uiElementSize = 0;
    m_uiElementCount = 0;
    m_bValue = value;
}
}
namespace Data {
inline void ArrayVariant::Set(int32 value) {
    m_uiElementSize = 0;
    m_uiElementCount = 0;
    m_iValue = value;
}
}
namespace Data {
inline void ArrayVariant::Set(uint32 value) {
    m_uiElementSize = 0;
    m_uiElementCount = 0;
    m_uiValue = value;
}
}
namespace Data {
inline void ArrayVariant::SetFlags(ElementFlags flags) {
    m_uiElementCount |= static_cast<uint>(flags) & static_cast<uint>(ElementFlags::FlagsMask);
}
}
namespace Data {
inline void ArrayVariant::Set(uint size, uint count, void* buffer, uint flags) {
    m_uiElementSize = size;
    m_uiElementCount = count;
    m_pBuffer = buffer;
    SetFlags(static_cast<ElementFlags>(flags | static_cast<uint>(ElementFlags::ValueIsArray)));
}
}
namespace Data {
inline void ArrayVariant::Set(float value) {
    m_uiElementSize = 0;
    m_uiElementCount = 0;
    m_fValue = value;
}
}
namespace Data {
inline void ArrayVariant::Set(int64 value) {
    m_uiElementSize = 0;
    m_uiElementCount = static_cast<uint>(ElementFlags::ValueIsLong);
    m_ilValue = value;
}
}
namespace Data {
inline void ArrayVariant::Set(uint64 value) {
    m_uiElementSize = 0;
    m_uiElementCount = static_cast<uint>(ElementFlags::ValueIsLong);
    m_uilValue = value;
}
}
namespace Data {
inline ArrayVariant::operator int() const { return m_iValue; }
}
namespace Data {
inline ArrayVariant::operator unsigned int() const { return m_uiValue; }
}
namespace Data {
inline ArrayVariant::operator const char*() const { return m_pchBuffer; }
}

#include <cstring>

namespace Data {

// Linux XP2 RVA 0x2c729e0
template<class T>
TypedVariant::operator T*() {
    return GetAs<T>();
}

// Linux XP2 RVA 0x2c72af0
template<class T>
T* TypedVariant::GetAs() {
    return IsArray() ? static_cast<T*>(m_value.m_pBuffer) : nullptr;
}

// Linux XP2 RVA 0x2702d10
// Linux XP2 RVA 0x27ffcf0
// Linux XP2 RVA 0x281c730
// Linux XP2 RVA 0x28e3d30
// Linux XP2 RVA 0x28ec3c0
// Linux XP2 RVA 0x2b59630
// Linux XP2 RVA 0x2b59650
// Linux XP2 RVA 0x2c6a540
template<class T>
const T* TypedVariant::GetAs() const {
    return IsArray() ? static_cast<const T*>(m_value.m_pBuffer) : nullptr;
}

// Linux XP2 RVA 0x206f270
inline TypedVariant::operator unsigned int() const {
    if (!IsArray()) {
        if (m_type.GetType() == VariantValueType::dvt_Bool
            || m_type.GetType() == VariantValueType::dvt_char8
            || m_type.GetType() == VariantValueType::dvt_UInt32
            || m_type.GetType() == VariantValueType::dvt_Int32
            || m_type.GetType() == VariantValueType::dvt_UInt64
            || m_type.GetType() == VariantValueType::dvt_Int64)
            return m_value.m_uiValue;
    }
    return 0;
}

// Linux XP2 RVA 0x28e3e40
inline TypedVariant::operator const TypedVariantMap*() const {
    return m_type.GetType() == VariantValueType::dvt_TypedVariantMap
        ? m_value.m_pkTypedVariantMap : nullptr;
}

// Linux XP2 RVA 0x28e5dd0
inline TypedVariant::operator const TypedVariantVector*() const {
    return m_type.GetType() == VariantValueType::dvt_TypedVariantVector
        ? m_value.m_pkTypedVariantVector : nullptr;
}

// Linux XP2 RVA 0x206f150
inline const ArrayVariant& TypedVariant::GetValue() const { return m_value; }

// Linux XP2 RVA 0x29fc1b0
inline ArrayVariant::operator bool() const { return m_bValue; }

// Linux XP2 RVA 0x206f0d0
inline TypedVariant::operator int() const {
    if (!IsArray()) {
        if (m_type.GetType() == VariantValueType::dvt_Bool
            || m_type.GetType() == VariantValueType::dvt_char8
            || m_type.GetType() == VariantValueType::dvt_UInt32
            || m_type.GetType() == VariantValueType::dvt_Int32
            || m_type.GetType() == VariantValueType::dvt_UInt64
            || m_type.GetType() == VariantValueType::dvt_Int64)
            return m_value.m_iValue;
    }
    return 0;
}

inline TypedVariant::TypedVariant(bool value) {
    Set(value);
}
}
namespace Data {
inline void TypedVariant::Set(bool value) {
    m_type.m_type = VariantValueType::dvt_Bool;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(value);
}
}
namespace Data {
inline TypedVariant::TypedVariant(int32 value) {
    Set(value);
}
}
namespace Data {
inline void TypedVariant::Set(int32 value) {
    m_type.m_type = VariantValueType::dvt_Int32;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(value);
}
}
namespace Data {
inline TypedVariant::TypedVariant(uint32 value) {
    Set(value);
}
}
namespace Data {
inline void TypedVariant::Set(uint32 value) {
    m_type.m_type = VariantValueType::dvt_UInt32;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(value);
}
}
namespace Data {
inline VariantValueType TypedVariant::GetType() const { return m_type.GetType(); }
}
namespace Data {
inline uint TypedVariant::GetElementCount() const { return m_value.GetElementCount(); }
}
namespace Data {
inline uint TypedVariant::GetElementSize() const { return m_value.GetElementSize(); }
}
namespace Data {
inline void TypedVariant::Clear() {
    m_type.m_type = VariantValueType::dvt_None;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Clear();
}
}
namespace Data {
inline void TypedVariant::Set(float value) {
    m_type.m_type = VariantValueType::dvt_Float;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(value);
}
}
namespace Data {
inline void TypedVariant::Set(int64 value) {
    m_type.m_type = VariantValueType::dvt_Int64;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(value);
}
}
namespace Data {
inline void TypedVariant::Set(uint64 value) {
    m_type.m_type = VariantValueType::dvt_UInt64;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(value);
}
}
namespace Data {
inline void TypedVariant::Set(const char* value) {
    m_type.m_type = VariantValueType::dvt_char8;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(value, 0);
}
}
namespace Data {
inline bool TypedVariant::IsArray() const {
    return m_value.HasFlag(ArrayVariant::ElementFlags::ValueIsArray);
}
}
namespace Data {
inline TypedVariant::operator bool() const {
    if (!IsArray()) {
        if (m_type.GetType() == VariantValueType::dvt_Bool || m_type.GetType() == VariantValueType::dvt_char8)
            return m_value.m_bValue;
        else if (m_type.GetType() == VariantValueType::dvt_UInt32 || m_type.GetType() == VariantValueType::dvt_Int32)
            return m_value.m_iValue != 0;
        else if (m_type.GetType() == VariantValueType::dvt_UInt64 || m_type.GetType() == VariantValueType::dvt_Int64)
            return m_value.m_ilValue != 0;
    }
    return false;
}
}
namespace Data {
inline TypedVariant::operator float() const {
    if (!IsArray()) {
        if (m_type.GetType() == VariantValueType::dvt_Float)
            return m_value.m_fValue;
        else if (m_type.GetType() == VariantValueType::dvt_Bool || m_type.GetType() == VariantValueType::dvt_char8 || m_type.GetType() == VariantValueType::dvt_UInt32)
            return static_cast<float>(m_value.m_uiValue);
        else if (m_type.GetType() == VariantValueType::dvt_Int32)
            return static_cast<float>(m_value.m_iValue);
        else if (m_type.GetType() == VariantValueType::dvt_UInt64)
            return static_cast<float>(m_value.m_uilValue);
        else if (m_type.GetType() == VariantValueType::dvt_Int64)
            return static_cast<float>(m_value.m_ilValue);
    }
    return 0.0f;
}
}
namespace Data {
inline TypedVariant::operator const char*() const {
    if (IsArray() && m_type.GetType() == VariantValueType::dvt_char8) {
        return m_value.m_pchBuffer;
    }
    return nullptr;
}
}
namespace Data {
inline TypedVariant::operator TypedVariantMap*() {
    return m_type.GetType() == VariantValueType::dvt_TypedVariantMap
        ? m_value.m_pkTypedVariantMap : nullptr;
}
}
namespace Data {
inline TypedVariant::operator const char16*() const {
    if (IsArray() && m_type.GetType() == VariantValueType::dvt_char16) {
        return m_value.m_pch16Buffer;
    }
    return nullptr;
}
}
namespace Data {
inline TypedVariant::operator TypedVariantVectorMap*() {
    return m_type.GetType() == VariantValueType::dvt_TypedVariantVectorMap
        ? m_value.m_pkTypedVariantVectorMap : nullptr;
}
}
namespace Data {
inline TypedVariant::operator const TypedVariantVectorMap*() const {
    return m_type.GetType() == VariantValueType::dvt_TypedVariantVectorMap
        ? m_value.m_pkTypedVariantVectorMap : nullptr;
}
}
namespace Data {
inline TypedVariant::operator uint64() const {
    if (!IsArray()) {
        if (m_type.GetType() == VariantValueType::dvt_UInt64 || m_type.GetType() == VariantValueType::dvt_Int64)
            return m_value.m_uilValue;
        else if (m_type.GetType() == VariantValueType::dvt_Bool || m_type.GetType() == VariantValueType::dvt_char8 || m_type.GetType() == VariantValueType::dvt_UInt32 || m_type.GetType() == VariantValueType::dvt_Int32)
            return m_value.m_uiValue;
    }
    return 0;
}
}
namespace Data {
inline TypedVariant::operator int64() const {
    if (!IsArray()) {
        if (m_type.GetType() == VariantValueType::dvt_UInt64 || m_type.GetType() == VariantValueType::dvt_Int64)
            return m_value.m_ilValue;
        else if (m_type.GetType() == VariantValueType::dvt_Bool || m_type.GetType() == VariantValueType::dvt_char8 || m_type.GetType() == VariantValueType::dvt_UInt32 || m_type.GetType() == VariantValueType::dvt_Int32)
            return m_value.m_iValue;
    }
    return 0;
}
}

namespace Data {

// Linux XP2 RVA 0x2c4f1c0
inline TypedVariant::operator TypedVariantVector*() {
    return m_type.GetType() == VariantValueType::dvt_TypedVariantVector
        ? m_value.m_pkTypedVariantVector : nullptr;
}

// Linux XP2 RVA 0x27bde40
inline TypedVariantManager* TypedVariantKeyedContainer::GetManager() {
    return static_cast<TypedVariantManager*>(manager);
}

// Linux XP2 RVA 0x24233a0
// Linux XP2 RVA 0x24233d0
// Linux XP2 RVA 0x28698c0
// Linux XP2 RVA 0x28698f0
// Linux XP2 RVA 0x28e3c40
// Linux XP2 RVA 0x28e3c90
template<class T>
TypedVariant* TypedVariantMap::SetVariant(unsigned key, const T& value,
                                         VariantValueType type, unsigned flags) {
    return SetVariant(key, type, &value, sizeof(T), 1, flags);
}

// Linux XP2 RVA 0x2869920
// Linux XP2 RVA 0x2d818b0
template<class T>
TypedVariant* TypedVariantMap::SetVariant(unsigned key, const T* values, unsigned count,
                                         VariantValueType type, unsigned flags) {
    return SetVariant(key, type, values, sizeof(T), count, flags);
}

} // namespace Data

#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantKeyPairArray.hpp"
#include "Reconstruction/inc/Data/VariantManager.hpp"
#include "CivTech/Libs/Platform/Common/Platform_String.h"

namespace Data {

// Linux XP2 RVA 0x28ec3e0
template<unsigned Size, unsigned MaxNameSize>
VariantKeyPairArray<Size, MaxNameSize>::VariantKeyPairArray(uint count, const char* baseKey) {
    for (unsigned index = 0; index < count && index < Size; ++index) {
        Platform::snprintf(m_keys[index].m_szKeyName, MaxNameSize, "%s%d", baseKey, index);
        m_keys[index].m_key = VariantManager::DefaultKeyCreator(m_keys[index].m_szKeyName);
    }
}

} // namespace Data

#include "CivTech/Libs/DataVariant/Data_Variant.parts/Variant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantModifierType.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValueType.hpp"

namespace Data {

using Flags = ArrayVariant::ElementFlags;

// Linux Civ6 VA 0x396b090
inline VariantType::VariantType(VariantValueType type, VariantModifierType modifiers)
    : m_type(type), m_modifiers(modifiers) {}

// Linux Civ6 VA 0x3962330
inline VariantModifierType VariantType::GetModifiers() const { return m_modifiers; }

// Linux Civ6 VA 0x395e170
inline void VariantType::Clear() {
    m_type = VariantValueType::dvt_None;
    m_modifiers = VariantModifierType::dvt_NoModifiers;
}

// Linux Civ6 VA 0x395e1d0
inline void ArrayVariant::Set(TypedVariantMap* map, uint flags) {
    m_uiElementSize = 0;
    m_uiElementCount = 0;
    m_pkTypedVariantMap = map;
    if (map) SetFlags(static_cast<Flags>(flags | static_cast<uint>(Flags::IsChildTypedVariantMap)));
}

// Linux Civ6 VA 0x395e1f0
inline void ArrayVariant::Set(TypedVariantVector* vector, uint flags) {
    m_uiElementSize = 0;
    m_uiElementCount = 0;
    m_pkTypedVariantVector = vector;
    if (vector) SetFlags(static_cast<Flags>(flags | static_cast<uint>(Flags::IsChildTypedVariantVector)));
}

// Linux Civ6 VA 0x395e210
inline void ArrayVariant::Set(TypedVariantVectorMap* map, uint flags) {
    m_uiElementSize = 0;
    m_uiElementCount = 0;
    m_pkTypedVariantVectorMap = map;
    if (map) SetFlags(static_cast<Flags>(flags | static_cast<uint>(Flags::IsChildTypedVariantVectorMap)));
}

// Linux Civ6 VA 0x395ee70
inline void ArrayVariant::Set(VariantMap* map, uint flags) {
    m_uiElementSize = 0;
    m_uiElementCount = 0;
    m_pkVariantMap = map;
    if (map) SetFlags(static_cast<Flags>(flags | static_cast<uint>(Flags::IsChildVariantMap)));
}

// Linux Civ6 VA 0x395ee90
inline void ArrayVariant::Set(VariantVector* vector, uint flags) {
    m_uiElementSize = 0;
    m_uiElementCount = 0;
    m_pkVariantVector = vector;
    if (vector) SetFlags(static_cast<Flags>(flags | static_cast<uint>(Flags::IsChildVariantVector)));
}

// Linux Civ6 VA 0x395e180
inline void TypedVariant::SetType(VariantValueType type) { m_type.m_type = type; }

// Linux Civ6 VA 0x395e190
inline void TypedVariant::Set(TypedVariantMap* map, uint flags) {
    m_type.m_type = VariantValueType::dvt_TypedVariantMap;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(map, flags);
}

// Linux Civ6 VA 0x395e1b0
inline void TypedVariant::Set(TypedVariantVector* vector, uint flags) {
    m_type.m_type = VariantValueType::dvt_TypedVariantVector;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(vector, flags);
}

// Linux Civ6 VA 0x395e1c0
inline void TypedVariant::Set(TypedVariantVectorMap* map, uint flags) {
    m_type.m_type = VariantValueType::dvt_TypedVariantVectorMap;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(map, flags);
}

// Linux Civ6 VA 0x395ecb0
inline void TypedVariant::Set(VariantMap* map, uint flags) {
    m_type.m_type = VariantValueType::dvt_VariantMap;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(map, flags);
}

// Linux Civ6 VA 0x31f8930
inline TypedVariant::TypedVariant(float value) { Set(value); }

// Linux Civ6 VA 0x3962250
inline TypedVariant::TypedVariant(int64 value) { Set(value); }

// Linux Civ6 VA 0x3962290
inline TypedVariant::TypedVariant(uint64 value) { Set(value); }

// Linux Civ6 VA 0x3964ae0
inline TypedVariant::TypedVariant(TypedVariantVectorMap* map, uint flags) {
    m_type.m_type = VariantValueType::dvt_TypedVariantVectorMap;
    m_value.Set(map, flags);
}

// Linux Civ6 VA 0x396a6e0
inline Variant::Variant() : m_uiValue(0) {}

// Linux Civ6 VA 0x396aaf0
inline Variant::Variant(bool value) : m_bValue(value) {}

// Linux Civ6 VA 0x396ab10
inline Variant::Variant(int32 value) : m_iValue(value) {}

// Linux Civ6 VA 0x396ab20
inline Variant::Variant(uint32 value) : m_uiValue(value) {}

// Linux Civ6 VA 0x396ab30
inline Variant::Variant(float value) : m_fValue(value) {}

// Linux Civ6 VA 0x39624b0
template<>
inline void* const* TypedVariant::GetAs<void*>() const {
    return IsArray() ? static_cast<void* const*>(m_value.m_pBuffer) : nullptr;
}

} // namespace Data

#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantContainerTypes.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

namespace Data {
inline TypedVariantMap::const_iterator TypedVariantMap::Begin() const { return variants.begin(); }
}
namespace Data {
inline TypedVariantMap::const_iterator TypedVariantMap::End() const { return variants.end(); }
}
namespace Data {
inline TypedVariantMap::const_iterator TypedVariantMap::begin() const { return variants.begin(); }
}
namespace Data {
inline TypedVariantMap::const_iterator TypedVariantMap::end() const { return variants.end(); }
}

namespace Data {

// Linux XP2 RVA 0x28ec3a0
template<unsigned Size, unsigned MaxNameSize>
auto VariantKeyPairArray<Size, MaxNameSize>::operator[](uint index) const -> const KeyPair& {
    return m_keys[index];
}

// Linux XP2 RVA 0x28ec3b0
template<unsigned KeyNameSize>
VariantKey VariantKeyPair<KeyNameSize>::GetKey() const { return m_key; }

// Linux XP2 RVA 0x27754c0
inline unsigned int TypedVariantMap::GetSize() const { return variants.size(); }

// Linux XP2 RVA 0x2d4cf60
inline void ArrayVariant::Set(const char* value, uint flags) {
    if (HasFlag(ElementFlags::OwnsMemory) || !value || !*value) return;
    const uint count = static_cast<uint>(String::SafeLength(value)) + 1;
    void* buffer = Platform::Malloc(count, C6_SRC_DATA_VARIANT("Data_Variant.h"),
                                    392, 1, 0);
    if (!buffer) return;
    Set(sizeof(char), count, buffer, flags | static_cast<uint>(ElementFlags::OwnsMemory));
    Platform::memcpy(m_pBuffer, value, count);
}

} // namespace Data

#ifdef _MSC_VER
namespace Data {

// Linux Civ6 VA 0x395e100
inline TypedVariant::TypedVariant(const TypedVariant& source) {
    m_type = source.m_type;
    m_value = source.m_value;
}

// Linux Civ6 VA 0x395e130
inline TypedVariant::TypedVariant(TypedVariant&& source) {
    m_type = source.m_type;
    m_value = source.m_value;
    source.Clear();
}

// Linux Civ6 VA 0x395eeb0
inline TypedVariant::TypedVariant(TypedVariantMap* map, uint flags) {
    m_type.m_type = VariantValueType::dvt_TypedVariantMap;
    m_value.Set(map, flags);
}

// Linux Civ6 VA 0x395eef0
inline TypedVariant::TypedVariant(VariantMap* map, uint flags) {
    m_type.m_type = VariantValueType::dvt_VariantMap;
    m_value.Set(map, flags);
}

// Linux Civ6 VA 0x395ef30
inline TypedVariant::TypedVariant(TypedVariantVector* vector, uint flags) {
    m_type.m_type = VariantValueType::dvt_TypedVariantVector;
    m_value.Set(vector, flags);
}

} // namespace Data
#endif

namespace Data {

// Linux XP2 RVA 0x2724960
inline ArrayVariant::operator float() const { return m_fValue; }

// Linux Civ6 VA 0x396ade0
inline ArrayVariant::ArrayVariant(VariantMap* map, uint flags) { Set(map, flags); }

// Linux Civ6 VA 0x396aec0
inline ArrayVariant::ArrayVariant(VariantVector* vector, uint flags) { Set(vector, flags); }

} // namespace Data

#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantContainerTypes.hpp"
#include "Reconstruction/inc/Data/VariantContainer.hpp"

namespace Data {

class TypedVariantSingle : public VariantContainer {
public:
    TypedVariantSingle();
    ~TypedVariantSingle() override;
    VariantContainerTypes GetType() const override;
    void SetManager(VariantManager*) override;
    TypedVariant* SetVariant(const TypedVariant&);
    const TypedVariant& GetVariant() const { return value; }

private:
    TypedVariant value;
};

C6_ASSERT(sizeof(TypedVariantSingle) == 0x40);

} // namespace Data
