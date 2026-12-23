#include "GameCore/Unit/Commands/XP2/CondemnHeretic.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Congress.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Unit/CInstance.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Unit/IInstance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Commands::XP2 {

// Linux XP2 RVA 0x2d92770
void CondemnHeretic::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d927f0
CondemnHeretic* CondemnHeretic::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/UnitCommands/XP2_Unit_Commands_CondemnHeretic.cpp",
        33, 51, 0) CondemnHeretic();
}

// Linux XP2 RVA 0x2d92860
CondemnHeretic::CondemnHeretic() {
    m_uiCommandTypeHash = Types::CONDEMN_HERETIC;
}

// Linux XP2 RVA 0x2d92880
bool CondemnHeretic::CanStart(const GameCore::Unit::Instance* pkUnit,
                              const GameCore::Unit::Commands::Command&,
                              bool bIsExclusionTest,
                              GameCore::Unit::Commands::ResultsType* pkResults) {
    if (pkUnit->IsDelayedDeath()) return false;
    if (pkUnit->IsHuman() &&
        pkUnit->GetActivityType() != GameCore::UnitActivityTypes::ACTIVITY_AWAKE) return false;
    if (!pkUnit->CanMove()) return false;
    if (!pkUnit->IsCombat()) return false;
    if (pkUnit->GetDomain() == GameCore::DomainTypes::DOMAIN_AIR) return false;
    if (pkUnit->IsEmbarked() && !pkUnit->GetCombatModifiers().CanFightWhileEmbarked()) return false;

    const auto& player = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    const auto* plot = pkUnit->GetPlot();
    const auto* map = GameCore::Context::Globals::GetMap();
    if (!plot || !map) return false;

    const auto& units = map->GetUnits().GetUnits(plot->GetX(), plot->GetY(), 3);
    if (units.empty()) return false;

    bool hasForeignUnit = false;
    for (const auto& unitID : units) {
        if (unitID.GetOwner() != pkUnit->GetOwner()) hasForeignUnit = true;
    }
    if (!hasForeignUnit) return false;
    if (bIsExclusionTest) return false;

    plot->IsWater();
    int foreignReligionAtWar = 0;
    bool sameReligion = false;
    bool banned = false;
    bool requiresWar = false;
    for (const auto& unitID : units) {
        const auto& otherPlayer = GameCore::Context::Globals::GetPlayer(unitID.GetOwner());
        auto* otherUnit = otherPlayer.GetUnits().Find(unitID.GetID());
        if (!otherUnit) continue;
        if (otherUnit->GetOwner() == pkUnit->GetOwner()) continue;

        const auto religionType = otherUnit->GetReligion().GetReligionType();
        const auto* religion = religionType == GameCore::ReligionTypes(-1)
            ? nullptr : GameCore::Game::Religion::Get().GetReligion(religionType);
        if (religionType == player.GetReligion().GetReligionTypeCreated()) {
            sameReligion = true;
        } else if (!religion) {
            continue;
        } else if (religion->IsAnyoneCondemns()) {
            ++foreignReligionAtWar;
        } else if (religion->IsCondemnProhibited()) {
            banned = true;
        } else {
            const bool atWar = player.IsAtWarWith(otherPlayer.GetID());
            if (!atWar) requiresWar = true;
            foreignReligionAtWar += atWar;
        }
    }

    if (foreignReligionAtWar > 0) return true;
    if (!pkResults) return false;
    if (banned) {
        const auto text = Localization::Lookup(
            "LOC_UNITCOMMAND_CONDEMN_HERETIC_BANNED_WORLD_CONGRESS");
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
    }
    if (requiresWar) {
        const auto text = Localization::Lookup(
            "LOC_UNITCOMMAND_CONDEMN_HERETIC_REQUIRES_WAR_DECLARATION");
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
    }
    if (sameReligion) {
        const auto text = Localization::Lookup(
            "LOC_UNITCOMMAND_CONDEMN_HERETIC_STARTED_THIS_RELIGION");
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
    }
    return false;
}

// Linux XP2 RVA 0x2d92c70
void CondemnHeretic::Start(GameCore::Unit::Instance* pkUnit,
                           const GameCore::Unit::Commands::Command& kCommand) {
    auto& player = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    const auto* plot = pkUnit->GetPlot();
    const auto* map = GameCore::Context::Globals::GetMap();
    const auto* game = GameCore::Context::Globals::GetGame();
    if (!plot || !map || !game) return;

    if (GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0xb6b48d9cu),
                                         pkUnit->GetX(), pkUnit->GetY());
    }

    const auto& units = map->GetUnits().GetUnits(plot->GetX(), plot->GetY(), 3);
    for (const auto& unitID : units) {
        auto& otherPlayer = GameCore::Context::Globals::GetPlayer(unitID.GetOwner());
        auto* otherUnit = otherPlayer.GetUnits().Find(unitID.GetID());
        if (!otherUnit) continue;
        if (otherUnit->GetOwner() == pkUnit->GetOwner()) continue;

        const auto religionType = otherUnit->GetReligion().GetReligionType();
        if (religionType == GameCore::ReligionTypes(-1)) continue;
        const auto* religion = GameCore::Game::Religion::Get().GetReligion(religionType);
        if (!religion) continue;
        if (!religion->IsAnyoneCondemns() && !player.IsAtWarWith(otherPlayer.GetID())) continue;
        if (religionType == player.GetReligion().GetReligionTypeCreated()) continue;

        GameCore::Unit::Manager::Edit().Kill(otherUnit, true, pkUnit->GetOwner());

        Localization::String message;
        Localization::String summary;
        {
            const auto text = Localization::Lookup("LOC_NOTIFICATION_UNIT_DIED");
            message = text;
        }
        {
            const auto text = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_DEFENDING");
            summary = text;
        }
        Localization::String& summaryText =
            summary << GameCore::Unit::CManager::GetOwnerCivilizationAdjective(otherUnit);
        summaryText << GameCore::Unit::CManager::GetTypeName(otherUnit);
        Localization::String& actorSummary =
            summary << GameCore::Unit::CManager::GetOwnerCivilizationAdjective(pkUnit);
        actorSummary << GameCore::Unit::CManager::GetTypeName(pkUnit) << 0;
        GameCore::Reporting::Notification::Send(
            otherUnit->GetOwner(), GameCore::Reporting::Notification::Type(0x3f11d594u),
            pkUnit->GetLocation(), message, summary);

        player.EditReligion().ApplyReligiousCombatImpact(
            GameCore::ReligionTypes(-1), otherUnit->GetReligion().GetReligionType(),
            pkUnit->GetLocation(), pkUnit->GetOwner(), true);
        if (religion->IsAnyoneCondemns()) {
            GameCore::Player::Congress::Edit(player.GetID()).ChangeDiplomaticFavor(
                religion->GetAnyoneCondemnsFavor(), GameCore::FavorChangeReason(1));
        }
    }
    pkUnit->FinishMoves();
    BaseHandler::Start(pkUnit, kCommand);
}

} // namespace GameCore::Unit::Commands::XP2
