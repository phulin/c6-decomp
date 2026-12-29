#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace Data { class TypedVariantKeyedContainer; }
namespace Data { class TypedVariantManager; }
namespace Data { class TypedVariantMap; }
namespace Data { class TypedVariantVector; }
namespace Data { class TypedVariantVectorMap; }
namespace Data { class VariantContainer; }
namespace Data { class VariantManager; }
namespace Data { class VariantMap; }
namespace Data { class VariantVector; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantModifierType.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantSerializationOptions.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantType.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValueType.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/char16.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int64.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace Data {

class TypedVariant {
    friend class TypedVariantManager;
    friend class TypedVariantMap;
    friend class TypedVariantVectorMap;
    ::Data::VariantType m_type;
    ::Data::ArrayVariant m_value;
public:
    // XP2 declaration 0x2429580
    TypedVariant() = default;
    ~TypedVariant();
    // XP2 declaration 0x2d40340
    TypedVariant(bool bValue);
    // XP2 declaration 0x206f170
    TypedVariant(int32 iValue);
    // XP2 declaration 0x2c6dac0
    TypedVariant(uint32 uiValue);
    TypedVariant(int64);
    TypedVariant(uint64);
    TypedVariant(float);
    TypedVariant(::Data::TypedVariantMap *, uint);
    TypedVariant(::Data::VariantMap *, uint);
    TypedVariant(::Data::TypedVariantVector *, uint);
    TypedVariant(::Data::TypedVariantVectorMap *, uint);
    TypedVariant(const ::Data::TypedVariant &);
    TypedVariant(::Data::TypedVariant &&);
    void SetType(::Data::VariantValueType);
    // XP2 declaration 0x2724950
    ::Data::VariantValueType GetType() const;
    ::Data::VariantModifierType GetModifiers() const;
    // XP2 declaration 0x206fd10
    bool IsArray() const;
    // XP2 declaration 0x2b59620
    uint GetElementSize() const;
    // XP2 declaration 0x2702d30
    uint GetElementCount() const;
    // XP2 declaration 0x206f150
    const ::Data::ArrayVariant & GetValue() const;
    // XP2 declaration 0x2d40370
    void Set(bool bValue);
    // XP2 declaration 0x206fd60
    void Set(int iValue);
    // XP2 declaration 0x28ec590
    void Set(uint uiValue);
    // XP2 declaration 0x2d4cee0
    void Set(int64 iValue);
    // XP2 declaration 0x2d4cef0
    void Set(uint64 uiValue);
    // XP2 declaration 0x28ec5a0
    void Set(float fValue);
    // XP2 declaration 0x2d4cf00
    void Set(const char * szValue);
    void Set(bool *, uint, uint);
    void Set(int *, uint, uint);
    void Set(uint *, uint, uint);
    void Set(float *, uint, uint);
    void Set(::Data::VariantValueType, uint, uint, void *, uint);
    void Set(::Data::VariantMap *, uint);
    void Set(::Data::VariantVector *, uint);
    void Set(::Data::TypedVariantMap *, uint);
    void Set(::Data::TypedVariantVectorMap *, uint);
    void Set(::Data::TypedVariantVector *, uint);
    // XP2 declaration 0x24295b0
    void Clear();
    AutoVariableString toString() const;
    // XP2 declaration 0x263d350
    operator bool() const;
    operator char() const;
    // XP2 declaration 0x206f0d0
    operator int() const;
    // XP2 declaration 0x206f270
    operator unsigned int() const;
    // XP2 declaration 0x2d67060
    operator int64() const;
    // XP2 declaration 0x2bd0c90
    operator uint64() const;
    // XP2 declaration 0x265b060
    operator float() const;
    operator double() const;
    // XP2 declaration 0x26adbe0
    operator const char *() const;
    // XP2 declaration 0x28eab10
    operator const char16 *() const;
    operator const ::Data::TypedVariantKeyedContainer *() const;
    operator ::Data::TypedVariantKeyedContainer *();
    operator const ::Data::VariantContainer *() const;
    operator ::Data::VariantContainer *();
    // XP2 declaration 0x28e3e40
    operator const ::Data::TypedVariantMap *() const;
    // XP2 declaration 0x28e5d10
    operator ::Data::TypedVariantMap *();
    // XP2 declaration 0x2911060
    operator const ::Data::TypedVariantVectorMap *() const;
    // XP2 declaration 0x2911040
    operator ::Data::TypedVariantVectorMap *();
    operator const ::Data::VariantMap *() const;
    operator ::Data::VariantMap *();
    // XP2 declaration 0x28e5dd0
    operator const ::Data::TypedVariantVector *() const;
    // XP2 declaration 0x2c4f1c0
    operator ::Data::TypedVariantVector *();
    // XP2 declaration 0x2c729e0
    template<class MethodT0>
    operator MethodT0 *();
    void SetReferencedString(const char *);
    void SetReferencedString(const char16 *);
    void DestroySelf(::Data::VariantManager *);
    void Copy(const ::Data::TypedVariant &, ::Data::TypedVariantManager *);
    void Unserialize(::Serialization::IStream &, ::Data::TypedVariantManager *);
    void Serialize(::Serialization::OStream &, ::Data::VariantSerializationOptions) const;
    ::Data::TypedVariant & operator=(::Data::TypedVariant &&);
    ::Data::TypedVariant & operator=(const ::Data::TypedVariant &);
    // XP2 declaration 0x2702d10
    // XP2 declaration 0x27ffcf0
    // XP2 declaration 0x281c730
    // XP2 declaration 0x28e3d30
    // XP2 declaration 0x28ec3c0
    // XP2 declaration 0x2b59630
    // XP2 declaration 0x2b59650
    // XP2 declaration 0x2c6a540
    template<class MethodT0>
    const MethodT0 * GetAs() const;
    // XP2 declaration 0x2c72af0
    template<class MethodT0>
    MethodT0 * GetAs();
};

} // namespace Data
