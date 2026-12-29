#pragma once

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

namespace GameCore::City::Operations {

// Linux XP2 RVA 0x1fe4b50
inline GameCore::UnitTypes Build::ClassParameters::GetUnitType() const { return eUnitType; }

// Linux XP2 RVA 0x270bb70
inline GameCore::BuildingTypes Build::ClassParameters::GetBuildingType() const { return eBuildingType; }

// Linux XP2 RVA 0x270bb80
inline GameCore::DistrictTypes Build::ClassParameters::GetDistrictType() const { return eDistrictType; }

// Linux XP2 RVA 0x2424f00
inline GameCore::ProjectTypes Build::ClassParameters::GetProjectType() const { return eProjectType; }

// Linux XP2 RVA 0x2775520
inline const GameCore::PlotCoord & Build::ClassParameters::GetLocation() const { return kLocation; }

// Linux XP2 RVA 0x2775510
inline GameCore::MilitaryFormationTypes Build::ClassParameters::GetMilitaryFormationType() const {
    return eMilitaryFormationType;
}

} // namespace GameCore::City::Operations
