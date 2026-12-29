#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceCoordinates.inl"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_CondemnHeretic.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Commands/CondemnHeretic.cpp.h"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d7f130
void CondemnHeretic::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d7f1f0
CondemnHeretic::CondemnHeretic() {
    m_uiCommandTypeHash = Types::CONDEMN_HERETIC;
}

// Linux XP2 RVA 0x2d7f210
bool CondemnHeretic::CanStart(const GameCore::Unit::Instance* pkUnit,
                              const Command&,
                              bool bIsExclusionTest,
                              ResultsType* pkResults) {
    if (pkUnit->IsDelayedDeath()) return false;
    if (pkUnit->IsHuman() &&
        pkUnit->GetActivityType() != GameCore::UnitActivityTypes::ACTIVITY_AWAKE) return false;
    if (!pkUnit->CanMove()) return false;
    if (!pkUnit->IsCombat()) return false;
    if (pkUnit->GetDomain() == GameCore::DomainTypes::DOMAIN_AIR) return false;
    if (pkUnit->IsEmbarked()) return false;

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
    bool requiresWar = false;
    bool sameReligionAtWar = false;
    for (const auto& unitID : units) {
        const auto& otherPlayer = GameCore::Context::Globals::GetPlayer(unitID.GetOwner());
        auto* const otherUnit = otherPlayer.GetUnits().Find(unitID.GetID());
        if (!otherUnit) continue;
        if (otherUnit->GetOwner() == pkUnit->GetOwner()) continue;

        if (player.IsAtWarWith(otherPlayer.GetID())) {
            if (otherUnit->GetReligion().GetReligionType() !=
                player.GetReligion().GetReligionTypeCreated()) {
                ++foreignReligionAtWar;
            } else {
                sameReligionAtWar = true;
            }
        } else {
            requiresWar = true;
        }
    }

    if (foreignReligionAtWar > 0) return true;
    if (!pkResults) return false;
    if (requiresWar) {
        auto text = Localization::Lookup(
            "LOC_UNITCOMMAND_CONDEMN_HERETIC_REQUIRES_WAR_DECLARATION");
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
    }
    if (sameReligionAtWar) {
        auto text = Localization::Lookup(
            "LOC_UNITCOMMAND_CONDEMN_HERETIC_STARTED_THIS_RELIGION");
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
    }
    return false;
}

// Linux XP2 RVA 0x2d7f530
void CondemnHeretic::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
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
            if (!player.IsAtWarWith(otherPlayer.GetID())) continue;
            if (otherUnit->GetReligion().GetReligionType() ==
                player.GetReligion().GetReligionTypeCreated()) continue;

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
        }
    }
    pkUnit->FinishMoves();
    BaseHandler::Start(pkUnit, kCommand);
}

// Linux XP2 RVA 0x2d7f910
Request CondemnHeretic::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::CONDEMN_HERETIC);
    return request;
}

} // namespace GameCore::Unit::Commands
