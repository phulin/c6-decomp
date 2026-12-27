#pragma once

#include "Libraries.hpp"

#include "Data/Variant.hpp"
#include "Data/VariantContainer.hpp"

#include "Data/Variant.hpp"
#include "Data/VariantContainer.hpp"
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

static_assert(sizeof(VariantVector) == 0x48);

} // namespace Data

