#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/UnitCommands/XP2_Unit_Commands_CondemnHeretic.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

namespace GameCore::Unit::Commands::XP2 {

// Linux XP2 RVA 0x2d92770
void CondemnHeretic::Register() {
    Manager{}.Edit().Register(Create());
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
    const auto* const plot = pkUnit->GetPlot();
    const auto* const map = GameCore::Context::Globals::GetMap();
    if (!plot) return false;
    if (!map) return false;

    const auto& units = map->GetUnits().GetUnits(plot->GetX(), plot->GetY(), 3);
    if (units.empty()) return false;

    bool hasForeignUnit = false;
    for (const auto& unitID : units) {
        if (unitID.GetOwner() != pkUnit->GetOwner()) hasForeignUnit = true;
    }
    if (!hasForeignUnit) return false;
    if (bIsExclusionTest) return true;

    plot->IsWater();
    int foreignReligionAtWar = 0;
    bool banned = false;
    bool sameReligion = false;
    bool requiresWar = false;
    for (const auto& unitID : units) {
        const auto& otherPlayer = GameCore::Context::Globals::GetPlayer(unitID.GetOwner());
        auto* const otherUnit = otherPlayer.GetUnits().Find(unitID.GetID());
        if (!otherUnit) continue;
        if (otherUnit->GetOwner() == pkUnit->GetOwner()) continue;

        auto religionType = otherUnit->GetReligion().GetReligionType();
        const auto* religion = religionType == GameCore::ReligionTypes(-1)
            ? nullptr : GameCore::Game::Religion::Get().GetReligion(religionType);
        if (religionType == player.GetReligion().GetReligionTypeCreated()) {
            sameReligion = true;
        } else if (religion && religion->IsAnyoneCondemns()) {
            ++foreignReligionAtWar;
        } else if (religion && religion->IsCondemnProhibited()) {
            banned = true;
        } else if (player.IsAtWarWith(otherPlayer.GetID())) {
            ++foreignReligionAtWar;
        } else {
            requiresWar = true;
        }
    }

    if (foreignReligionAtWar > 0) return true;
    if (!pkResults) return false;
    if (banned) {
        auto text = Localization::Lookup(
            "LOC_UNITCOMMAND_CONDEMN_HERETIC_BANNED_WORLD_CONGRESS");
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
    }
    if (requiresWar) {
        auto text = Localization::Lookup(
            "LOC_UNITCOMMAND_CONDEMN_HERETIC_REQUIRES_WAR_DECLARATION");
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
    }
    if (sameReligion) {
        auto text = Localization::Lookup(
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
    auto* game = GameCore::Context::Globals::GetGame();
    if (!plot || !map || !game) return;

    if (GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        GameCore::Reporting::Event::Send(0xb6b48d9cu,
                                         pkUnit->GetX(), pkUnit->GetY());
    }

    const auto& mapUnits = map->GetUnits();
    const auto& units = mapUnits.GetUnits(plot->GetX(), plot->GetY(), 3);
    for (const auto& unitID : units) {
        const auto& otherPlayer = GameCore::Context::Globals::GetPlayer(unitID.GetOwner());
        auto* const otherUnit = otherPlayer.GetUnits().Find(unitID.GetID());
        if (otherUnit && otherUnit->GetOwner() != pkUnit->GetOwner()) {
            auto religionType = otherUnit->GetReligion().GetReligionType();
            const GameCore::Game::ReligionData* religion = nullptr;
            if (religionType != GameCore::ReligionTypes(-1)) {
                religion = GameCore::Game::Religion::Get().GetReligion(religionType);
            }
            if (!religion) continue;
            if (!religion->IsAnyoneCondemns() && !player.IsAtWarWith(otherPlayer.GetID())) continue;
            if (religionType == player.GetReligion().GetReligionTypeCreated()) continue;

            GameCore::Unit::Manager::Edit().Kill(otherUnit, true, pkUnit->GetOwner());

            Localization::String message;
            Localization::String summary;
            message = Localization::Lookup("LOC_NOTIFICATION_UNIT_DIED");
            summary = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_DEFENDING");
            summary << GameCore::Unit::CManager::GetOwnerCivilizationAdjective(otherUnit)
                    << GameCore::Unit::CManager::GetTypeName(otherUnit);
            summary << GameCore::Unit::CManager::GetOwnerCivilizationAdjective(pkUnit)
                    << GameCore::Unit::CManager::GetTypeName(pkUnit) << 0;
            GameCore::Reporting::Notification::Send(
                otherUnit->GetOwner(), 0x3f11d594u,
                pkUnit->GetLocation(), message, summary);

            player.EditReligion().ApplyReligiousCombatImpact(
                GameCore::ReligionTypes(-1), otherUnit->GetReligion().GetReligionType(),
                pkUnit->GetLocation(), pkUnit->GetOwner(), true);
            if (religion->IsAnyoneCondemns()) {
                GameCore::Player::Congress::Edit(player.GetID()).ChangeDiplomaticFavor(
                    religion->GetAnyoneCondemnsFavor(), GameCore::FavorChangeReason(1));
            }
        }
    }
    pkUnit->FinishMoves();
    BaseHandler::Start(pkUnit, kCommand);
}

// Linux XP2 RVA 0x2d927f0
CondemnHeretic* CondemnHeretic::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON_UNIT_COMMANDS("XP2_Unit_Commands_CondemnHeretic.cpp"),
        33, 51, 0) CondemnHeretic();
}

// Linux XP2 RVA 0x2d92860
CondemnHeretic::CondemnHeretic() {
    m_uiCommandTypeHash = Types::CONDEMN_HERETIC;
}

} // namespace GameCore::Unit::Commands::XP2
