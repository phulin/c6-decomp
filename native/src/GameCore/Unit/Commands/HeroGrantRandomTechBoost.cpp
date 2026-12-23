#include "GameCore/Unit/Commands/HeroGrantRandomTechBoost.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/HashID.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Rules/Era/Functions.hpp"
#include "GameCore/Rules/Era/Instance.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Types/Functions.inl"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d86ce0
void HeroGrantRandomTechBoost::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d86d60
HeroGrantRandomTechBoost* HeroGrantRandomTechBoost::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_GrantRandomTechBoost.cpp",
        36, 51, 0) HeroGrantRandomTechBoost();
}

// Linux XP2 RVA 0x2d86dd0
HeroGrantRandomTechBoost::HeroGrantRandomTechBoost() {
    m_uiCommandTypeHash = Types::RANDOM_TECH_BOOST;
    Initialize();
}

// Linux XP2 RVA 0x2d86e20
bool HeroGrantRandomTechBoost::CanStart(const GameCore::Unit::Instance* pkUnit, const Command& kRequest,
                                        bool bIsExclusionTest, ResultsType* pkResults) {
    if (!HeroBaseHandler::CanStart(pkUnit, kRequest, bIsExclusionTest, pkResults)) return false;

    const GameCore::PlotCoord location(pkUnit->GetLocation());
    if (!location.IsValid()) return false;

    eastl::vector<Localization::String> errors;
    const auto* map = GameCore::Context::Globals::GetMap();
    bool canStart = false;
    if (map) {
        for (int direction = 0; direction < 6; ++direction) {
            const auto* plot = map->GetAdjacentPlot(location, static_cast<GameCore::DirectionTypes>(direction));
            if (!plot) continue;

            const auto result = AnalyzePlotTarget(pkUnit, *plot);
            if (result == HeroBaseHandler::VALID_CITY || result == HeroBaseHandler::VALID_IMPROVEMENT) {
                canStart = true;
                break;
            }
            if (result == HeroBaseHandler::INVALID_CITY_COMMAND_USED) {
                const auto owningCity = plot->GetCityAttributes().GetOwningCity();
                const auto* city = City::CManager::GetCity(owningCity);
                Localization::String error("LOC_UNITCOMMAND_FAILURE_HERO_USED_CITY");
                error << city->GetName();
                errors.push_back(error);
            } else if (result == HeroBaseHandler::INVALID_IMPROVEMENT_COMMAND_USED) {
                const auto* improvement = Definitions::GetImprovementDefinitions().At(
                    static_cast<unsigned int>(plot->GetImprovementType()));
                if (!improvement) continue;
                Localization::String error("LOC_UNITCOMMAND_FAILURE_HERO_USED_FEATURE");
                error << improvement->GetName();
                errors.push_back(error);
            }
        }

        if (!canStart && pkResults) {
            if (errors.size()) {
                auto error = errors.begin();
                const auto end = errors.end();
                for (; error != end; ++error) {
                    Localization::String text(*error);
                    Reporting::AddString(*pkResults, 0x87150719u, text);
                }
            } else {
                Localization::String error("LOC_UNITCOMMAND_FAILURE_HERO_NO_TARGETS");
                Reporting::AddString(*pkResults, 0x87150719u, error);
            }
        }
    }
    return canStart || bIsExclusionTest;
}

// Linux XP2 RVA 0x2d870e0
HeroBaseHandler::TargetResult HeroGrantRandomTechBoost::AnalyzePlotTarget(
    const GameCore::Unit::Instance* pkUnit, const GameCore::Map::Plot::Instance& kPlot) {
    if (kPlot.IsCity()) {
        const auto plotOwner = kPlot.GetOwner();
        if (plotOwner != pkUnit->GetOwner()) {
            const auto owningCity = kPlot.GetCityAttributes().GetOwningCity();
            const auto* city = City::CManager::GetCity(owningCity);
            const auto& used = city->GetDynamicProperties().GetVariant(UNITCOMMAND_USED_FLAG_HERO_GRANT_RANDOM_TECH);
            return used ? HeroBaseHandler::INVALID_CITY_COMMAND_USED : HeroBaseHandler::VALID_CITY;
        }
    }

    const auto improvementType = kPlot.GetImprovementType();
    if (improvementType == static_cast<GameCore::ImprovementTypes>(-1)) return HeroBaseHandler::NO_TARGET;
    const auto campHash = Utilities::MakeHash("IMPROVEMENT_BARBARIAN_CAMP");
    const auto campType = GameCore::Types::GetIndexT<GameCore::ImprovementTypes>(
        GameCore::HashID(static_cast<int>(campHash)));
    if (improvementType != campType) return HeroBaseHandler::NO_TARGET;

    const auto& used = kPlot.GetDynamicProperties().GetVariant(UNITCOMMAND_USED_FLAG_HERO_GRANT_RANDOM_TECH);
    return used ? HeroBaseHandler::INVALID_IMPROVEMENT_COMMAND_USED : HeroBaseHandler::VALID_IMPROVEMENT;
}

// Linux XP2 RVA 0x2d871e0
void HeroGrantRandomTechBoost::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    if (!pkUnit) return;
    const GameCore::PlotCoord location(pkUnit->GetLocation());
    if (!location.IsValid()) return;

    const auto* map = GameCore::Context::Globals::GetMap();
    if (!map) return;

    unsigned int count = 0;
    for (int direction = 0; direction < 6; ++direction) {
        const auto* plot = map->GetAdjacentPlot(location, static_cast<GameCore::DirectionTypes>(direction));
        if (!plot) continue;

        const auto result = AnalyzePlotTarget(pkUnit, *plot);
        if (result == HeroBaseHandler::VALID_CITY) {
            auto* city = City::CManager::EditCity(plot->GetCityAttributes().GetOwningCity());
            city->EditDynamicProperties().SetVariant(UNITCOMMAND_USED_FLAG_HERO_GRANT_RANDOM_TECH, true);
            ++count;
        } else if (result == HeroBaseHandler::VALID_IMPROVEMENT) {
            auto* editPlot = GameCore::Context::Globals::EditMap()->EditPlot(plot->GetIndex());
            if (editPlot)
                editPlot->EditDynamicProperties().SetVariant(UNITCOMMAND_USED_FLAG_HERO_GRANT_RANDOM_TECH, true);
            ++count;
        }
    }

    auto& player = GameCore::Context::Globals::EditPlayer(pkUnit->GetOwner());
    const auto era = player.GetEra();
    const auto nextEra = GameCore::Rules::Era::Get().GetNextEra(era);
    player.EditTechs().GrantRandomBoostsByEra(count, era, nextEra);
    HeroBaseHandler::Start(pkUnit, kCommand);
}

// Linux XP2 RVA 0x2d873b0
Request HeroGrantRandomTechBoost::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::RANDOM_TECH_BOOST);
    return request;
}

} // namespace GameCore::Unit::Commands
