#pragma once
#include "GameCore/Unit/Commands/HeroAreaDamageHeal.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "Localization/Functions.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Definition/UnitCommandCollection.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
#include "Types/Vector.inl"
namespace GameCore::Unit::Commands {
inline void HeroAreaDamageHeal::Register() {
    Manager{}.Edit().Register(Create());
}
}
namespace GameCore::Unit::Commands {
inline HeroAreaDamageHeal::HeroAreaDamageHeal() {
    m_uiCommandTypeHash = Types::AREA_DAMAGE_HEAL;
    const auto* command = Definitions::GetUnitCommandDefinitions().Find(m_uiCommandTypeHash);
    if (command) {
        m_iStrength = static_cast<int>(command->GetProperty(0xef75826bu));
    }
    Initialize();
}
}
namespace GameCore::Unit::Commands {
inline HeroAreaDamageHeal* HeroAreaDamageHeal::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_AreaDamageHeal.cpp",
        32, 51, 0) HeroAreaDamageHeal();
}
}
namespace GameCore::Unit::Commands {
inline bool HeroAreaDamageHeal::CanStart(const GameCore::Unit::Instance* pkUnit,
                                  const Command& kRequest, bool bIsExclusionTest,
                                  ResultsType* pkResults) {
    if (!HeroBaseHandler::CanStart(pkUnit, kRequest, bIsExclusionTest, pkResults)) return false;

    const GameCore::PlotCoord location(pkUnit->GetLocation());
    if (!location.IsValid()) return false;

    const auto* map = GameCore::Context::Globals::GetMap();
    if (!map) return false;

    bool bValidTarget = false;
    for (int eDirection = 0; eDirection < 6; ++eDirection) {
        const auto* const plot = map->GetAdjacentPlot(
            location, static_cast<GameCore::DirectionTypes>(eDirection));
        if (!plot) continue;

        if (PlotHasValidTarget(pkUnit, *plot)) {
            bValidTarget = true;
            break;
        }
    }

    if (!bValidTarget && pkResults) {
        Localization::String error("LOC_UNITCOMMAND_FAILURE_HERO_NO_TARGETS");
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, error);
    }

    return bValidTarget || bIsExclusionTest;
}
}
namespace GameCore::Unit::Commands {
inline bool HeroAreaDamageHeal::PlotHasValidTarget(const GameCore::Unit::Instance* pkUnit,
                                             const GameCore::Map::Plot::Instance& plot) {
    if (!plot.GetUnitCount()) return false;

    const auto& player = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    const auto& visibility = player.GetVisibility();
    {
        const GameCore::PlotCoord location(plot.GetLocation());
        if (!visibility.IsVisible(location)) return false;
    }

    const auto* map = GameCore::Context::Globals::GetMap();
    if (!map) return false;

    const auto& units = map->GetUnits();
    const auto layer = pkUnit->GetLocationLayer();
    const auto& occupants = units.GetUnits(plot.GetLocation(), layer);
    auto unit = occupants.begin();
    const auto end = occupants.end();
    for (; unit != end; ++unit) {
        if (*unit == pkUnit->GetComponentID()) continue;

        const auto* target = GameCore::Unit::CManager::GetUnit(*unit);
        if (target->GetOwner() == pkUnit->GetOwner() && !target->IsDead() &&
            target->GetDamage() > 0) return true;

        const auto& diplomacy = player.GetDiplomacy();
        if (diplomacy.IsAtWarWith(target->GetOwner()) && !target->IsDead()) return true;
    }
    return false;
}
}
namespace GameCore::Unit::Commands {
inline Localization::String HeroAreaDamageHeal::GetCommandHelpText(
    GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const {
    Localization::String text = BaseHandler::GetCommandHelpText(ePlayer, pkUnit);
    text << m_iStrength;
    return text;
}
}
