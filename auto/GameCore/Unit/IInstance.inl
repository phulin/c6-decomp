#pragma once
#include "GameCore/Unit/IInstance.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/LayeredPlotCoord.hpp"
namespace GameCore::Unit {
inline UnitAITypes IInstance::GetAIType() const {
    return m_eAIType.get();
}
}
namespace GameCore::Unit {
inline bool IInstance::HasProcessedTurn() const {
    return m_bProcessedTurn.get();
}
}
namespace GameCore::Unit {
inline const ::Data::TypedVariantMap& IInstance::GetDynamicProperties() const {
    return m_kProperties.get();
}
}
namespace GameCore::Unit {
inline LayeredPlotCoord IInstance::GetLayeredLocation() const {
    return LayeredPlotCoord(m_kLocation.get(), GetLocationLayer());
}
}
