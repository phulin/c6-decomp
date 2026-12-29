#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/DataVariant/Data_Variant.parts/Variant.hpp"
#include "Reconstruction/inc/Data/VariantContainer.hpp"

#include "CivTech/Libs/DataVariant/Data_Variant.parts/Variant.hpp"
#include "Reconstruction/inc/Data/VariantContainer.hpp"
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

C6_ASSERT(sizeof(VariantVector) == 0x48);

} // namespace Data
