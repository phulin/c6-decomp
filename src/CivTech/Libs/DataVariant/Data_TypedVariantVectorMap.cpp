#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "au/Data/TypedVariantVectorMap.cpp.h"

#ifdef _MSC_VER
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantContainerTypes.hpp"
#endif

namespace Data {

#ifdef _MSC_VER
VariantContainerTypes TypedVariantVectorMap::GetType() const {
    return VariantContainerTypes::TYPED_VARIANT_VECTOR_MAP;
}
#endif

// Linux XP2 RVA 0x291a370
template<class T>
TypedVariant* TypedVariantVectorMap::SetVariant(unsigned key, const T& value,
                                               VariantValueType type, unsigned flags) {
    return SetVariant(key, type, &value, sizeof(T), 1, flags);
}

template TypedVariant* TypedVariantVectorMap::SetVariant(
    unsigned, const GameCore::PlotCoord&, VariantValueType, unsigned);

} // namespace Data
