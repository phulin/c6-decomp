#include "GameCore/AI/MayhemTracker.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"

// Linux XP2 RVA 0x2988a20
float GameCore::AI::MayhemTracker::GetMayhem() const {
    return m_currentMayhem;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20f46c0
MayhemTracker::MayhemTracker()
    : m_currentMayhem(0.0f) {}

// Linux XP2 RVA 0x20f5870
void MayhemTracker::LogCapture(const GameCore::Unit::Instance * attacker,
                               const GameCore::Unit::Instance * defender) {
    float newMayhem = static_cast<float>(
        Context::Globals::GetParameters()->MAYHEM_CAPTURE_CIVILIAN());
    m_currentMayhem += newMayhem;

    GameCore::Interfaces::ILogFile1 * log =
        Context::Globals::GetLogging()->GetLogFile(AI_MAYHEM_TRACKER);
    if (log) {
        log->Message("%d, %s, %d, %s, %d, %s, %2.1f, %3.1f",
            Context::Globals::GetGame()->GetCurrentGameTurn(), "Unit Capture",
            attacker->GetOwner(),
            Definitions::GetUnitDefinitions().At(static_cast<unsigned>(attacker->GetType()))->GetUnitType(),
            defender->GetOwner(),
            Definitions::GetUnitDefinitions().At(static_cast<unsigned>(defender->GetType()))->GetUnitType(),
            newMayhem, m_currentMayhem);
    }
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x20f46d0
MayhemTracker::~MayhemTracker() = default;

// Linux XP2 RVA 0x20f4d90
void MayhemTracker::LogDeath(const Unit::Instance* attacker, const District::Instance* deadDistrict,
                             PlayerTypes districtOwner) {
    const DistrictTypes districtType = deadDistrict->GetType();
    const bool isCity =
        Definitions::GetDistrictDefinitions().At(static_cast<uint>(districtType))->IsCityCenter();
    float mayhem = isCity ? Context::Globals::GetParameters()->MAYHEM_CITY_DEATH()
                          : Context::Globals::GetParameters()->MAYHEM_DISTRICT_DEATH();
    const char* description = "District Death";
    if (attacker->IsBarbarian()) {
        mayhem = isCity ? Context::Globals::GetParameters()->MAYHEM_CITY_DEATH_WITH_BARBARIANS()
                        : Context::Globals::GetParameters()->MAYHEM_DISTRICT_DEATH_WITH_BARBARIANS();
        description = "Barb District Death";
    }
    m_currentMayhem += mayhem;

    if (Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0x4be7ead8u))
        log->Message("%d, %s, %d, %s, %d, %s, %2.1f, %3.1f", Context::Globals::GetGame()->GetCurrentGameTurn(),
                     description, attacker->GetOwner(),
                     Definitions::GetUnitDefinitions().At(static_cast<uint>(attacker->GetType()))->GetUnitType(),
                     districtOwner,
                     Definitions::GetDistrictDefinitions()
                         .At(static_cast<uint>(deadDistrict->GetType()))->GetDistrictType(),
                     mayhem, m_currentMayhem);
}

// Linux XP2 RVA 0x20f4f30
void MayhemTracker::LogCombatEvent(const Unit::Instance* attacker, const Unit::Instance* defender) {
    float mayhem = Context::Globals::GetParameters()->MAYHEM_UNIT_COMBAT();
    const char* description = "Combat";
    if (attacker->IsBarbarian() || defender->IsBarbarian()) {
        mayhem = Context::Globals::GetParameters()->MAYHEM_UNIT_COMBAT_WITH_BARBARIANS();
        description = "Barb Combat";
    }
    m_currentMayhem += mayhem;

    if (Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0x4be7ead8u))
        log->Message("%d, %s, %d, %s, %d, %s, %2.1f, %3.1f", Context::Globals::GetGame()->GetCurrentGameTurn(),
                     description, attacker->GetOwner(),
                     Definitions::GetUnitDefinitions().At(static_cast<uint>(attacker->GetType()))->GetUnitType(),
                     defender->GetOwner(),
                     Definitions::GetUnitDefinitions().At(static_cast<uint>(defender->GetType()))->GetUnitType(),
                     mayhem, m_currentMayhem);
}

// Linux XP2 RVA 0x20f52f0
void MayhemTracker::LogPlayerDestruction(GameCore::Player::Instance * player) {
    float newMayhem = Context::Globals::GetParameters()->MAYHEM_PLAYER_DESTROYED();
    if (player->IsBarbarian())
        return;
    m_currentMayhem += newMayhem;

    GameCore::Interfaces::ILogFile1 * log =
        Context::Globals::GetLogging()->GetLogFile(AI_MAYHEM_TRACKER);
    if (log) {
        log->Message("%d, %s, %d, %s, %s, %s, %2.1f, %3.1f",
            Context::Globals::GetGame()->GetCurrentGameTurn(),
            "Player Destroyed", player->GetID(), "", "", "",
            newMayhem, m_currentMayhem);
    }
}

// Linux XP2 RVA 0x20f53c0
void MayhemTracker::LogPeace(const Player::Instance* team1, const Player::Instance* team2) {
    const float mayhem = Context::Globals::GetParameters()->MAYHEM_PEACE();
    if (team1->IsBarbarian() || team2->IsBarbarian()) return;
    m_currentMayhem += mayhem;

    if (Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0x4be7ead8u))
        log->Message("%d, %s, %d, %s, %d, %s, %2.1f, %3.1f", Context::Globals::GetGame()->GetCurrentGameTurn(),
                     "Make peace", team1->GetID(), "", team2->GetID(), "", mayhem, m_currentMayhem);
}

// Linux XP2 RVA 0x20f5790
void MayhemTracker::LogDenouncement(const GameCore::Player::Instance * team1,
                                    const GameCore::Player::Instance * team2) {
    float newMayhem = static_cast<float>(
        Context::Globals::GetParameters()->MAYHEM_DENOUNCEMENT());
    m_currentMayhem += newMayhem;

    GameCore::Interfaces::ILogFile1 * log =
        Context::Globals::GetLogging()->GetLogFile(AI_MAYHEM_TRACKER);
    if (log) {
        log->Message("%d, %s, %d, %s, %d, %s, %2.1f, %3.1f",
            Context::Globals::GetGame()->GetCurrentGameTurn(),
            "Denounce Player", team1->GetID(), "", team2->GetID(), "",
            newMayhem, m_currentMayhem);
    }
}

// Linux XP2 RVA 0x20f54c0
void MayhemTracker::LogBuildingPillageEvent(const GameCore::City::Instance * city,
                                            GameCore::BuildingTypes building) {
    float newMayhem = Context::Globals::GetParameters()->MAYHEM_BUILDING_PILLAGED();
    m_currentMayhem += newMayhem;

    GameCore::Interfaces::ILogFile1 * log =
        Context::Globals::GetLogging()->GetLogFile(AI_MAYHEM_TRACKER);
    if (log) {
        log->Message("%d, %s, %d, %s, %d, %s, %2.1f, %3.1f",
            Context::Globals::GetGame()->GetCurrentGameTurn(),
            "Building Pillaged", -1, "", city->GetOwner(),
            Definitions::GetBuildingDefinitions().At(static_cast<unsigned>(building))->GetBuildingType(),
            newMayhem, m_currentMayhem);
    }
}

// Linux XP2 RVA 0x20f56a0
void MayhemTracker::LogPillageEvent(GameCore::Map::Plot::Instance * plot,
                                    GameCore::ImprovementTypes improvement) {
    float newMayhem = Context::Globals::GetParameters()->MAYHEM_IMPROVEMENT_PILLAGED();
    m_currentMayhem += newMayhem;

    GameCore::Interfaces::ILogFile1 * log =
        Context::Globals::GetLogging()->GetLogFile(AI_MAYHEM_TRACKER);
    if (log) {
        log->Message("%d, %s, %d, %s, %d, %s, %2.1f, %3.1f",
            Context::Globals::GetGame()->GetCurrentGameTurn(),
            "Improvement Pillaged", -1, "", plot->GetOwner(),
            Definitions::GetImprovementDefinitions().At(static_cast<unsigned>(improvement))->GetImprovementType(),
            newMayhem, m_currentMayhem);
    }
}

// Linux XP2 RVA 0x20f55b0
void MayhemTracker::LogDistrictPillageEvent(const GameCore::District::Instance * district) {
    float newMayhem = Context::Globals::GetParameters()->MAYHEM_BUILDING_PILLAGED();
    m_currentMayhem += newMayhem;

    GameCore::Interfaces::ILogFile1 * log =
        Context::Globals::GetLogging()->GetLogFile(AI_MAYHEM_TRACKER);
    if (log) {
        log->Message("%d, %s, %d, %s, %d, %s, %2.1f, %3.1f",
            Context::Globals::GetGame()->GetCurrentGameTurn(),
            "District Pillaged", -1, "", district->GetOwner(),
            Definitions::GetDistrictDefinitions().At(static_cast<unsigned>(district->GetType()))->GetDistrictType(),
            newMayhem, m_currentMayhem);
    }
}

// Linux XP2 RVA 0x20f51d0
void MayhemTracker::LogWarDeclaration(const GameCore::Player::Instance * attacker,
                                      const GameCore::Player::Instance * defender,
                                      GameCore::WarTypes warType) {
    float newMayhem = static_cast<float>(
        Context::Globals::GetParameters()->MAYHEM_DECLARATION_OF_WAR());
    if (attacker->IsBarbarian() || defender->IsBarbarian())
        return;
    if (static_cast<unsigned>(warType) == 0x4396d725u)
        newMayhem += newMayhem;
    else if (static_cast<unsigned>(warType) == 0x73b8c966u)
        newMayhem *= 0.5f;
    m_currentMayhem += newMayhem;

    GameCore::Interfaces::ILogFile1 * log =
        Context::Globals::GetLogging()->GetLogFile(AI_MAYHEM_TRACKER);
    if (log) {
        log->Message("%d, %s, %d, %s, %d, %s, %2.1f, %3.1f",
            Context::Globals::GetGame()->GetCurrentGameTurn(),
            "Declare war", attacker->GetID(), "", defender->GetID(), "",
            newMayhem, m_currentMayhem);
    }
}

// Linux XP2 RVA 0x20f4c60
void MayhemTracker::LogDeath(const GameCore::District::Instance * attacker,
                             const GameCore::Unit::Instance * deadUnit) {
    float newMayhem = Context::Globals::GetParameters()->MAYHEM_UNIT_DEATH();
    m_currentMayhem += newMayhem;

    GameCore::Interfaces::ILogFile1 * log =
        Context::Globals::GetLogging()->GetLogFile(AI_MAYHEM_TRACKER);
    if (log) {
        log->Message("%d, %s, %d, %s, %d, %s, %2.1f, %3.1f",
            Context::Globals::GetGame()->GetCurrentGameTurn(), "Death",
            attacker->GetOwner(),
            Definitions::GetDistrictDefinitions().At(static_cast<unsigned>(attacker->GetType()))->GetDistrictType(),
            deadUnit->GetOwner(),
            Definitions::GetUnitDefinitions().At(static_cast<unsigned>(deadUnit->GetType()))->GetUnitType(),
            newMayhem, m_currentMayhem);
    }
}

// Linux XP2 RVA 0x20f4af0
void MayhemTracker::LogDeath(const GameCore::Unit::Instance * attacker,
                             const GameCore::Unit::Instance * deadDefender) {
    float newMayhem = Context::Globals::GetParameters()->MAYHEM_UNIT_DEATH();
    bool involvesBarbarians = attacker->IsBarbarian() || deadDefender->IsBarbarian();
    const char * deathType = involvesBarbarians ? "Barb Death" : "Death";
    if (involvesBarbarians)
        newMayhem = Context::Globals::GetParameters()->MAYHEM_UNIT_DEATH_WITH_BARBARIANS();
    m_currentMayhem += newMayhem;

    GameCore::Interfaces::ILogFile1 * log =
        Context::Globals::GetLogging()->GetLogFile(AI_MAYHEM_TRACKER);
    if (log) {
        log->Message("%d, %s, %d, %s, %d, %s, %2.1f, %3.1f",
            Context::Globals::GetGame()->GetCurrentGameTurn(), deathType,
            attacker->GetOwner(),
            Definitions::GetUnitDefinitions().At(static_cast<unsigned>(attacker->GetType()))->GetUnitType(),
            deadDefender->GetOwner(),
            Definitions::GetUnitDefinitions().At(static_cast<unsigned>(deadDefender->GetType()))->GetUnitType(),
            newMayhem, m_currentMayhem);
    }
}

// Linux XP2 RVA 0x20f4750
void MayhemTracker::LogCombatEvent(const GameCore::Combat::Results & results) {
    using GameCore::Combat::CombatMemberTypes;
    bool involvesBarbarians;
    float newMayhem = Context::Globals::GetParameters()->MAYHEM_UNIT_COMBAT();
    const GameCore::Unit::Instance * attackingUnit =
        results.GetUnit(static_cast<CombatMemberTypes>(0));
    const GameCore::Unit::Instance * defendingUnit =
        results.GetUnit(static_cast<CombatMemberTypes>(1));
    const GameCore::Unit::Instance * interceptorUnit =
        results.GetUnit(static_cast<CombatMemberTypes>(2));
    const GameCore::District::Instance * attackingDistrict =
        results.GetDistrict(static_cast<CombatMemberTypes>(0));
    const GameCore::District::Instance * defendingDistrict =
        results.GetDistrict(static_cast<CombatMemberTypes>(1));

    GameCore::PlayerTypes attackingPlayer;
    if (attackingUnit)
        attackingPlayer = attackingUnit->GetOwner();
    else
        attackingPlayer = attackingDistrict->GetOwner();

    GameCore::PlayerTypes defendingPlayer;
    if (defendingUnit) {
        defendingPlayer = defendingUnit->GetOwner();
    } else if (defendingDistrict) {
        defendingPlayer =
            results.GetCombatMember(static_cast<CombatMemberTypes>(1))->GetPlayer();
    } else {
        const GameCore::Map::Plot::Instance * plot =
            Context::Globals::GetMap()->GetPlot(results.GetLocation());
        defendingPlayer = plot ? plot->GetOwner() : static_cast<GameCore::PlayerTypes>(-1);
    }

    involvesBarbarians =
        GameCore::Player::Manager::GetInstance().IsBarbarian(attackingPlayer)
        || GameCore::Player::Manager::GetInstance().IsBarbarian(defendingPlayer);
    const char * combatType = "Combat";
    if (involvesBarbarians) {
        newMayhem =
            Context::Globals::GetParameters()->MAYHEM_UNIT_COMBAT_WITH_BARBARIANS();
        combatType = "Barb Combat";
    }
    m_currentMayhem += newMayhem;

    GameCore::Interfaces::ILogFile1 * log =
        Context::Globals::GetLogging()->GetLogFile(AI_MAYHEM_TRACKER);
    if (log) {
        log->Message("%d, %s, %d, %s, %d, %s, %2.1f, %3.1f",
            Context::Globals::GetGame()->GetCurrentGameTurn(), combatType,
            attackingPlayer,
            attackingUnit
                ? Definitions::GetUnitDefinitions()
                    .At(static_cast<unsigned>(attackingUnit->GetType()))->GetUnitType()
                : "District",
            defendingPlayer,
            defendingUnit
                ? Definitions::GetUnitDefinitions()
                    .At(static_cast<unsigned>(defendingUnit->GetType()))->GetUnitType()
                : "District",
            newMayhem, m_currentMayhem);
    }

    if (attackingUnit && defendingUnit) {
        if (defendingUnit->IsDead())
            LogDeath(attackingUnit, defendingUnit);
        else if (attackingUnit->IsDead())
            LogDeath(defendingUnit, attackingUnit);
    } else if (defendingUnit && attackingDistrict) {
        if (defendingUnit->IsDead())
            LogDeath(attackingDistrict, defendingUnit);
        else if (attackingDistrict->HasMaxDamage())
            LogDeath(defendingUnit, attackingDistrict, defendingPlayer);
    } else if (attackingUnit && defendingDistrict) {
        if (defendingDistrict->HasMaxDamage())
            LogDeath(attackingUnit, defendingDistrict, defendingPlayer);
        else if (attackingUnit->IsDead())
            LogDeath(defendingDistrict, attackingUnit);
    }

    (void) interceptorUnit;
}

// Linux XP2 RVA 0x20f4660
AutoVariableString MayhemTracker::toString() const {
    AutoVariableString text;
    text.reserve(0x10);
    text.sprintf("Mayhem: %d", m_currentMayhem);
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x20f4610
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::MayhemTracker & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
