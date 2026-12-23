#include "GameCore/Unit/Commands/CondemnHeretic.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Reporting/Functions.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d7f130
void CondemnHeretic::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d7f1b0
CondemnHeretic* CondemnHeretic::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_CondemnHeretic.cpp",
        29, 51, 0) CondemnHeretic();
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
    auto unitIt = units.begin();
    const auto unitEnd = units.end();
    int foreignReligionAtWar = 0;
    bool sameReligionAtWar = false;
    bool requiresWar = false;
    for (; unitIt != unitEnd; ++unitIt) {
        const auto& otherPlayer = GameCore::Context::Globals::GetPlayer(unitIt->GetOwner());
        auto* otherUnit = otherPlayer.GetUnits().Find(unitIt->GetID());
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
        const auto text = Localization::Lookup(
            "LOC_UNITCOMMAND_CONDEMN_HERETIC_REQUIRES_WAR_DECLARATION");
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
    }
    if (sameReligionAtWar) {
        const auto text = Localization::Lookup(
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
    const auto* game = GameCore::Context::Globals::GetGame();
    if (!plot || !map || !game) return;

    if (GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0xb6b48d9cu),
                                         pkUnit->GetX(), pkUnit->GetY());
    }

    const auto& units = map->GetUnits().GetUnits(plot->GetX(), plot->GetY(), 3);
    auto unitIt = units.begin();
    const auto unitEnd = units.end();
    for (; unitIt != unitEnd; ++unitIt) {
        auto& otherPlayer = GameCore::Context::Globals::GetPlayer(unitIt->GetOwner());
        auto* otherUnit = otherPlayer.GetUnits().Find(unitIt->GetID());
        if (!otherUnit) continue;
        if (otherUnit->GetOwner() == pkUnit->GetOwner()) continue;
        if (!player.IsAtWarWith(otherPlayer.GetID())) continue;
        if (otherUnit->GetReligion().GetReligionType() ==
            player.GetReligion().GetReligionTypeCreated()) continue;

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
