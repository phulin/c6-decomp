#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace Data { class TypedVariantMap; }
namespace Data { class TypedVariantVector; }
namespace Data { class TypedVariantVectorMap; }
namespace Data { struct Variant; }
namespace Data { class VariantContainer; }
namespace Data { class VariantManager; }
namespace Data { class VariantMap; }
namespace Data { class VariantVector; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantKey.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantSerializationOptions.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValueType.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/char16.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int64.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace Data {

struct ArrayVariant {
    enum class ElementFlags : uint { NumFlagBits = 8, FlagBitsShift = 24, ElementMask = 16777215, FlagsMask = static_cast<uint>(-16777216), OwnsMemory = 16777216, IsChildVariantMap = 33554432, IsChildTypedVariantMap = 67108864, IsChildVariantVector = 134217728, IsChildTypedVariantVector = 268435456, ValueIsArray = 536870912, IsChildTypedVariantVectorMap = 1073741824, ValueIsLong = static_cast<uint>(-2147483648), };
    union {
        bool m_bValue;
        int32 m_iValue;
        uint32 m_uiValue;
        float m_fValue;
        int64 m_ilValue;
        uint64 m_uilValue;
        void * m_pBuffer;
        char * m_pchBuffer;
        char16 * m_pch16Buffer;
        ::Data::Variant * m_pkVariantBuffer;
        ::Data::VariantMap * m_pkVariantMap;
        ::Data::TypedVariantMap * m_pkTypedVariantMap;
        ::Data::VariantVector * m_pkVariantVector;
        ::Data::TypedVariantVector * m_pkTypedVariantVector;
        ::Data::TypedVariantVectorMap * m_pkTypedVariantVectorMap;
    };
protected:
    uint m_uiElementSize;
    uint m_uiElementCount;
public:
    // XP2 declaration 0x206fd50
    ArrayVariant();
    ArrayVariant(uint, uint, void *, uint);
    ArrayVariant(::Data::VariantMap *, uint);
    ArrayVariant(::Data::VariantVector *, uint);
    ArrayVariant(::Data::TypedVariantMap *, uint);
    // XP2 declaration 0x2b59b70
    uint GetElementSize() const;
    // XP2 declaration 0x2702f20
    uint GetElementCount() const;
    // XP2 declaration 0x206fd30
    bool HasFlag(::Data::ArrayVariant::ElementFlags eFlags) const;
    // XP2 declaration 0x2d4d020
    void SetFlags(::Data::ArrayVariant::ElementFlags eFlags);
    void ClearFlags(::Data::ArrayVariant::ElementFlags);
    // XP2 declaration 0x2d4d000
    void Set(uint uiElementSize, uint uiElementCount, void * pSourceBuffer, uint uiFlags);
    void Set(::Data::VariantMap *, uint);
    void Set(::Data::VariantVector *, uint);
    void Set(::Data::TypedVariantMap *, uint);
    void Set(::Data::TypedVariantVector *, uint);
    void Set(::Data::TypedVariantVectorMap *, uint);
    // XP2 declaration 0x2d40380
    void Set(bool bValue);
    // XP2 declaration 0x206fd70
    void Set(int iValue);
    // XP2 declaration 0x28ec5b0
    void Set(uint uiValue);
    // XP2 declaration 0x2d4cf20
    void Set(int64 iValue);
    // XP2 declaration 0x2d4cf40
    void Set(uint64 uiValue);
    // XP2 declaration 0x28ec5c0
    void Set(float fValue);
    // XP2 declaration 0x2d4cf60
    void Set(const char * szValue, uint uiFlags);
    // XP2 declaration 0x29fc1b0
    operator bool() const;
    operator char() const;
    // XP2 declaration 0x2724920
    operator int() const;
    // XP2 declaration 0x206f160
    operator unsigned int() const;
    operator int64() const;
    operator uint64() const;
    // XP2 declaration 0x2724960
    operator float() const;
    operator double() const;
    // XP2 declaration 0x27249d0
    operator const char *() const;
    operator const char16 *() const;
    operator const ::Data::VariantContainer *() const;
    operator ::Data::VariantContainer *();
    AutoVariableString DebugPrint(::Data::VariantValueType) const;
    int DebugPrint(char *, size_t, const ::Data::VariantKey *, ::Data::VariantManager *) const;
    // XP2 declaration 0x243c600
    void Clear();
    void Unserialize(::Serialization::IStream &, ::Data::VariantManager *);
    void Serialize(::Serialization::OStream &, ::Data::VariantSerializationOptions) const;
protected:
    AutoVariableString DebugPrintElement(::Data::VariantValueType, void *) const;
    AutoVariableString DebugPrintArray(::Data::VariantValueType) const;
    int DebugPrintBoolArray(char *, size_t, const char *) const;
    int DebugPrintInt32Array(char *, size_t, const char *) const;
    int DebugPrintUInt32Array(char *, size_t, const char *) const;
    int DebugPrintFloatArray(char *, size_t, const char *) const;
    int DebugPrintChar8Array(char *, size_t, const char *) const;
    int DebugPrintChar16Array(char *, size_t, const char *) const;
    int DebugPrintGUIDArray(char *, size_t, const char *) const;
public:
    // XP2 declaration 0x2724970
    // XP2 declaration 0x2724980
    // XP2 declaration 0x27249a0
    // XP2 declaration 0x27249b0
    // XP2 declaration 0x27249c0
    template<class MethodT0>
    MethodT0 * GetAs() const;
};

} // namespace Data
