#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceCoordinates.inl"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_DestroyDevelopment.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Commands/HeroDestroyDevelopment.cpp.h"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d85940
bool HeroDestroyDevelopment::CanStart(const GameCore::Unit::Instance* pkUnit,
                                      const Command& kRequest, bool bIsExclusionTest,
                                      ResultsType* pkResults) {
    if (!HeroBaseHandler::CanStart(pkUnit, kRequest, bIsExclusionTest, pkResults)) return false;

    eastl::vector<Localization::String> errors;
    const GameCore::PlotCoord location(pkUnit->GetLocation());
    if (!location.IsValid()) return false;

    const auto* map = GameCore::Context::Globals::GetMap();
    if (!map) return false;

    const auto* plot = map->GetPlot(location);
    if (!plot) return false;

    const auto& diplomacy = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner()).GetDiplomacy();
    bool canStart = true;
    if (!diplomacy.IsAtWarWith(plot->GetOwner())) {
        Localization::String error("LOC_UNITCOMMAND_FAILURE_HERO_NO_TARGETS");
        errors.push_back(error);
        canStart = false;
    } else if (plot->GetDistrictType() == static_cast<GameCore::DistrictTypes>(-1)) {
        Localization::String error("LOC_UNITCOMMAND_FAILURE_HERO_NOT_ON_DISTRICT");
        errors.push_back(error);
        canStart = false;
    } else {
        const auto* district = GameCore::City::CManager::GetDistrictAt(location);
        if (!district) return false;

        if (district->IsCityCenter()) {
            Localization::String error("LOC_UNITCOMMAND_FAILURE_HERO_ON_CITY_CENTER");
            errors.push_back(error);
            canStart = false;
        }
        if (district->IsPillaged()) {
            Localization::String error("LOC_UNITCOMMAND_FAILURE_HERO_DISTRICT_PILLAGED");
            errors.push_back(error);
            canStart = false;
        }
        if (plot->GetCityAttributes().GetWonderType() != static_cast<GameCore::BuildingTypes>(-1)) {
            Localization::String error("LOC_UNITCOMMAND_FAILURE_HERO_ON_WONDER");
            errors.push_back(error);
            canStart = false;
        }
    }

    if (pkResults && !canStart && errors.size()) {
        auto error = errors.begin();
        const auto end = errors.end();
        for (; error != end; ++error) {
            Localization::String text(*error);
            GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
        }
    }
    return canStart || bIsExclusionTest;
}

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands {

void HeroDestroyDevelopment::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    if (!pkUnit) return;

    const GameCore::PlotCoord location(pkUnit->GetLocation());
    if (!location.IsValid()) return;

    const auto* map = GameCore::Context::Globals::GetMap();
    if (!map) return;

    const auto* plot = map->GetPlot(location);
    if (!plot) return;

    auto* city = GameCore::City::CManager::EditCity(plot->GetCityAttributes().GetOwningCity());
    if (!city) return;

    auto* district = GameCore::City::CManager::EditDistrictAt(plot->GetLocation());
    if (!district) return;

    GameCore::City::BuildingTypeArray buildings;
    city->EditBuildings().GetBuildingsAtLocation(plot->GetIndex(), buildings);
    for (auto building : buildings) city->EditBuildings().RemoveBuilding(building);

    city->EditDistricts().SetPillaged(district->GetType(), district->GetLocation(), true,
                                      pkUnit->GetOwner(), static_cast<GameCore::CityTransferTypes>(-1));
    GameCore::Reporting::Event::Send(
        0x4d091d3d, pkUnit->GetComponentID(),
        pkUnit->GetLocation(), pkUnit->GetX(), pkUnit->GetY());
    HeroBaseHandler::Start(pkUnit, kCommand);
}

} // namespace GameCore::Unit::Commands
