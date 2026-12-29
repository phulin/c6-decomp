#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

namespace Data {
inline unsigned int TypedVariantVectorMap::GetSize() const { return entries.size(); }
}
namespace Data {
inline TypedVariantVectorMap& TypedVariantVectorMap::operator=(const TypedVariantVectorMap& source) {
    Copy(source, nullptr, false);
    return *this;
}
}
namespace Data {
inline TypedVariantVectorMap& TypedVariantVectorMap::operator=(const TypedVariantKeyedContainer& source) {
    Copy(source, nullptr, false);
    return *this;
}
}

#ifdef _MSC_VER
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantContainerTypes.hpp"
#endif

namespace Data {

#ifdef _MSC_VER
VariantContainerTypes TypedVariantVectorMap::GetType() const {
    return VariantContainerTypes::TYPED_VARIANT_VECTOR_MAP;
}
#endif

template TypedVariant* TypedVariantVectorMap::SetVariant(
    unsigned, const GameCore::PlotCoord&, VariantValueType, unsigned);

} // namespace Data
