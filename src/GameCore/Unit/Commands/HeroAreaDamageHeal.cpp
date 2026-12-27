#include "Localization/Functions.hpp"
#include "GameCore/Unit/Commands/HeroAreaDamageHeal.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Definition/UnitCommandCollection.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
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
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
#include "Types/Vector.inl"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d83940
void HeroAreaDamageHeal::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d839c0
HeroAreaDamageHeal* HeroAreaDamageHeal::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_AreaDamageHeal.cpp",
        32, 51, 0) HeroAreaDamageHeal();
}

// Linux XP2 RVA 0x2d83a30
HeroAreaDamageHeal::HeroAreaDamageHeal() {
    m_uiCommandTypeHash = Types::AREA_DAMAGE_HEAL;
    const auto* command = Definitions::GetUnitCommandDefinitions().Find(m_uiCommandTypeHash);
    if (command) {
        m_iStrength = static_cast<int>(command->GetProperty(0xef75826bu));
    }
    Initialize();
}

// Linux XP2 RVA 0x2d83ab0
bool HeroAreaDamageHeal::CanStart(const GameCore::Unit::Instance* pkUnit,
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

// Linux XP2 RVA 0x2d83bb0
bool HeroAreaDamageHeal::PlotHasValidTarget(const GameCore::Unit::Instance* pkUnit,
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

// Linux XP2 RVA 0x2d83d40
void HeroAreaDamageHeal::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    if (!pkUnit) return;

    const GameCore::PlotCoord location(pkUnit->GetLocation());
    if (!location.IsValid()) return;

    const auto& diplomacy = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner()).GetDiplomacy();
    pkUnit->GetLocationLayer();
    const auto* map = GameCore::Context::Globals::GetMap();
    if (!map) return;

    const auto& units = map->GetUnits();
    for (int direction = 0; direction < 6; ++direction) {
        const GameCore::PlotCoord adjacent = map->GetAdjacentPlotLocation(
            location, static_cast<GameCore::DirectionTypes>(direction));
        if (!adjacent.IsValid()) continue;

        int layer = 0;
        if (units.GetLayerCount() > 0) do {
            const auto& occupants = units.GetUnitsByIndex(adjacent, layer);
            for (auto unit = occupants.begin(), end = occupants.end(); unit != end; ++unit) {
                const GameCore::Player::ComponentID id(*unit);
                if (id == pkUnit->GetComponentID()) continue;

                if (id.GetOwner() == pkUnit->GetOwner()) {
                    auto* target = GameCore::Unit::CManager::EditUnit(id);
                    if (!target) continue;

                    GameCore::Unit::Manager::Edit().ChangeDamage(
                        target, -m_iStrength, static_cast<GameCore::PlayerTypes>(-1));
                    GameCore::Reporting::Event::Send(
                        GameCore::Reporting::Event::Type(0xef523425u), target->GetComponentID(),
                        target->GetLocation(), target->GetX(), target->GetY());
                } else if (diplomacy.IsAtWarWith(id.GetOwner())) {
                    auto* target = GameCore::Unit::CManager::EditUnit(id);
                    if (!target) continue;

                    GameCore::Unit::Manager::Edit().ChangeDamage(
                        target, m_iStrength, static_cast<GameCore::PlayerTypes>(-1));
                    GameCore::Reporting::Event::Send(
                        GameCore::Reporting::Event::Type(0xb085ed8du), target->GetComponentID(),
                        target->GetLocation(), target->GetX(), target->GetY());
                }
            }
            ++layer;
        } while (layer < units.GetLayerCount());
    }

    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0x81748a58u), pkUnit->GetComponentID(),
        pkUnit->GetLocation(), pkUnit->GetX(), pkUnit->GetY());
    HeroBaseHandler::Start(pkUnit, kCommand);
}

// Linux XP2 RVA 0x2d840a0
Localization::String HeroAreaDamageHeal::GetCommandHelpText(
    GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const {
    Localization::String text = BaseHandler::GetCommandHelpText(ePlayer, pkUnit);
    text << m_iStrength;
    return text;
}

} // namespace GameCore::Unit::Commands
