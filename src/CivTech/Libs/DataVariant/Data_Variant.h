#pragma once

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace Data {

using VariantKey = uint;

enum class VariantValueType : short { dvt_None = 0, dvt_Bool = 1, dvt_Int32 = 2, dvt_UInt32 = 3, dvt_Float = 4, dvt_char8 = 5, dvt_char16 = 6, dvt_GUID = 7, dvt_VariantMap = 8, dvt_VariantVector = 9, dvt_TypedVariantMap = 10, dvt_TypedVariantVector = 11, dvt_Coord2DInt16 = 12, dvt_Coord2DInt32 = 13, dvt_Coord2DFloat = 14, dvt_Coord3DInt16 = 15, dvt_Coord3DInt32 = 16, dvt_Coord3DFloat = 17, dvt_PairInt16 = 18, dvt_PairInt32 = 19, dvt_Int64 = 20, dvt_UInt64 = 21, dvt_TypedVariantVectorMap = 22, dvt_DDSImage = 23, dvt_ZLibDDSImage = 24, dvt_MaxBaseTypes = 25, dvt_UserType = 1024, };

enum class VariantModifierType : short { dvt_NoModifiers = 0, dvt_Array = 1, };

struct VariantType {
    ::Data::VariantValueType m_type;
    ::Data::VariantModifierType m_modifiers;
    // XP2 declaration 0x206fd40
    VariantType();
    VariantType(::Data::VariantValueType, ::Data::VariantModifierType);
    // XP2 declaration 0x206fd20
    ::Data::VariantValueType GetType() const;
    ::Data::VariantModifierType GetModifiers() const;
    void Clear();
};

} // namespace Data

namespace Data {

struct Variant {
    union {
        bool m_bValue;
        int32 m_iValue;
        uint32 m_uiValue;
        float m_fValue;
    };
    Variant(bool);
    Variant(int32);
    Variant(uint32);
    Variant(float);
    Variant();
};

enum class VariantContainerTypes : int { VARIANT_MAP = 0, VARIANT_VECTOR = 1, TYPED_VARIANT_MAP = 2, TYPED_VARIANT_VECTOR_MAP = 3, TYPED_VARIANT_VECTOR = 4, TYPED_VARIANT_SINGLE = 5, };

enum class VariantSerializationOptions : uint { NoOptions = 0, SaveKeyNamesIndividually = 1, SaveKeyNamesDictionary = 2, SaveKeyNames = 1, };

} // namespace Data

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

namespace Data {

Serialization::IStream& operator>>(Serialization::IStream&, TypedVariantMap&);
Serialization::OStream& operator<<(Serialization::OStream&, const TypedVariantMap&);
Serialization::IStream& operator>>(Serialization::IStream&, VariantMap&);
Serialization::OStream& operator<<(Serialization::OStream&, const VariantMap&);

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

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include <EASTL/map.h>

namespace Data {

struct ArrayVariant;

// Civ6 VA 0x395ec20 constructs the two EASTL maps and palette at
// +0x08, +0x38 and +0x68. VA 0x396a0b0 destroys them in reverse.
// Names and access are inferred. The virtual order follows 0x53b3d00.
// The three buffer operations return success in AL at 0x396a3ae,
// 0x396a479 and 0x396a4bf. Nonvirtual declarations are partial.
class VariantManager {
public:
    VariantManager() = default;
    virtual ~VariantManager();
    virtual VariantKey CreateKey(const char*) const;
    virtual bool CreateArrayBuffer(unsigned int, unsigned int, ArrayVariant*);
    virtual bool ResizeArrayBuffer(unsigned int, unsigned int, ArrayVariant*);
    virtual bool FreeArrayBuffer(ArrayVariant*);

    static VariantKey DefaultKeyCreator(const char*);
    static void RegisterDefaultKeyCreator(VariantKey (*)(const char*));
    VariantKey RegisterKey(const char*);
    VariantKey RegisterKey(const char*, VariantValueType, VariantModifierType);
    void RegisterKey(VariantKey, VariantValueType, VariantModifierType);
    void RegisterKey(VariantKey, const char*, VariantValueType, VariantModifierType);
    bool FindKey(VariantKey, const VariantType**, const char**) const;
    void Clear();

private:
    eastl::map<unsigned int, VariantType> types;
    eastl::map<unsigned int, char*> names;
    String::PaletteAllocator<16384, Platform::StaticHeapAllocator<5, 0>> allocator;
};

C6_ASSERT(sizeof(VariantManager) == 0x80);

class TypedVariant;
class VariantContainer;
enum class VariantContainerTypes : int;
enum class VariantValueType : short;

// Civ6 VA 0x395e230 constructs VariantManager and replaces its vptr.
// Vtable 0x53b3618 inherits the buffer and key methods unchanged.
// XP2 Configuration::Game::Instance stores the next field at 0x80.
// Civ6 0x395ec10 returns the static manager address. XP2 0x2a459a0
// takes its address, while 0x290e440 and 0x2c73ed0 return the reference.
class TypedVariantManager : public VariantManager {
public:
    TypedVariantManager();
    // XP2 0x28e4460 and 0x28e46d0 destroy only the base subobject.
    ~TypedVariantManager() override = default;
    static TypedVariantManager& GetDefault();
    // Civ6 0x395ec00 forwards to TypedVariant::DestroySelf(this).
    void DestroyVariant(TypedVariant&);

    // Civ6 0x395e390 and 0x395ebd0 return the address of the destination.
    // The scalar overloads forward that result. Reference spelling inferred.
    TypedVariant& CreateVariant(TypedVariant&, const bool*, unsigned int);
    TypedVariant& CreateVariant(TypedVariant&, const int*, unsigned int);
    TypedVariant& CreateVariant(TypedVariant&, const unsigned int*, unsigned int);
    TypedVariant& CreateVariant(TypedVariant&, const std::int64_t*, unsigned int);
    TypedVariant& CreateVariant(TypedVariant&, const std::uint64_t*, unsigned int);
    TypedVariant& CreateVariant(TypedVariant&, const float*, unsigned int);
    TypedVariant& CreateVariant(TypedVariant&, VariantValueType, const void*, unsigned int, unsigned int, unsigned int);
    TypedVariant& CreateVariant(TypedVariant&, const TypedVariant&);
    TypedVariant& CreateVariant(TypedVariant&, const char*);
    // Civ6 0x395e680. XP2 0x23ae35b uses the returned variant directly.
    TypedVariant& CreateVariantContainer(TypedVariant&, VariantContainerTypes);
    VariantContainer* CreateVariantContainer(VariantContainerTypes);
    TypedVariantKeyedContainer* CreateKeyedTypedVariantContainer(VariantContainerTypes);
    TypedVariant& CreateVariantMap(TypedVariant&);
    // Civ6 0x395e720 and 0x395e7c0 likewise return the destination.
    TypedVariant& CreateVariantVector(TypedVariant&);
    TypedVariant& CreateVariantVectorMap(TypedVariant&);
};

C6_ASSERT(sizeof(TypedVariantManager) == 0x80);

} // namespace Data

#include <memory>

namespace Types {
template<class K, class V, unsigned N, unsigned Growth, unsigned Flags, template<int, int> class Allocator>
class ArrayMap;
}

namespace Data {

class VariantChangedSignal;
class VariantManager;
class TypedVariant;
struct Variant;
enum class VariantContainerTypes : int;

// Civ6 vtable VA 0x53b3d40. Manager return types inferred.
class VariantContainer {
public:
    VariantContainer();
    virtual ~VariantContainer();
    virtual VariantContainerTypes GetType() const = 0;
    virtual void SetManager(VariantManager*) = 0;
    virtual VariantManager* GetManager();
    virtual const VariantManager* GetManager() const;
    virtual VariantManager* EditManager() const;
    virtual void SignalKeyValueChanged(unsigned int, const TypedVariant*);
    virtual void SignalKeyValueChanged(unsigned int, const Variant*);
    virtual void BeginChanges();
    virtual void EndChanges();
    virtual bool SetChangedSignalState(bool);
    void SetChangedSignalHandler(std::shared_ptr<VariantChangedSignal>);

protected:
    // Civ6 VA 0x3968b60 substitutes the default manager for a null one.
    // Derived constructors and SetManager overrides call it directly.
    void SetManager_Base(VariantManager*);

    // Civ6 VA 0x39686c0 clears these fields. SignalKeyValueChanged at
    // 0x396a500 forwards to the parent via slot 7 if no signal exists.
    // 0x39686e0 destroys the shared_ptr. TypedVariantVector::Clear at
    // 0x3963e50 reads the manager directly. Field names and access are inferred.
    VariantContainer* parent;
    std::shared_ptr<VariantChangedSignal> changed;
    // XP2 0x27bde40 reads the manager directly from the keyed container.
    friend class TypedVariantKeyedContainer;
    VariantManager* manager;
};

C6_ASSERT(sizeof(VariantContainer) == 0x28);

} // namespace Data

#include <EASTL/map.h>

namespace Serialization { class OStream; }

namespace Data {

// Civ6 VA 0x3968610 calls the exact map constructors at 0x396a720
// and 0x396a730. Member names and access are inferred.
class VariantMap : public VariantContainer {
public:
    VariantMap();
    VariantMap(VariantManager*);
    ~VariantMap() override;
    AutoVariableString toString() const;
    void Clear(::Types::ArrayMap<unsigned, bool, 128, 1, 0, Platform::StaticHeapAllocator>* filter);
    void Copy(const VariantMap& source,
              ::Types::ArrayMap<unsigned, bool, 128, 1, 0, Platform::StaticHeapAllocator>* filter);
    // XP2 declaration 0x26932d0
    VariantMap& operator=(const VariantMap&);
    VariantContainerTypes GetType() const override;
    void SetManager(VariantManager*) override;
    const Variant* FindVariant(unsigned int) const;
    Variant* FindVariant(unsigned int);
    const ArrayVariant* FindArrayVariant(unsigned int) const;
    ArrayVariant* FindArrayVariant(unsigned int);
    // Civ6 0x3968d20 and 0x3968d80 return a shared empty value for a missing key.
    const Variant& GetVariant(unsigned int) const;
    const ArrayVariant& GetArrayVariant(unsigned int) const;
    // Civ6 0x3968de0 to 0x3969410 return the stored value.
    Variant* SetVariant(unsigned int, bool);
    Variant* SetVariant(unsigned int, int);
    Variant* SetVariant(unsigned int, unsigned int);
    Variant* SetVariant(unsigned int, float);
    Variant* SetVariant(unsigned int, const Variant&);
    ArrayVariant* SetVariant(unsigned int, const char*);
    ArrayVariant* SetVariant(unsigned int, const char16_t*);
    ArrayVariant* SetVariant(unsigned int, const void*, unsigned int, unsigned int);
    ArrayVariant* SetVariant(unsigned int, const ArrayVariant&);
    bool RemoveVariant(unsigned int);

    // Civ6 0x3967ec0 iterates both maps.
    friend ::Serialization::OStream& operator<<(::Serialization::OStream&, const VariantMap&);

private:
    eastl::map<unsigned int, Variant> scalars;       // 0x28
    eastl::map<unsigned int, ArrayVariant> arrays;   // 0x58
};

C6_ASSERT(sizeof(VariantMap) == 0x88);

inline VariantMap& VariantMap::operator=(const VariantMap& source) {
    Copy(source, nullptr);
    return *this;
}
}

#include <EASTL/vector.h>

namespace Data {

// Civ6 VA 0x3969e30 constructs the container and the vector at +0x28.
// Vtable 0x53b3c90. Member name and access are inferred.
class VariantVector : public VariantContainer {
public:
    VariantVector();
    ~VariantVector() override;
    VariantContainerTypes GetType() const override;
    void SetManager(VariantManager*) override;
    Variant* AddVariant(bool);
    Variant* AddVariant(int);
    Variant* AddVariant(unsigned int);
    Variant* AddVariant(float);
    Variant* AddVariant(unsigned int, const Variant&);
    Variant* GetVariant(unsigned int);
    bool RemoveVariant(Variant*);
    bool RemoveVariant(unsigned int);
    void Clear();
    void Copy(const VariantVector&);

private:
    eastl::vector<Variant> entries;
};

C6_ASSERT(sizeof(VariantVector) == 0x48);

} // namespace Data

namespace Serialization { class IStream; class OStream; }

namespace Data {

class TypedVariantMap;
class TypedVariantVector;
class TypedVariantVectorMap;
class VariantMap;
enum class VariantValueType : short;

// Civ6 VA 0x3961fd0 constructs VariantContainer and installs a new
// vptr. Both map constructors start their storage at 0x28.
// Virtual order from 0x53b3ec0 and the concrete tables at 0x53b3680
// and 0x53b39e0. Return types without XP2 DIEs are inferred.
// KeyFilter names the exact template type in the host symbols.
class TypedVariantKeyedContainer : public VariantContainer {
public:
    TypedVariantKeyedContainer();
    ~TypedVariantKeyedContainer() override;
    // XP2 declaration 0x27bde40
    TypedVariantManager* GetManager() override;
    const TypedVariantManager* GetManager() const override;
    TypedVariantManager* EditManager() const override;
    virtual const TypedVariant* FindVariant(unsigned int) const = 0;
    virtual TypedVariant* FindVariant(unsigned int) = 0;
    virtual const TypedVariant& GetVariant(unsigned int) const = 0;
    virtual const TypedVariant* GetVariantAtIndex(unsigned int, unsigned int*) const = 0;
    virtual TypedVariant* GetVariantAtIndex(unsigned int, unsigned int*) = 0;
    virtual TypedVariant* SetVariant(unsigned int, bool) = 0;
    virtual TypedVariant* SetVariant(unsigned int, int) = 0;
    virtual TypedVariant* SetVariant(unsigned int, unsigned int) = 0;
    virtual TypedVariant* SetVariant(unsigned int, float) = 0;
    virtual TypedVariant* SetVariant(unsigned int, std::int64_t) = 0;
    virtual TypedVariant* SetVariant(unsigned int, std::uint64_t) = 0;
    virtual TypedVariant* SetVariant(unsigned int, char const*) = 0;
    virtual TypedVariant* SetVariant(unsigned int, char16_t const*) = 0;
    virtual TypedVariant* SetVariant(unsigned int, char16_t const*, unsigned int) = 0;
    virtual TypedVariant* SetVariant(unsigned int, char const*, unsigned int) = 0;
    virtual TypedVariant* SetVariant(unsigned int, unsigned char const*, unsigned int) = 0;
    virtual TypedVariant* SetVariant(unsigned int, bool const*, unsigned int) = 0;
    virtual TypedVariant* SetVariant(unsigned int, int const*, unsigned int) = 0;
    virtual TypedVariant* SetVariant(unsigned int, unsigned int const*, unsigned int) = 0;
    virtual TypedVariant* SetVariant(unsigned int, std::int64_t const*, unsigned int) = 0;
    virtual TypedVariant* SetVariant(unsigned int, std::uint64_t const*, unsigned int) = 0;
    virtual TypedVariant* SetVariant(unsigned int, float const*, unsigned int) = 0;
    virtual TypedVariant* SetVariant(unsigned int, VariantValueType, void const*, unsigned int, unsigned int, unsigned int) = 0;
    virtual TypedVariant* SetVariant(unsigned int, TypedVariantMap*) = 0;
    virtual TypedVariant* SetVariant(unsigned int, TypedVariantVector*) = 0;
    virtual TypedVariant* SetVariant(unsigned int, TypedVariantVectorMap*) = 0;
    virtual TypedVariant* SetVariant(unsigned int, VariantMap*) = 0;
    virtual TypedVariant* SetVariant(unsigned int, TypedVariant const&) = 0;
    virtual TypedVariant* SetVariant(unsigned int, TypedVariant&&) = 0;
    virtual bool RemoveVariant(unsigned int) = 0;
    using KeyFilter = ::Types::ArrayMap<unsigned, bool, 128, 1, 0, Platform::StaticHeapAllocator>;
    virtual TypedVariant* CreateVariant(unsigned int, VariantValueType, VariantModifierType) = 0;
    virtual TypedVariant* CreateVariantType(unsigned int, VariantValueType) = 0;
    virtual TypedVariant* CreateRegisteredVariant(unsigned int) = 0;
    virtual void Clear(const KeyFilter*) = 0;
    virtual void Copy(const TypedVariantVectorMap&, const KeyFilter*, bool) = 0;
    virtual void Copy(const TypedVariantMap&, const KeyFilter*, bool) = 0;
    virtual void Copy(const TypedVariantKeyedContainer&, const KeyFilter*, bool) = 0;
    virtual TypedVariant* Copy(unsigned int, const TypedVariant*) = 0;
    virtual void MoveFrom(TypedVariantVectorMap&, KeyFilter*, bool) = 0;
    virtual void MoveFrom(TypedVariantMap&, KeyFilter*, bool) = 0;
    virtual void MoveFrom(TypedVariantKeyedContainer&, KeyFilter*, bool) = 0;
    virtual TypedVariant* MoveFrom(unsigned int, TypedVariant*) = 0;
    virtual TypedVariantKeyedContainer& operator=(const TypedVariantMap&) = 0;
    virtual TypedVariantKeyedContainer& operator=(TypedVariantMap&&) = 0;
    virtual TypedVariantKeyedContainer& operator=(const TypedVariantVectorMap&) = 0;
    virtual TypedVariantKeyedContainer& operator=(TypedVariantVectorMap&&) = 0;
    virtual TypedVariantKeyedContainer& operator=(const TypedVariantKeyedContainer&) = 0;
    virtual TypedVariantKeyedContainer& operator=(TypedVariantKeyedContainer&&) = 0;
    virtual unsigned int GetSize() const = 0;
    virtual bool Validate() const = 0;
    // XP2 PLT 0x1f927b0. ExecuteScript reads with a null manager.
    virtual void Unserialize(::Serialization::IStream&, TypedVariantManager*);
    virtual void Serialize(::Serialization::OStream&, VariantSerializationOptions) const = 0;
    virtual void SerializeHeader(::Serialization::OStream&, VariantSerializationOptions) const;
    virtual void SerializeMember(::Serialization::OStream&, unsigned int, const TypedVariant&,
                                 VariantSerializationOptions) const;
};

C6_ASSERT(sizeof(TypedVariantKeyedContainer) == 0x28);

} // namespace Data

#include <EASTL/vector.h>

class AutoVariableString;
namespace Serialization { class IStream; class OStream; }

namespace Data {

// Civ6 0x3963db0 checks the index against the vector at +0x28 and
// returns a pointer to the entry, or null when the index is out of range.
class TypedVariantVector : public VariantContainer {
public:
    // Civ6 0x39634c0 initializes the host container and vector.
    TypedVariantVector();
    TypedVariantVector(TypedVariantManager*);
    ~TypedVariantVector() override;
    VariantContainerTypes GetType() const override;
    void SetManager(VariantManager*) override;
    // Civ6 0x39643f0 and 0x3964400. Callers use the typed manager directly.
    TypedVariantManager* GetManager() override;
    const TypedVariantManager* GetManager() const override;
    // XP2 declaration 0x28e5df0
    unsigned int GetSize() const;
    const TypedVariant* begin() const { return entries.begin(); }
    const TypedVariant* end() const { return entries.end(); }
    // Civ6 0x3963660 to 0x3963a90 append a variant and return the last entry.
    TypedVariant* AddVariant(bool);
    TypedVariant* AddVariant(int);
    TypedVariant* AddVariant(unsigned int);
    TypedVariant* AddVariant(float);
    // Civ6 0x39637a0 forwards UTF-8 strings to the typed overload.
    TypedVariant* AddVariant(const char*);
    TypedVariant* AddVariant(const char16_t*);
    TypedVariant* AddVariant(const bool*, unsigned int);
    TypedVariant* AddVariant(const int*, unsigned int);
    TypedVariant* AddVariant(const unsigned int*, unsigned int);
    TypedVariant* AddVariant(const float*, unsigned int);
    TypedVariant* AddVariant(const TypedVariant&);
    TypedVariant* AddVariant(TypedVariant&&);
    TypedVariant* AddVariant(VariantValueType, const void*, unsigned int, unsigned int);
    TypedVariant* AddVariantType(VariantValueType);
    TypedVariant* InsertVariant(unsigned int, const TypedVariant&);
    TypedVariant* InsertVariantType(unsigned int, VariantValueType);
    TypedVariant* GetVariant(unsigned int);
    const TypedVariant* GetVariant(unsigned int) const;
    bool RemoveVariant(TypedVariant*);
    bool RemoveVariant(unsigned int);
    void Clear();
    void Copy(const TypedVariantVector&);
    void MoveFrom(TypedVariantVector&, bool);
    TypedVariantVector& operator=(const TypedVariantVector&);
    AutoVariableString toString() const;
    void Serialize(::Serialization::OStream&, VariantSerializationOptions) const;
    void Unserialize(::Serialization::IStream&, TypedVariantManager*);

private:
    // Civ6 0x3963e50
    void Clear(TypedVariant&);
    eastl::vector<TypedVariant> entries;
};

inline unsigned int TypedVariantVector::GetSize() const {
    return entries.size();
}
}

namespace Data {

template<unsigned int KeyNameSize>
struct VariantKeyPair {
    ::Data::VariantKey m_key;
    char m_szKeyName[KeyNameSize];
    // XP2 declaration 0x28ec3b0
    ::Data::VariantKey GetKey() const;
    const char * GetKeyName() const;
};

template<unsigned int ArraySize, unsigned int MaxNameSize>
struct VariantKeyPairArray {
    using KeyPair = ::Data::VariantKeyPair<ArraySize>;
    KeyPair m_keys[ArraySize];
    // XP2 declaration 0x28ec3e0
    VariantKeyPairArray(uint uiCount, const char * pszBaseKey);
    // XP2 declaration 0x28ec3a0
    const KeyPair & operator[](uint uiIndex) const;
};

} // namespace Data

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

// Linux XP2 RVA 0x206fd20
inline VariantValueType VariantType::GetType() const { return m_type; }

inline VariantType::VariantType()
    : m_type(VariantValueType::dvt_None), m_modifiers(VariantModifierType::dvt_NoModifiers) {}
}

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
    m_uiElementSize = 0;
    m_uiElementCount = 0;
    m_pBuffer = nullptr;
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

inline void TypedVariant::Set(VariantVector* vector, uint flags) {
    m_type.m_type = VariantValueType::dvt_VariantVector;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(vector, flags);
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
    void* buffer = Platform::Malloc(count, C6_SOURCE_FILE(R"(CivTech\Libs\DataVariant\Data_Variant.h)", "CivTech/Libs/DataVariant/Data_Variant.h"),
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

namespace Data {

// Linux Civ6 VA 0x3961fd0
inline TypedVariantKeyedContainer::TypedVariantKeyedContainer() {}

// Linux Civ6 VA 0x3971740
inline TypedVariantKeyedContainer::~TypedVariantKeyedContainer() {}

// Civ6 exports only the mutable overload. Both return the same field.
inline const TypedVariantManager* TypedVariantKeyedContainer::GetManager() const {
    return static_cast<const TypedVariantManager*>(manager);
}

// Linux Civ6 VA 0x39624f0
inline TypedVariantManager* TypedVariantKeyedContainer::EditManager() const {
    return static_cast<TypedVariantManager*>(manager);
}

// Linux Civ6 VA 0x39624d0
inline VariantContainerTypes TypedVariantMap::GetType() const { return VariantContainerTypes::TYPED_VARIANT_MAP; }

// Linux Civ6 VA 0x3966de0
inline const eastl::map<unsigned int, TypedVariant>& TypedVariantMap::GetMap() const { return variants; }

// Linux Civ6 VA 0x3966df0
inline eastl::map<unsigned int, TypedVariant>& TypedVariantMap::EditMap() { return variants; }

// Linux Civ6 VA 0x3962500
inline TypedVariantMap& TypedVariantMap::operator=(const TypedVariantVectorMap& source) {
    Copy(source, nullptr, false);
    return *this;
}

// Linux Civ6 VA 0x3962520
inline TypedVariantMap& TypedVariantMap::operator=(TypedVariantVectorMap&& source) {
    MoveFrom(source, nullptr, false);
    return *this;
}

// Linux Civ6 VA 0x3962540
inline TypedVariantMap& TypedVariantMap::operator=(const TypedVariantKeyedContainer& source) {
    Copy(source, nullptr, false);
    return *this;
}

// Linux Civ6 VA 0x3962560
inline TypedVariantMap& TypedVariantMap::operator=(TypedVariantKeyedContainer&& source) {
    MoveFrom(source, nullptr, false);
    return *this;
}

inline TypedVariantMap& TypedVariantMap::operator=(const TypedVariantMap& source) {
    Copy(source, nullptr, false);
    return *this;
}

inline TypedVariantMap& TypedVariantMap::operator=(TypedVariantMap&& source) {
    MoveFrom(source, nullptr, false);
    return *this;
}

template<class T>
T* ArrayVariant::GetAs() const { return static_cast<T*>(m_pBuffer); }

} // namespace Data

AutoVariableString& operator<<(AutoVariableString& text, const Data::TypedVariant& value);
