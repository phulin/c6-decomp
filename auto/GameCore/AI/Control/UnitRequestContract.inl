#pragma once
#include "GameCore/AI/Control/UnitRequestContract.hpp"
#include "FAutoVariableAccess.inl"
inline GameCore::UnitTypes GameCore::AI::Control::UnitRequestContract::GetUnit() const { return m_desiredUnit.get(); }
inline GameCore::BuildingTypes GameCore::AI::Control::UnitRequestContract::GetBuilding() const { return m_desiredBuilding.get(); }
inline GameCore::DistrictTypes GameCore::AI::Control::UnitRequestContract::GetDistrict() const { return m_desiredDistrict.get(); }
