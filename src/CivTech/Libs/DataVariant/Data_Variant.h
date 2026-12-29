#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantSerializationOptions.hpp"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include <cstddef>
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantSerializationOptions.hpp"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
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
