#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Reconstruction/inc/Data/VariantContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantSerializationOptions.hpp"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "Reconstruction/inc/Data/VariantContainer.hpp"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantSerializationOptions.hpp"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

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
