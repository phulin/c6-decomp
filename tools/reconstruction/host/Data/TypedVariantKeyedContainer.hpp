#pragma once

#include "Data/VariantContainer.hpp"

namespace Data {

class TypedVariantManager;

// Civ6 VA 0x3961fd0 constructs VariantContainer and installs a new
// vptr. Both map constructors start their storage at 0x28.
// XP2 records GetManager in slot 4. Other keyed virtuals are omitted.
class TypedVariantKeyedContainer : public VariantContainer {
public:
    TypedVariantKeyedContainer();
    ~TypedVariantKeyedContainer() override;
    // XP2 declaration 0x27bde40
    virtual TypedVariantManager* GetManager();
};

static_assert(sizeof(TypedVariantKeyedContainer) == 0x28);

} // namespace Data
