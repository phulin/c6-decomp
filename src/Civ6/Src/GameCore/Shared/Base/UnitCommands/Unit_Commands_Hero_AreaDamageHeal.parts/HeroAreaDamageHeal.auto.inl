#pragma once
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_AreaDamageHeal.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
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
        C6_SRC_SHARED_BASE_UNIT_COMMANDS("Unit_Commands_Hero_AreaDamageHeal.cpp"),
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
