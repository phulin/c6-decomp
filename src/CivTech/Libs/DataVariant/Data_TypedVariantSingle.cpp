#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"

namespace Data {

extern TypedVariantManager ms_DefaultTypedManager;

// Windows XP2 RVA 0x9a1100
TypedVariantSingle::TypedVariantSingle() { SetManager(&ms_DefaultTypedManager); }

// Windows XP2 RVA 0x9a1140
TypedVariantSingle::~TypedVariantSingle() { value.DestroySelf(manager); }

VariantContainerTypes TypedVariantSingle::GetType() const { return VariantContainerTypes::TYPED_VARIANT_SINGLE; }

void TypedVariantSingle::SetManager(VariantManager* owner) { SetManager_Base(owner); }

// Windows XP2 RVA 0x9a11d0
TypedVariant* TypedVariantSingle::SetVariant(const TypedVariant& source) {
    value.DestroySelf(manager);
    static_cast<TypedVariantManager*>(GetManager())->CreateVariant(value, source);
    return &value;
}

} // namespace Data
