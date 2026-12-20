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
    // XP2 declaration 0x291a370
    template<class T>
    TypedVariant* SetVariant(unsigned int key, const T& value, VariantValueType type, unsigned int flags);
    // XP2 declaration 0x2911080
    virtual TypedVariantVectorMap& operator=(const TypedVariantVectorMap&);
    // XP2 declaration 0x2d2e740
    virtual TypedVariantVectorMap& operator=(const TypedVariantKeyedContainer&);
    // XP2 declaration 0x291b290
    virtual unsigned int GetSize() const;
    // Civ6 0x3964e80 returns the default object on a miss. The nullable
    // lookup is at 0x3964da0. Reference spelling inferred.
    const TypedVariant& GetVariant(unsigned int) const;
    const TypedVariant* FindVariant(unsigned int) const;
    // Imported by notification publication at XP2 0x2d4b814.
    TypedVariant* SetVariant(unsigned int, const TypedVariant&);

private:
    eastl::vector<KeyedTypedVariant> entries; // 0x28, inferred name and access
};

static_assert(sizeof(TypedVariantVectorMap) == 0x48);

} // namespace Data
