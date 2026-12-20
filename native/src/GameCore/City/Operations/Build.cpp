#include "GameCore/City/Operations/Build.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Operations/Operation.hpp"
#include "GameCore/City/Operations/Request.hpp"
#include "GameCore/City/Operations/XP2/Build.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::City::Operations {

// Linux XP2 RVA 0x28219d0
GameCore::City::Operations::Build * Build::Create() { return new Build(); }

} // namespace GameCore::City::Operations

// Linux XP2 RVA 0x1fe4b50
GameCore::UnitTypes GameCore::City::Operations::Build::ClassParameters::GetUnitType() const { return eUnitType; }

// Linux XP2 RVA 0x2822970
void GameCore::City::Operations::Build::ClassParameters::SetUnitType(GameCore::UnitTypes value) { this->eUnitType = value; }

// Linux XP2 RVA 0x270bb70
GameCore::BuildingTypes GameCore::City::Operations::Build::ClassParameters::GetBuildingType() const { return eBuildingType; }

// Linux XP2 RVA 0x2822960
void GameCore::City::Operations::Build::ClassParameters::SetBuildingType(GameCore::BuildingTypes value) { this->eBuildingType = value; }

// Linux XP2 RVA 0x270bb80
GameCore::DistrictTypes GameCore::City::Operations::Build::ClassParameters::GetDistrictType() const { return eDistrictType; }

// Linux XP2 RVA 0x2822990
void GameCore::City::Operations::Build::ClassParameters::SetDistrictType(GameCore::DistrictTypes value) { this->eDistrictType = value; }

// Linux XP2 RVA 0x2424f00
GameCore::ProjectTypes GameCore::City::Operations::Build::ClassParameters::GetProjectType() const { return eProjectType; }

// Linux XP2 RVA 0x28229a0
void GameCore::City::Operations::Build::ClassParameters::SetProjectType(GameCore::ProjectTypes value) { this->eProjectType = value; }

// Linux XP2 RVA 0x2822950
void GameCore::City::Operations::Build::ClassParameters::SetModifiers(uint value) { this->uiModifiers = value; }

// Linux XP2 RVA 0x2775520
const GameCore::PlotCoord & GameCore::City::Operations::Build::ClassParameters::GetLocation() const { return kLocation; }

// Linux XP2 RVA 0x2775510
GameCore::MilitaryFormationTypes GameCore::City::Operations::Build::ClassParameters::GetMilitaryFormationType() const { return eMilitaryFormationType; }

// Linux XP2 RVA 0x2822980
void GameCore::City::Operations::Build::ClassParameters::SetMilitaryFormationType(GameCore::MilitaryFormationTypes value) { this->eMilitaryFormationType = value; }

// Linux XP2 RVA 0x28218c0
bool GameCore::City::Operations::Build::ClassParameters::Write(::Data::TypedVariantMap &) const { return false; }
