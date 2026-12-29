#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_GrantRandomTechBoost.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Commands/HeroGrantRandomTechBoost.cpp.h"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d86e20
bool HeroGrantRandomTechBoost::CanStart(const GameCore::Unit::Instance* pkUnit, const Command& kRequest,
                                        bool bIsExclusionTest, ResultsType* pkResults) {
    if (!HeroBaseHandler::CanStart(pkUnit, kRequest, bIsExclusionTest, pkResults)) return false;

    GameCore::PlotCoord location(pkUnit->GetLocation());
    if (!location.IsValid()) return false;

    eastl::vector<Localization::String> errors;
    const auto* map = GameCore::Context::Globals::GetMap();
    if (!map) return false;

    bool bValidTarget = false;
    for (int direction = 0; direction < 6; ++direction) {
        const auto* const plot = map->GetAdjacentPlot(location, static_cast<GameCore::DirectionTypes>(direction));
        if (!plot) continue;

        const auto result = AnalyzePlotTarget(pkUnit, *plot);
        if (result == HeroBaseHandler::VALID_CITY || result == HeroBaseHandler::VALID_IMPROVEMENT) {
            bValidTarget = true;
            break;
        } else if (result == HeroBaseHandler::INVALID_CITY_COMMAND_USED) {
            auto owningCity = plot->GetCityAttributes().GetOwningCity();
            const auto* const city = City::CManager::GetCity(owningCity);
            Localization::String error("LOC_UNITCOMMAND_FAILURE_HERO_USED_CITY");
            error << city->GetName();
            errors.push_back(error);
        } else if (result == HeroBaseHandler::INVALID_IMPROVEMENT_COMMAND_USED) {
            const auto* const improvement = Definitions::GetImprovementDefinitions().At(
                static_cast<unsigned int>(plot->GetImprovementType()));
            if (improvement) {
                Localization::String error("LOC_UNITCOMMAND_FAILURE_HERO_USED_FEATURE");
                error << improvement->GetName();
                errors.push_back(error);
            }
        }
    }

    if (!bValidTarget && pkResults) {
        if (errors.size() > 0) {
            for (Localization::String text : errors) {
                Reporting::AddString(*pkResults, 0x87150719u, text);
            }
        } else {
            Localization::String error("LOC_UNITCOMMAND_FAILURE_HERO_NO_TARGETS");
            Reporting::AddString(*pkResults, 0x87150719u, error);
        }
    }

    return bValidTarget || bIsExclusionTest;
}

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands {

void HeroGrantRandomTechBoost::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    if (!pkUnit) return;
    GameCore::PlotCoord location(pkUnit->GetLocation());
    if (!location.IsValid()) return;

    const auto* map = GameCore::Context::Globals::GetMap();
    if (!map) return;

    unsigned int count = 0;
    for (int direction = 0; direction < 6; ++direction) {
        const auto* plot = map->GetAdjacentPlot(location, static_cast<GameCore::DirectionTypes>(direction));
        if (!plot) continue;

        const auto result = AnalyzePlotTarget(pkUnit, *plot);
        if (result == HeroBaseHandler::VALID_CITY) {
            auto owningCity = plot->GetCityAttributes().GetOwningCity();
            auto* city = City::CManager::EditCity(owningCity);
            city->EditDynamicProperties().SetVariant(UNITCOMMAND_USED_FLAG_HERO_GRANT_RANDOM_TECH, true);
            ++count;
        } else if (result == HeroBaseHandler::VALID_IMPROVEMENT) {
            auto* editPlot = GameCore::Context::Globals::EditMap()->EditPlot(plot->GetIndex());
            if (editPlot) {
                editPlot->EditDynamicProperties().SetVariant(UNITCOMMAND_USED_FLAG_HERO_GRANT_RANDOM_TECH, true);
                ++count;
            }
        }
    }

    auto& player = GameCore::Context::Globals::EditPlayer(pkUnit->GetOwner());
    const auto era = player.GetEra();
    const auto nextEra = GameCore::Rules::Era::Get().GetNextEra(era);
    auto& techs = player.EditTechs();
    techs.GrantRandomBoostsByEra(count, era, nextEra);
    HeroBaseHandler::Start(pkUnit, kCommand);
}

} // namespace GameCore::Unit::Commands
