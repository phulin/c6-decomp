#pragma once
#include "GameCore/Unit/Commands/HeroGrantRandomTechBoost.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/HashID.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Rules/Era/Functions.hpp"
#include "GameCore/Rules/Era/Instance.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Types/Functions.inl"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Commands {
inline void HeroGrantRandomTechBoost::Register() {
    Manager{}.Edit().Register(Create());
}
}
namespace GameCore::Unit::Commands {
inline HeroGrantRandomTechBoost* HeroGrantRandomTechBoost::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_GrantRandomTechBoost.cpp",
        36, 51, 0) HeroGrantRandomTechBoost();
}
}
namespace GameCore::Unit::Commands {
inline HeroGrantRandomTechBoost::HeroGrantRandomTechBoost() {
    m_uiCommandTypeHash = Types::RANDOM_TECH_BOOST;
    Initialize();
}
}
namespace GameCore::Unit::Commands {
inline HeroBaseHandler::TargetResult HeroGrantRandomTechBoost::AnalyzePlotTarget(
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
}
namespace GameCore::Unit::Commands {
inline void HeroGrantRandomTechBoost::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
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
}
namespace GameCore::Unit::Commands {
inline Request HeroGrantRandomTechBoost::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::RANDOM_TECH_BOOST);
    return request;
}
}
