#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/DistrictTypes.hpp"

namespace GameCore::City {

class DistrictBuildingProductionModifier {
public:
    GameCore::DistrictTypes m_eDistrict;
    int m_iModifier;
    AutoVariableString toString() const;
};

} // namespace GameCore::City
