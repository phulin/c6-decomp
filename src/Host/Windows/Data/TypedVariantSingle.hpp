#pragma once

#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantContainerTypes.hpp"
#include "Reconstruction/inc/Data/VariantContainer.hpp"

namespace Data {

class TypedVariantSingle : public VariantContainer {
public:
    TypedVariantSingle();
    ~TypedVariantSingle() override;
    VariantContainerTypes GetType() const override;
    void SetManager(VariantManager*) override;
    TypedVariant* SetVariant(const TypedVariant&);
    const TypedVariant& GetVariant() const { return value; }

private:
    TypedVariant value;
};

C6_ASSERT(sizeof(TypedVariantSingle) == 0x40);

} // namespace Data
