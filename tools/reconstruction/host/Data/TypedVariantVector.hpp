#pragma once

#include "Data/VariantContainer.hpp"
#include "Data/TypedVariant.hpp"
#include <EASTL/vector.h>

namespace Data {

// Civ6 0x3963db0 checks the index against the vector at +0x28 and
// returns a pointer to the entry, or null when the index is out of range.
class TypedVariantVector : public VariantContainer {
public:
    ~TypedVariantVector() override;
    VariantContainerTypes GetType() const override;
    void SetManager(VariantManager*) override;
    // XP2 declaration 0x28e5df0
    unsigned int GetSize() const;
    // Civ6 0x3963700 appends an unsigned variant and returns the last entry.
    TypedVariant* AddVariant(unsigned int);
    TypedVariant* GetVariant(unsigned int);
    const TypedVariant* GetVariant(unsigned int) const;

private:
    eastl::vector<TypedVariant> entries;
};

} // namespace Data
