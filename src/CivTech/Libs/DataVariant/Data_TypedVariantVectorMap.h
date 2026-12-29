#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantKey.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace Data {

struct KeyedTypedVariant {
    ::Data::VariantKey m_key;
    ::Data::TypedVariant m_kVariant;
    KeyedTypedVariant();
    KeyedTypedVariant(::Data::VariantKey);
    KeyedTypedVariant(const ::Data::KeyedTypedVariant &);
    KeyedTypedVariant(::Data::KeyedTypedVariant &&);
    KeyedTypedVariant(::Data::VariantKey, const ::Data::TypedVariant &);
    ::Data::KeyedTypedVariant & operator=(::Data::KeyedTypedVariant &&);
    ::Data::KeyedTypedVariant & operator=(const ::Data::KeyedTypedVariant &);
};

} // namespace Data

#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"

#include <cstddef>

#include <EASTL/vector.h>

class AutoVariableString;

namespace Data {

enum class VariantValueType : short;

// Civ6 VA 0x395e7dc allocates 0x48 bytes. At 0x3964b20 the constructor
// initializes the keyed base then calls the exact vector constructor
// at 0x3966d40.
class TypedVariantVectorMap : public TypedVariantKeyedContainer {
public:
    TypedVariantVectorMap();
    TypedVariantVectorMap(TypedVariantManager*);
    TypedVariantVectorMap(const TypedVariantVectorMap&);
    TypedVariantVectorMap(TypedVariantVectorMap&&);
    ~TypedVariantVectorMap() override;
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
    // XP2 declaration 0x291a370
    template<class T>
    TypedVariant* SetVariant(unsigned int key, const T& value, VariantValueType type, unsigned int flags);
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
    TypedVariantVectorMap& operator=(const TypedVariantMap&) override;
    TypedVariantVectorMap& operator=(TypedVariantMap&&) override;
    // XP2 declaration 0x2911080
    TypedVariantVectorMap& operator=(const TypedVariantVectorMap&) override;
    TypedVariantVectorMap& operator=(TypedVariantVectorMap&&) override;
    // XP2 declaration 0x2d2e740
    TypedVariantVectorMap& operator=(const TypedVariantKeyedContainer&) override;
    TypedVariantVectorMap& operator=(TypedVariantKeyedContainer&&) override;
    // XP2 declaration 0x291b290
    unsigned int GetSize() const override;
    bool Validate() const override;
    void Serialize(::Serialization::OStream&, VariantSerializationOptions) const override;

    // Civ6 0x3962440 and 0x3962480 return the storage at 0x28.
    const eastl::vector<KeyedTypedVariant>& GetMap() const;
    eastl::vector<KeyedTypedVariant>& EditMap();
    // Civ6 0x39660a0 and 0x39661e0.
    AutoVariableString toString() const;
    int DebugPrint(char*, std::size_t) const;

private:
    // Civ6 0x3964dd0, 0x3964e40, 0x3965040 and 0x3965580.
    const KeyedTypedVariant* FindEntry(unsigned int) const;
    KeyedTypedVariant* FindEntry(unsigned int);
    KeyedTypedVariant* InsertEntry(unsigned int, TypedVariant&&);
    void Clear(TypedVariant&);

    eastl::vector<KeyedTypedVariant> entries; // 0x28, inferred name and access
};

C6_ASSERT(sizeof(TypedVariantVectorMap) == 0x48);

} // namespace Data
