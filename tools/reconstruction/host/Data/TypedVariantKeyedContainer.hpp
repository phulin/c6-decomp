#pragma once

#include "Data/VariantContainer.hpp"
#include "Data/TypedVariantManager.hpp"

namespace Serialization { class IStream; }

namespace Data {

class TypedVariantMap;
class TypedVariantVector;
class TypedVariantVectorMap;
class VariantMap;
enum class VariantValueType : short;

// Civ6 VA 0x3961fd0 constructs VariantContainer and installs a new
// vptr. Both map constructors start their storage at 0x28.
// Prefix through RemoveVariant (+0x148) from the concrete map vtable
// at 0x53b3680. Pointer and reference return types are inferred.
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
    virtual TypedVariant* SetVariant(unsigned int, long) = 0;
    virtual TypedVariant* SetVariant(unsigned int, unsigned long) = 0;
    virtual TypedVariant* SetVariant(unsigned int, char const*) = 0;
    virtual TypedVariant* SetVariant(unsigned int, char16_t const*) = 0;
    virtual TypedVariant* SetVariant(unsigned int, char16_t const*, unsigned int) = 0;
    virtual TypedVariant* SetVariant(unsigned int, char const*, unsigned int) = 0;
    virtual TypedVariant* SetVariant(unsigned int, unsigned char const*, unsigned int) = 0;
    virtual TypedVariant* SetVariant(unsigned int, bool const*, unsigned int) = 0;
    virtual TypedVariant* SetVariant(unsigned int, int const*, unsigned int) = 0;
    virtual TypedVariant* SetVariant(unsigned int, unsigned int const*, unsigned int) = 0;
    virtual TypedVariant* SetVariant(unsigned int, long const*, unsigned int) = 0;
    virtual TypedVariant* SetVariant(unsigned int, unsigned long const*, unsigned int) = 0;
    virtual TypedVariant* SetVariant(unsigned int, float const*, unsigned int) = 0;
    virtual TypedVariant* SetVariant(unsigned int, VariantValueType, void const*, unsigned int, unsigned int, unsigned int) = 0;
    virtual TypedVariant* SetVariant(unsigned int, TypedVariantMap*) = 0;
    virtual TypedVariant* SetVariant(unsigned int, TypedVariantVector*) = 0;
    virtual TypedVariant* SetVariant(unsigned int, TypedVariantVectorMap*) = 0;
    virtual TypedVariant* SetVariant(unsigned int, VariantMap*) = 0;
    virtual TypedVariant* SetVariant(unsigned int, TypedVariant const&) = 0;
    virtual TypedVariant* SetVariant(unsigned int, TypedVariant&&) = 0;
    virtual bool RemoveVariant(unsigned int) = 0;
    // XP2 PLT 0x1f927b0. ExecuteScript reads with a null manager.
    void Unserialize(::Serialization::IStream&, TypedVariantManager*);
};

static_assert(sizeof(TypedVariantKeyedContainer) == 0x28);

} // namespace Data
