#pragma once

#include "Data/TypedVariantKeyedContainer.hpp"
#include "Data/KeyedTypedVariant.hpp"
#include <EASTL/vector.h>

namespace Data {

enum class VariantValueType : short;

// Civ6 VA 0x395e7dc allocates 0x48 bytes. At 0x3964b20 the constructor
// initializes the keyed base then calls the exact vector constructor
// at 0x3966d40. As for TypedVariantMap the virtual list is partial,
// so it does not reproduce later dispatch offsets.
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
    TypedVariant* SetVariant(unsigned int, long) override;
    TypedVariant* SetVariant(unsigned int, unsigned long) override;
    TypedVariant* SetVariant(unsigned int, char const*) override;
    TypedVariant* SetVariant(unsigned int, char16_t const*) override;
    TypedVariant* SetVariant(unsigned int, char16_t const*, unsigned int) override;
    TypedVariant* SetVariant(unsigned int, char const*, unsigned int) override;
    TypedVariant* SetVariant(unsigned int, unsigned char const*, unsigned int) override;
    TypedVariant* SetVariant(unsigned int, bool const*, unsigned int) override;
    TypedVariant* SetVariant(unsigned int, int const*, unsigned int) override;
    TypedVariant* SetVariant(unsigned int, unsigned int const*, unsigned int) override;
    TypedVariant* SetVariant(unsigned int, long const*, unsigned int) override;
    TypedVariant* SetVariant(unsigned int, unsigned long const*, unsigned int) override;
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
    // XP2 declaration 0x2911080
    virtual TypedVariantVectorMap& operator=(const TypedVariantVectorMap&);
    // XP2 declaration 0x2d2e740
    virtual TypedVariantVectorMap& operator=(const TypedVariantKeyedContainer&);
    // XP2 declaration 0x291b290
    virtual unsigned int GetSize() const;

private:
    eastl::vector<KeyedTypedVariant> entries; // 0x28, inferred name and access
};

static_assert(sizeof(TypedVariantVectorMap) == 0x48);

} // namespace Data
