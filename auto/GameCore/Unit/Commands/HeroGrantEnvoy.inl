#pragma once
#include "GameCore/Unit/Commands/HeroGrantEnvoy.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/Instance.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Definition/UnitCommandCollection.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "FixedPointT.hpp"
#include "FixedPointT.inl"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Commands {
inline void HeroGrantEnvoy::Register() {
    Manager{}.Edit().Register(Create());
}
}
namespace GameCore::Unit::Commands {
inline HeroGrantEnvoy::HeroGrantEnvoy() : m_iSuzerainFaith(1) {
    m_uiCommandTypeHash = Types::GRANT_ENVOY;
    const auto* command = Definitions::GetUnitCommandDefinitions().Find(m_uiCommandTypeHash);
    if (command) {
        m_iSuzerainFaith = static_cast<int>(command->GetProperty(0xd96c32eu));
    }
    Initialize();
}
}
namespace GameCore::Unit::Commands {
inline HeroBaseHandler::TargetResult HeroGrantEnvoy::AnalyzePlotTarget(const GameCore::Unit::Instance* unit,
                                                               const Map::Plot::Instance& plot) {
    if (plot.IsCity()) {
        const auto& owner = Context::Globals::GetPlayer(plot.GetOwner());
        if (!owner.IsMinor()) return NO_TARGET;
        const auto& diplomacy = owner.GetDiplomacy();
        if (diplomacy.IsAtWarWith(unit->GetOwner())) return INVALID_CITY_AT_WAR;
        const auto owningCity = plot.GetCityAttributes().GetOwningCity();
        if (City::CManager::GetCity(owningCity)) return VALID_CITY;
    }
    return NO_TARGET;
}
}
namespace GameCore::Unit::Commands {
inline HeroGrantEnvoy* HeroGrantEnvoy::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_GrantEnvoy.cpp",
        35, 51, 0) HeroGrantEnvoy();
}
}
namespace GameCore::Unit::Commands {
inline bool HeroGrantEnvoy::CanStart(const GameCore::Unit::Instance* pkUnit, const Command& kRequest,
                              bool bIsExclusionTest, ResultsType* pkResults) {
    if (!HeroBaseHandler::CanStart(pkUnit, kRequest, bIsExclusionTest, pkResults)) return false;

    const GameCore::PlotCoord location(pkUnit->GetLocation());
    if (!location.IsValid()) return false;

    eastl::vector<Localization::String> errors;
    const auto* map = GameCore::Context::Globals::GetMap();
    if (!map) return false;

    bool canStart = false;
    for (int direction = 0; direction < 6; ++direction) {
        const auto* plot = map->GetAdjacentPlot(location, static_cast<GameCore::DirectionTypes>(direction));
        if (!plot) continue;

        const auto result = AnalyzePlotTarget(pkUnit, *plot);
        if (result == VALID_CITY || result == VALID_IMPROVEMENT) {
            canStart = true;
            break;
        }
        if (result == INVALID_CITY_AT_WAR) {
            Localization::String error("LOC_UNITCOMMAND_FAILURE_HERO_CITY_AT_WAR");
            errors.push_back(error);
        }
    }

    if (!canStart && pkResults) {
        if (errors.size()) {
            auto error = errors.begin();
            const auto end = errors.end();
            for (; error != end; ++error) {
                Localization::String text(*error);
                GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
            }
        } else {
            Localization::String error("LOC_UNITCOMMAND_FAILURE_HERO_NO_TARGETS");
            GameCore::Reporting::AddString(*pkResults, 0x87150719u, error);
        }
    }
    return canStart || bIsExclusionTest;
}
}
namespace GameCore::Unit::Commands {
inline Localization::String HeroGrantEnvoy::GetCommandHelpText(
    GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const {
    const int iFaith = GetCurrentScaledValue(ePlayer, m_iSuzerainFaith, true);
    Localization::String text = BaseHandler::GetCommandHelpText(ePlayer, pkUnit);
    text << iFaith;
    return text;
}
}
