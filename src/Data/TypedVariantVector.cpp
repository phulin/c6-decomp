#include "Data/TypedVariantVector.hpp"
#include "au/Data/TypedVariantVector.cpp.h"

#ifdef _MSC_VER
#include "Data/VariantContainerTypes.hpp"
#endif

namespace Data {

#ifdef _MSC_VER
VariantContainerTypes TypedVariantVector::GetType() const {
    return VariantContainerTypes::TYPED_VARIANT_VECTOR;
}
#endif

} // namespace Data
