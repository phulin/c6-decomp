#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantVector.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/Data/TypedVariantVector.inl"

#ifdef _MSC_VER
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantContainerTypes.hpp"
#endif

namespace Data {

#ifdef _MSC_VER
VariantContainerTypes TypedVariantVector::GetType() const {
    return VariantContainerTypes::TYPED_VARIANT_VECTOR;
}
#endif

} // namespace Data
