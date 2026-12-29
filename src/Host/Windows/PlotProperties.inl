#pragma once

#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantVector.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantContainerTypes.hpp"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantVectorAccess.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"

#include "Data/TypedVariantSingle.hpp"

namespace Data {

inline void CopyPlotProperty(TypedVariantKeyedContainer& properties, unsigned int key, const VariantContainer& source) {
    properties.RemoveVariant(key);
    TypedVariant value;
    auto* owner = properties.GetManager();
    switch (source.GetType()) {
    case VariantContainerTypes::TYPED_VARIANT_SINGLE:
        properties.SetVariant(key, static_cast<const TypedVariantSingle&>(source).GetVariant());
        return;
    case VariantContainerTypes::TYPED_VARIANT_MAP:
        owner->CreateVariantMap(value);
        static_cast<TypedVariantMap*>(value)->Copy(static_cast<const TypedVariantMap&>(source), nullptr, false);
        break;
    case VariantContainerTypes::TYPED_VARIANT_VECTOR_MAP:
        owner->CreateVariantVectorMap(value);
        static_cast<TypedVariantVectorMap*>(value)->Copy(static_cast<const TypedVariantVectorMap&>(source), nullptr, false);
        break;
    case VariantContainerTypes::TYPED_VARIANT_VECTOR:
        owner->CreateVariantVector(value);
        static_cast<TypedVariantVector*>(value)->Copy(static_cast<const TypedVariantVector&>(source));
        break;
    default:
        return;
    }
    properties.SetVariant(key, std::move(value));
}

} // namespace Data
