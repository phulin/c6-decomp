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

#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include <utility>

namespace Data {

// Linux Civ6 VA 0x3964a30
inline KeyedTypedVariant::KeyedTypedVariant(KeyedTypedVariant&& source)
    : m_key(source.m_key), m_kVariant(std::move(source.m_kVariant)) {
    source.m_kVariant.Clear();
}

// Linux Civ6 VA 0x3964a80
inline KeyedTypedVariant::KeyedTypedVariant(VariantKey key) : m_key(key) {}

// Linux Civ6 VA 0x3964aa0
inline KeyedTypedVariant& KeyedTypedVariant::operator=(KeyedTypedVariant&& source) {
    m_key = source.m_key;
    m_kVariant = std::move(source.m_kVariant);
    return *this;
}

} // namespace Data

// The functions that Civ6's keyed container headers define inline.

#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantContainerTypes.hpp"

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

// Linux Civ6 VA 0x3962440
inline const eastl::vector<KeyedTypedVariant>& TypedVariantVectorMap::GetMap() const { return entries; }

// Linux Civ6 VA 0x3962480
inline eastl::vector<KeyedTypedVariant>& TypedVariantVectorMap::EditMap() { return entries; }

// Linux Civ6 VA 0x3966e60
inline TypedVariantVectorMap& TypedVariantVectorMap::operator=(const TypedVariantMap& source) {
    Copy(source, nullptr, false);
    return *this;
}

// Linux Civ6 VA 0x3966e80
inline TypedVariantVectorMap& TypedVariantVectorMap::operator=(TypedVariantMap&& source) {
    MoveFrom(source, nullptr, false);
    return *this;
}

// Linux Civ6 VA 0x3966ec0
inline TypedVariantVectorMap& TypedVariantVectorMap::operator=(TypedVariantVectorMap&& source) {
    MoveFrom(source, nullptr, false);
    return *this;
}

// Linux Civ6 VA 0x3966f00
inline TypedVariantVectorMap& TypedVariantVectorMap::operator=(TypedVariantKeyedContainer&& source) {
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

inline unsigned int TypedVariantVectorMap::GetSize() const { return entries.size(); }

inline TypedVariantVectorMap& TypedVariantVectorMap::operator=(const TypedVariantVectorMap& source) {
    Copy(source, nullptr, false);
    return *this;
}

inline TypedVariantVectorMap& TypedVariantVectorMap::operator=(const TypedVariantKeyedContainer& source) {
    Copy(source, nullptr, false);
    return *this;
}

} // namespace Data

namespace Data {

// Linux XP2 RVA 0x291a370
template<class T>
TypedVariant* TypedVariantVectorMap::SetVariant(unsigned key, const T& value,
                                               VariantValueType type, unsigned flags) {
    return SetVariant(key, type, &value, sizeof(T), 1, flags);
}

} // namespace Data
