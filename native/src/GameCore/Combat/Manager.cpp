#include "GameCore/Combat/Results.inl"
#include "GameCore/Combat/Member.inl"
#include "FixedPointT.inl"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Manager.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Map/CityContainer.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/LayeredPlotCoord.hpp"
#include "GameCore/Rules/Movement/Functions.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/DistrictCollection.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/EraReference.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/ImprovementCollection.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/ProjectCollection.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatPersonClassCollection.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/CulturalIdentity.hpp"
#include "GameCore/Player/Eras.hpp"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Improvements.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "GameCore/Events/EventTypes.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Reporting/Status/Functions.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "Localization/Functions.hpp"
#include "GameCore/Rules/Combat/Functions.hpp"
#include "GameCore/Rules/Combat/Instance.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include <climits>
#include <cstring>
#include "GameCore/Combat/CHECK_OPTIONS.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitCollection.hpp"
#include "GameCore/Definition/UnitRetreat_XP1.hpp"
#include "GameCore/Definition/UnitRetreat_XP1Collection.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/UnitContainer.inl"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "Types/Vector.inl"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Map/Hexspace/Direction.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/InitializationParameters.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/GlobalAi.inl"
#include "GameCore/AI/MayhemTracker.hpp"
#include "GameCore/Definition/UnitCapture.hpp"
#include "GameCore/RelicSource.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "Localization/String.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Combat/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Context/Parameters.inl"
#include "GameCore/Game/GlobalParameters.inl"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/CombatProposals.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameCore/Map/ComponentIDFixedVector.hpp"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/IInstance.inl"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/UnitActivityTypes.hpp"
#include "GameCore/Game/Stats.hpp"
#include "Data/TypedVariantMap.hpp"

// Instantiate the unit damage read before the combat result methods.
template const int& FAutoVariable<int, GameCore::Unit::Instance>::get() const;

namespace GameCore::AI {
extern AiEvent AI_EVENT_UNIT_CAPTURED;
}

namespace GameCore {
extern YieldTypes YIELD_CULTURE, YIELD_FAITH, YIELD_GOLD, YIELD_SCIENCE;
}

// Linux XP2 RVA 0x28c9780
void GameCore::Combat::Manager::Uninitialize() {
}

namespace GameCore::Combat {

static void ResolveInterceptorKilledByAttacker(Unit::Instance* pkAttacker,
        Unit::Instance* pkInterceptor, const Results& kResults, uint uiParentEventID) {
    const int iAttackerDamage = kResults.GetDamageFrom(MEMBER_INTERCEPTOR);
    const int iInterceptorDamage = kResults.GetDamageTo(MEMBER_INTERCEPTOR);
    Reporting::Event::Send(Reporting::Event::Type(0x754cbd1bu),
        pkInterceptor->GetComponentID(), pkAttacker->GetComponentID());

    RelicSource eRelicSource = pkInterceptor->GetReligion().IsRelicUponDeath();
    if (eRelicSource == RelicSource::RELIC_SOURCE_GOVERNOR)
        Context::Globals::EditPlayer(pkInterceptor->GetOwner()).EditReligion().CreateRelic(
            pkInterceptor->GetLocation(), eRelicSource);

    Localization::String szString;
    {
        const Localization::String szLookup =
            Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DESTROYED_ENEMY");
        szString = szLookup;
    }
    szString << Unit::CManager::GetTypeName(pkAttacker) << iAttackerDamage
        << Unit::CManager::GetTypeName(pkInterceptor);
    Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);

    {
        const Localization::String szLookup =
            Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_INTERCEPTING");
        szString = szLookup;
    }
    szString << Unit::CManager::GetOwnerCivilizationAdjective(pkInterceptor)
        << Unit::CManager::GetTypeName(pkInterceptor) << iInterceptorDamage;
    szString << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
        << Unit::CManager::GetTypeName(pkAttacker) << iAttackerDamage;
    Reporting::Status::Send(uiParentEventID, pkInterceptor->GetOwner(), szString);
    SendUnitDeathNotification(pkInterceptor, pkAttacker, kResults.GetLocation(), szString);
}

static void ResolveAttackerKilledByInterceptor(Unit::Instance* pkAttacker,
        Unit::Instance* pkInterceptor, const Results& kResults, uint uiParentEventID) {
    const int iInterceptorDamage = kResults.GetDamageTo(MEMBER_INTERCEPTOR);
    RelicSource eRelicSource = pkAttacker->GetReligion().IsRelicUponDeath();
    if (eRelicSource == RelicSource::RELIC_SOURCE_GOVERNOR)
        Context::Globals::EditPlayer(pkAttacker->GetOwner()).EditReligion().CreateRelic(
            pkAttacker->GetLocation(), eRelicSource);

    Reporting::Event::Send(Reporting::Event::Type(0x754cbd1bu),
        pkAttacker->GetComponentID(), pkInterceptor->GetComponentID());
    Localization::String szString;
    {
        const Localization::String szLookup =
            Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_ATTACKING_INTERCEPTED");
        szString = szLookup;
    }
    szString << Unit::CManager::GetTypeName(pkAttacker)
        << Unit::CManager::GetTypeName(pkInterceptor) << iInterceptorDamage;
    Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);
    SendUnitDeathNotification(pkAttacker, pkInterceptor, kResults.GetLocation(), szString);

    {
        const Localization::String szLookup = Localization::Lookup("LOC_COMBAT_YOU_KILLED_ENEMY_UNIT");
        szString = szLookup;
    }
    szString << Unit::CManager::GetOwnerCivilizationAdjective(pkInterceptor)
        << Unit::CManager::GetTypeName(pkInterceptor);
    szString << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
        << Unit::CManager::GetTypeName(pkAttacker);
    szString << iInterceptorDamage;
    Reporting::Status::Send(uiParentEventID, pkInterceptor->GetOwner(), szString);
}

static void ResolveNonFatalAttackerInterception(Unit::Instance* pkAttacker,
        Unit::Instance* pkInterceptor, const Results& kResults, uint uiParentEventID) {
    const int iAttackerDamage = kResults.GetDamageFrom(MEMBER_INTERCEPTOR);
    const int iInterceptorDamage = kResults.GetDamageTo(MEMBER_INTERCEPTOR);
    Localization::String szStringAttacker;
    Localization::String szStringInterceptor;

    {
        const Localization::String szLookup =
            Localization::Lookup("LOC_COMBAT_YOUR_UNIT_WITHDREW_INTERCEPTED");
        szStringAttacker = szLookup;
    }
    szStringAttacker << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
        << Unit::CManager::GetTypeName(pkAttacker) << iAttackerDamage;
    szStringAttacker << Unit::CManager::GetOwnerCivilizationAdjective(pkInterceptor)
        << Unit::CManager::GetTypeName(pkInterceptor) << iInterceptorDamage;
    Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szStringAttacker);

    {
        const Localization::String szLookup =
            Localization::Lookup("LOC_COMBAT_ENEMY_UNIT_WITHDREW_INTERCEPTING");
        szStringInterceptor = szLookup;
    }
    szStringInterceptor << Unit::CManager::GetTypeName(pkInterceptor) << iAttackerDamage
        << Unit::CManager::GetTypeName(pkAttacker) << iInterceptorDamage;
    Reporting::Status::Send(uiParentEventID, pkInterceptor->GetOwner(), szStringInterceptor);

    if (Context::Globals::GetConfiguration()->IsAnyMultiplayer()) {
        Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_UNIT_ATTACKED_MESSAGE");
        Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_UNIT_ATTACKED_SUMMARY");
        szSummary << Unit::CManager::GetTypeName(pkInterceptor)
            << Context::Globals::GetPlayer(pkAttacker->GetOwner()).GetCivilizationDescription();
        Reporting::Notification::Send(pkInterceptor->GetOwner(),
            Reporting::Notification::Type(0x1ed7d191u), pkInterceptor->GetLocation(),
            szMessage, szSummary);
    }
}

// Linux XP2 RVA 0x28dc2f0
static void ResolveAttackerKilledByAntiAir(Unit::Instance* pkAttacker,
        Unit::Instance* pkAntiAir, const Results& kResults, uint uiParentEventID) {
    RelicSource eRelicSource = pkAttacker->GetReligion().IsRelicUponDeath();
    if (eRelicSource == RelicSource::RELIC_SOURCE_GOVERNOR)
        Context::Globals::EditPlayer(pkAttacker->GetOwner()).EditReligion().CreateRelic(
            pkAttacker->GetLocation(), eRelicSource);

    Reporting::Event::Send(Reporting::Event::Type(0x754cbd1bu),
        pkAttacker->GetComponentID(), pkAntiAir->GetComponentID());
    Localization::String szStringAttacker;
    Localization::String szStringAntiAir;
    {
        const Localization::String szLookup =
            Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_ATTACKING_ANTI_AIR");
        szStringAttacker = szLookup;
    }
    szStringAttacker << Unit::CManager::GetTypeName(pkAttacker)
        << Unit::CManager::GetTypeName(pkAntiAir);
    Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szStringAttacker);
    SendUnitDeathNotification(pkAttacker, pkAntiAir, kResults.GetLocation(), szStringAttacker);

    {
        const Localization::String szLookup = Localization::Lookup("LOC_COMBAT_YOU_KILLED_ENEMY_UNIT");
        szStringAntiAir = szLookup;
    }
    szStringAntiAir << Unit::CManager::GetOwnerCivilizationAdjective(pkAntiAir)
        << Unit::CManager::GetTypeName(pkAntiAir);
    szStringAntiAir << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
        << Unit::CManager::GetTypeName(pkAttacker);
    szStringAntiAir << kResults.GetDamageTo(MEMBER_ANTI_AIR);
    Reporting::Status::Send(uiParentEventID, pkAntiAir->GetOwner(), szStringAntiAir);

    if (Context::Globals::GetConfiguration()->IsAnyMultiplayer()) {
        Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_UNIT_ATTACKED_MESSAGE");
        Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_UNIT_ATTACKED_SUMMARY");
        szSummary << Unit::CManager::GetTypeName(pkAntiAir)
            << Context::Globals::GetPlayer(pkAttacker->GetOwner()).GetCivilizationDescription();
        Reporting::Notification::Send(pkAntiAir->GetOwner(),
            Reporting::Notification::Type(0x1ed7d191u), pkAntiAir->GetLocation(),
            szMessage, szSummary);
    }
}

static void ResolveNonFatalAttackerAntiAir(Unit::Instance* pkAttacker,
        Unit::Instance* pkAntiAir, const Results& kResults, uint uiParentEventID) {
    Localization::String szStringAttacker;
    {
        const Localization::String szLookup =
            Localization::Lookup("LOC_COMBAT_YOUR_UNIT_WITHDREW_ANTI_AIR");
        szStringAttacker = szLookup;
    }
    szStringAttacker << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
        << Unit::CManager::GetTypeName(pkAttacker)
        << kResults.GetDamageFrom(MEMBER_ANTI_AIR);
    szStringAttacker << Unit::CManager::GetOwnerCivilizationAdjective(pkAntiAir)
        << Unit::CManager::GetTypeName(pkAntiAir);
    szStringAttacker << Unit::CManager::GetTypeName(pkAttacker)
        << Unit::CManager::GetTypeName(pkAntiAir)
        << kResults.GetDamageFrom(MEMBER_ANTI_AIR);
    Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szStringAttacker);

    Localization::String szStringAntiAir;
    {
        const Localization::String szLookup =
            Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DAMAGED_ENEMY");
        szStringAntiAir = szLookup;
    }
    szStringAntiAir << Unit::CManager::GetTypeName(pkAntiAir)
        << Unit::CManager::GetTypeName(pkAttacker)
        << kResults.GetDamageFrom(MEMBER_ANTI_AIR);
    Reporting::Status::Send(uiParentEventID, pkAntiAir->GetOwner(), szStringAntiAir);

    if (Context::Globals::GetConfiguration()->IsAnyMultiplayer()) {
        Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_UNIT_ATTACKED_MESSAGE");
        Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_UNIT_ATTACKED_SUMMARY");
        szSummary << Unit::CManager::GetTypeName(pkAntiAir)
            << Context::Globals::GetPlayer(pkAttacker->GetOwner()).GetCivilizationDescription();
        Reporting::Notification::Send(pkAntiAir->GetOwner(),
            Reporting::Notification::Type(0x1ed7d191u), pkAntiAir->GetLocation(),
            szMessage, szSummary);
    }
}

// Linux XP2 RVA 0x28c9750
void Manager::Initialize(Game::Instance* pkGame) {
    (void)pkGame;
    Context::Globals::GetLogging()->SetLogFileName(
        COMBAT_LOGGING, L"CombatLog.csv", 0,
        "Game Turn, Attacking Civ, DefendingCiv, AttackerObjType, DefenderObjType, Attacker Type, Defender Type, AttackerID, DefenderID, AttackerStr, DefenderStr, AttackerStrMod, DefenderStrMod, AttackerDmg, DefenderDmg");
}

// Linux XP2 RVA 0x28c9790
bool Manager::AttackInto(Unit::Instance* pkAttacker, const PlotCoord& kLocation,
        bool* bAttackerTeleported) {
    Results kCombatResults;
    CombatTypes eCombatType = CombatTypes::COMBAT_MELEE;
    Unit::Instance* pkDefender = nullptr;
    District::Instance* pkDistrict = nullptr;

    if (pkAttacker->GetReligion().GetReligiousStrength() > 0) {
        pkDefender = GetBestReligiousDefender(kLocation, PlayerTypes::NO_PLAYER,
            pkAttacker->GetOwner(), pkAttacker, CAN_BE_NON_COMBAT);
        if (pkDefender) eCombatType = CombatTypes::COMBAT_RELIGIOUS;
    }

    if (!pkDefender)
        pkDistrict = GetEnemyDefensibleDistrict(kLocation, pkAttacker->GetOwner());
    if (!pkDefender && !pkDistrict) {
        const bool bCanAttackAir = Rules::Combat::Get().CanAttackDomain(
            pkAttacker, DomainTypes::DOMAIN_AIR, 0);
        const uint uiOptions = MUST_BE_AT_WAR | CAN_BE_NON_COMBAT |
            (bCanAttackAir ? 0u : static_cast<uint>(MUST_NOT_BE_AIR_UNIT));
        pkDefender = GetBestDefender(kLocation, PlayerTypes::NO_PLAYER, pkAttacker->GetOwner(),
            pkAttacker, uiOptions);
        if (!pkDefender) return false;
    }

    if (pkDefender) {
        Unit::Operations::Manager::Edit().SetAutomateType(pkDefender, UnitAutomateTypes::NO_AUTOMATE);
        if (!GenerateCombatResults(eCombatType, pkAttacker, pkDefender, &kCombatResults, 0))
            return false;
    } else {
        eCombatType = CombatTypes::COMBAT_MELEE;
        if (!GenerateCombatResults(eCombatType, pkAttacker, pkDistrict, &kCombatResults, 0))
            return false;
    }

    if (pkDefender && !pkDefender->IsCombat() && eCombatType != CombatTypes::COMBAT_RELIGIOUS) {
        pkAttacker->SetFortifyTurns(0);
        Unit::Operations::Manager::Edit().Clear(pkAttacker);
        if (TryCaptureUnit(pkDefender, pkAttacker, kLocation, UnitTypes::NO_UNIT,
                false, Player::CityID()) == CaptureResultTypes::CAPTURE_RESULT_FAILED) {
            const RelicSource eRelicSource = pkDefender->GetReligion().IsRelicUponDeath();
            if (eRelicSource != RelicSource::NO_RELIC_SOURCE)
                Context::Globals::EditPlayer(pkDefender->GetOwner()).EditReligion().CreateRelic(
                    pkDefender->GetLocation(), eRelicSource);
            Unit::Manager::Edit().ChangeDamage(pkDefender,
                Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS(), pkAttacker->GetOwner());
            const uint uiEventID = Reporting::Event::Send(Reporting::Event::Type(0x754cbd1bu),
                pkDefender->GetComponentID(), pkAttacker->GetComponentID());
            Localization::String szMessage;
            {
                const Localization::String szLookup =
                    Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DESTROYED_ENEMY");
                szMessage = szLookup;
            }
            szMessage << Unit::CManager::GetTypeName(pkAttacker);
            szMessage << 0;
            szMessage << Unit::CManager::GetTypeName(pkDefender);
            Reporting::Status::Send(uiEventID, pkAttacker->GetOwner(), szMessage);
            {
                const Localization::String szLookup =
                    Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_DEFENDING");
                szMessage = szLookup;
            }
            szMessage << Unit::CManager::GetOwnerCivilizationAdjective(pkDefender);
            szMessage << Unit::CManager::GetTypeName(pkDefender);
            szMessage << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker);
            szMessage << Unit::CManager::GetTypeName(pkAttacker);
            szMessage << 0;
            Reporting::Status::Send(uiEventID, pkDefender->GetOwner(), szMessage);
            SendUnitDeathNotification(pkDefender, pkAttacker, kCombatResults.GetLocation(), szMessage);
            AwardPostCombatEffects(kCombatResults);
        }
        Unit::Placement::IsValidLocation(pkAttacker->GetFormation(), kLocation,
            1, nullptr, INT_MAX, {});
        const auto& plotUnits = Context::Globals::GetMap()->GetUnits().GetUnits(
            kLocation, pkAttacker->GetLocationLayer());
        if (!Unit::Placement::HasVisibleEnemyUnit(pkAttacker->GetFormation(), plotUnits))
            Formation::Movement::MoveTo(pkAttacker->EditFormation(), kLocation, 0);
        return true;
    }

    pkAttacker->SetFortifyTurns(0);
    Unit::Operations::Manager::Edit().Clear(pkAttacker);
    Unit::Placement::CompleteMovement(pkAttacker);
    ResolveCombat(kCombatResults);
    const auto* attackerMember = kCombatResults.GetCombatMember(MEMBER_ATTACKER);
    if (bAttackerTeleported && attackerMember &&
        attackerMember->GetFlag(Member::FLAG_WOULD_HAVE_DIED))
        *bAttackerTeleported = true;
    return true;
}

// Linux XP2 RVA 0x28cc2b0
bool Manager::AttackInto(Unit::Instance* pkUnit, int iX, int iY, bool* bAttackerTeleported) {
    return AttackInto(pkUnit, PlotCoord(iX, iY), bAttackerTeleported);
}

// Linux XP2 RVA 0x28cc2f0
bool Manager::AttackInto(Unit::Instance* pkUnit, const Map::Plot::Instance* pkPlot, bool* bAttackerTeleported) {
    return pkPlot && AttackInto(pkUnit, pkPlot->GetLocation(), bAttackerTeleported);
}

// Linux XP2 RVA 0x28cc530
bool Manager::TestAttackInto(const Unit::Instance* pkUnit, int iX, int iY) {
    return TestAttackInto(pkUnit, PlotCoord(iX, iY));
}

// Linux XP2 RVA 0x28cc560
bool Manager::TestAttackInto(const Unit::Instance* pkUnit, const Map::Plot::Instance* pkPlot) {
    if (!pkPlot) return false;
    const int x = pkPlot->GetX();
    return TestAttackInto(pkUnit, x, pkPlot->GetY());
}

// Linux XP2 RVA 0x28cca30
bool Manager::RangedAttackInto(Unit::Instance* pkUnit, int iX, int iY) {
    return RangedAttackInto(pkUnit, PlotCoord(iX, iY));
}

// Linux XP2 RVA 0x28cca60
bool Manager::RangedAttackInto(Unit::Instance* pkUnit, const Map::Plot::Instance* pkPlot) {
    return pkPlot && RangedAttackInto(pkUnit, pkPlot->GetLocation());
}

// Linux XP2 RVA 0x28cd070
bool Manager::TestRangedAttackInto(const Unit::Instance* pkUnit, int iX, int iY) {
    return TestRangedAttackInto(pkUnit, PlotCoord(iX, iY));
}

// Linux XP2 RVA 0x28cd0a0
bool Manager::TestRangedAttackInto(const Unit::Instance* pkUnit, const Map::Plot::Instance* pkPlot) {
    if (!pkPlot) return false;
    const int x = pkPlot->GetX();
    return TestRangedAttackInto(pkUnit, x, pkPlot->GetY());
}

// Linux XP2 RVA 0x28ce200
bool Manager::AirAttackInto(Unit::Instance* pkUnit, int iX, int iY) {
    return AirAttackInto(pkUnit, PlotCoord(iX, iY));
}

// Linux XP2 RVA 0x28ce230
bool Manager::AirAttackInto(Unit::Instance* pkUnit, const Map::Plot::Instance* pkPlot) {
    return pkPlot && AirAttackInto(pkUnit, pkPlot->GetLocation());
}

// Linux XP2 RVA 0x28ce960
bool Manager::WMDStrikeInto(Unit::Instance* pkUnit, int iX, int iY, WMDTypes eWMD) {
    return WMDStrikeInto(pkUnit, PlotCoord(iX, iY), eWMD);
}

// Linux XP2 RVA 0x28ce990
bool Manager::WMDStrikeInto(Unit::Instance* pkUnit, const Map::Plot::Instance* pkPlot, WMDTypes eWMD) {
    return pkPlot && WMDStrikeInto(pkUnit, pkPlot->GetLocation(), eWMD);
}

// Linux XP2 RVA 0x28ce3a0
bool Manager::TestAirAttackInto(const Unit::Instance* pkUnit, int iX, int iY) {
    return TestAirAttackInto(pkUnit, PlotCoord(iX, iY));
}

// Linux XP2 RVA 0x28ce3d0
bool Manager::TestAirAttackInto(const Unit::Instance* pkUnit, const Map::Plot::Instance* pkPlot) {
    return pkPlot && TestAirAttackInto(pkUnit, pkPlot->GetLocation());
}

// Linux XP2 RVA 0x28c9d30
Unit::Instance* Manager::GetBestReligiousDefender(const PlotCoord& kLocation, PlayerTypes eDefendingPlayer,
        PlayerTypes eAttackingPlayer, const Unit::Instance* pkAttacker, uint uiOptions) {
    const uint layer = pkAttacker ? pkAttacker->GetLocationLayer() : 3;
    const auto& units = Map::GetInstance().GetUnits().GetUnits(kLocation, layer);
    return GetBestReligiousDefender(units, eDefendingPlayer, eAttackingPlayer, pkAttacker, uiOptions);
}

// Linux XP2 RVA 0x28ca1d0
CaptureResultTypes Manager::TryCaptureUnit(Unit::Instance* pkUnit,
        Unit::Instance* pkCapturingUnit, PlotCoord kTargetLocation,
        UnitTypes eCaptureUnitType, bool bCombatCapture, Player::CityID kOfflimitsCity) {
    if (!pkUnit || !pkCapturingUnit || !kTargetLocation.IsValid())
        return CaptureResultTypes::CAPTURE_RESULT_FAILED;
    if (pkUnit->GetDefinition()->IsSpy()) return CaptureResultTypes::CAPTURE_RESULT_FAILED;
    if (pkUnit->GetDefinition()->IsCanRetreatWhenCaptured()) {
        const PlotCoord kBestRetreatLocation = Rules::Movement::Get().GetBestRetreatLocation(
            pkUnit, kOfflimitsCity);
        if (!kBestRetreatLocation.IsValid() ||
            Unit::Placement::Set(pkUnit, kBestRetreatLocation, 0, 0) != 1)
            return CaptureResultTypes::CAPTURE_RESULT_FAILED;
        pkUnit->FinishMoves();
        Unit::Operations::Manager::Edit().Clear(pkUnit);
        auto* pkGame = Context::Globals::GetGame();
        if (pkGame) pkGame->GetSignals().OnUnitRetreated.Dispatch(pkUnit);
        return CaptureResultTypes::CAPTURE_RESULT_RETREATED;
    }

    if (pkCapturingUnit->GetFormationUnitCount() >= 2 &&
        !pkCapturingUnit->GetFormation()->CanAddUnit(pkUnit))
        return CaptureResultTypes::CAPTURE_RESULT_FAILED;

    const auto& captureTypes = Definitions::GetUnitDefinitions().At(
        static_cast<uint>(pkUnit->GetType()))->GetCaptureCollection();
    UnitTypes eNewUnit = UnitTypes::NO_UNIT;
    const auto captureType = captureTypes.begin();
    if (captureType != captureTypes.end())
        eNewUnit = static_cast<UnitTypes>((*captureType)->GetBecomeUnitReference()->GetCollectionIndex());

    if (pkUnit->IsCombat() && pkUnit->GetDomain() == pkCapturingUnit->GetDomain()) {
        if (!pkCapturingUnit->GetCombatModifiers().CanCaptureCombatUnits() && !bCombatCapture)
            return CaptureResultTypes::CAPTURE_RESULT_FAILED;
        if (pkUnit->IsBarbarian()) return CaptureResultTypes::CAPTURE_RESULT_FAILED;
        const int iCaptureChance = Rules::Combat::Get().GetCaptureChance(pkUnit, pkCapturingUnit);
        const int iDiceRoll = Context::Globals::GetGame()->GetRandNum(100, "Unit Capture Chance");
        if (iCaptureChance < iDiceRoll) return CaptureResultTypes::CAPTURE_RESULT_FAILED;
        if (eCaptureUnitType == UnitTypes::NO_UNIT) eCaptureUnitType = pkUnit->GetType();
        eNewUnit = eCaptureUnitType;
        const int iCombat = Definitions::GetUnitDefinitions().At(
            static_cast<uint>(eNewUnit))->GetCombat();
        const int iDamage = iCombat > 0
            ? static_cast<int>(static_cast<float>(Context::Globals::GetParameters()->
                COMBAT_MAX_HIT_POINTS()) * 0.75f) : 0;
        pkUnit->SetDamage(iDamage);
    }
    if (eNewUnit == UnitTypes::NO_UNIT) return CaptureResultTypes::CAPTURE_RESULT_FAILED;

    const Player::ComponentID originalUnitId(pkUnit->GetComponentID());
    static_cast<void>(pkUnit->GetOriginalOwner());
    const PlayerTypes ePreCaptureOwner = pkUnit->GetOwner();
    const int iBuildCharges = pkUnit->GetBuildCharges();
    const int iDamage = pkUnit->GetDamage();
    const bool bEmbarked = pkUnit->IsEmbarked();
    Game::Instance::Edit().EditGlobalAi().GetMayhemTracker().LogCapture(pkCapturingUnit, pkUnit);
    Unit::Manager::Edit().Kill(pkUnit, true, PlayerTypes::NO_PLAYER);
    const PlayerTypes capturingPlayer = pkCapturingUnit->GetOwner();
    auto& player = Context::Globals::GetPlayer(capturingPlayer);
    auto* capturedUnit = Unit::Manager::Edit().InitUnit(&player, eNewUnit, PlotCoord());
    if (!capturedUnit) return CaptureResultTypes::CAPTURE_RESULT_CAPTURED;

    capturedUnit->SetOriginalOwner(ePreCaptureOwner);
    if (pkCapturingUnit->IsBarbarian())
        capturedUnit->SetBarbarianTribeIndex(pkCapturingUnit->GetBarbarianTribeIndex());
    if (!Unit::Placement::IsValidLocation(capturedUnit, kTargetLocation, 0, nullptr,
            INT_MAX, {})) {
        Unit::Manager::Edit().Kill(capturedUnit, true, PlayerTypes::NO_PLAYER);
        return CaptureResultTypes::CAPTURE_RESULT_CAPTURED;
    }
    Unit::Placement::Set(capturedUnit, kTargetLocation, 1, 0);
    if (iBuildCharges > 0)
        capturedUnit->ChangeBuildCharges(iBuildCharges - capturedUnit->GetBuildCharges());
    capturedUnit->SetDamage(iDamage);
    capturedUnit->SetEmbarked(bEmbarked);
    capturedUnit->EditReligion() = pkUnit->GetReligion();
    capturedUnit->FinishMoves();
    capturedUnit->SetProcessedTurn(true);

    AI::GameModifierAnalysis treeTrigger;
    treeTrigger.UnitList.push_back(capturedUnit->GetID());
    if (pkCapturingUnit->GetAiController() == UINT32_MAX || pkCapturingUnit->IsBarbarian())
        treeTrigger.UnitList.push_back(pkCapturingUnit->GetID());
    Context::Globals::GetGame()->GetSignals().OnUnitInitialized.Dispatch(capturedUnit, nullptr);
    player.GetSignals().OnAiUnitEvent.Dispatch(AI::AI_EVENT_UNIT_CAPTURED, &treeTrigger);
    Reporting::Event::Send(Reporting::Event::Type(0x664a37b6u), originalUnitId,
        static_cast<int>(eNewUnit), static_cast<int>(capturingPlayer));

    Localization::String szMessage;
    Localization::String szSummary;
    {
        const Localization::String szLookup =
            Localization::Lookup("LOC_NOTIFICATION_UNIT_CAPTURED_MESSAGE");
        szMessage = szLookup;
    }
    {
        const Localization::String szLookup =
            Localization::Lookup("LOC_NOTIFICATION_UNIT_CAPTURED_SUMMARY");
        szSummary = szLookup;
    }
    szSummary << Unit::CManager::GetTypeName(capturedUnit);
    szSummary << Unit::CManager::GetTypeName(pkUnit);
    szSummary << Context::Globals::GetPlayer(capturingPlayer).GetCivilizationDescription();
    Reporting::Notification::Send(capturingPlayer,
        Reporting::Notification::Type(0x3c00afddu), kTargetLocation, szMessage, szSummary);
    return CaptureResultTypes::CAPTURE_RESULT_CAPTURED;
}

// Linux XP2 RVA 0x28ca910
void Manager::AwardPostCombatEffects(const Results& kResults) {
    PlotCoord kVictorLocation;
    bool bSupportedCombatType = false;
    switch (kResults.GetType()) {
    case CombatTypes::COMBAT_MELEE:
    case CombatTypes::COMBAT_RANGED:
    case CombatTypes::COMBAT_AIR:
    case CombatTypes::COMBAT_BOMBARD:
    case CombatTypes::COMBAT_RELIGIOUS:
        bSupportedCombatType = true;
        break;
    default:
        break;
    }

    if (bSupportedCombatType &&
        kResults.GetVersusType() == CombatVersusTypes::COMBAT_UNIT_VS_UNIT) {
        Unit::Instance* pkAttacker = kResults.GetUnit(MEMBER_ATTACKER);
        Unit::Instance* pkDefender = kResults.GetUnit(MEMBER_DEFENDER);
        if (pkDefender && pkAttacker) {
            Unit::Instance* pkVictor = pkAttacker;
            Unit::Instance* pkDefeated = pkDefender;
            const bool bAttackerDead = pkAttacker->IsDead();
            bool bDefenderDead = false;
            int iDefeatedStrength;
            int iDefeatedReligiousStrength;
            if (bAttackerDead) {
                pkVictor = pkDefender;
                pkDefeated = pkAttacker;
                kVictorLocation = pkVictor->GetLocation();
                iDefeatedStrength = pkDefeated->GetCombat(false);
                iDefeatedReligiousStrength =
                    pkDefeated->GetReligion().GetReligiousStrength();
                Player::Instance& kPlayer = Context::Globals::GetPlayer(pkVictor->GetOwner());
                Player::Instance& kOtherPlayer = Context::Globals::GetPlayer(pkDefeated->GetOwner());

                const auto& kGreatPersonClassDefinitions =
                    Definitions::GetGreatPersonClassDefinitions();
                for (auto it = kGreatPersonClassDefinitions.begin();
                        it != kGreatPersonClassDefinitions.end(); ++it) {
                    const auto* pkGreatPersonClass = *it;
                    const GreatPersonClassTypes eGreatPerson =
                        static_cast<GreatPersonClassTypes>(pkGreatPersonClass->GetCollectionIndex());
                    if (!kPlayer.GetGreatPeoplePoints().IsGreatPersonClassNoPoints(eGreatPerson)) {
                        const int iAmount = pkVictor->GetBonusPointsPerKill(eGreatPerson);
                        if (iAmount != 0) {
                            kPlayer.EditGreatPeoplePoints().ChangePointsTotal(
                                eGreatPerson, FixedPoint(iAmount));
                            if (Context::Globals::GetLocalPlayerVisibility().IsVisible(kVictorLocation)) {
                                Localization::String szString =
                                    Localization::Lookup("LOC_KILL_GREATPERSON_BONUS");
                                szString << iAmount << pkGreatPersonClass->GetName();
                                Reporting::Event::Send(Reporting::Event::Type(0x45b517d6u),
                                    pkVictor->GetComponentID(), kVictorLocation, szString);
                            }
                        }
                    }

                    int iPoints = pkVictor->GetBonusPointsPerKillStrength(eGreatPerson) *
                        iDefeatedStrength / 100;
                    iPoints = Rules::Economic::Get().AdjustForGameSpeed(iPoints);
                    if (iPoints <= 0) continue;
                    if (!Game::GreatPeople::Get().CanEverEarnClass(pkVictor->GetOwner(),
                            eGreatPerson, true, nullptr)) continue;
                    if (!kOtherPlayer.IsMajor() && !kOtherPlayer.IsMinor()) continue;

                    kPlayer.EditGreatPeoplePoints().ChangePointsTotal(
                        eGreatPerson, FixedPoint(iPoints));
                    if (Context::Globals::GetLocalPlayerVisibility().IsVisible(kVictorLocation)) {
                        Localization::String szString =
                            Localization::Lookup("LOC_KILL_GREATPERSON_BONUS");
                        szString << iPoints << pkGreatPersonClass->GetName();
                        Reporting::Event::Send(Reporting::Event::Type(0x45b517d6u),
                            pkVictor->GetComponentID(), kVictorLocation, szString);
                    }
                }

                const int iPostCombatHealAmount =
                    pkVictor->GetCombatModifiers().GetPostCombatHeal();
                if (iPostCombatHealAmount > 0)
                    pkVictor->ChangeDamage(-iPostCombatHealAmount);

                const Map::Plot::Instance* pkCombatPlot = pkVictor->GetPlot();
                if (pkCombatPlot) {
                    auto* pkCity = City::CManager::EditCity(
                        pkCombatPlot->GetCityAttributes().GetOwningCity());
                    if (pkCity) {
                        int iLoyaltyChange = 0;
                        if (pkCity->GetOwner() == pkVictor->GetOwner()) {
                            iLoyaltyChange = kPlayer.GetCulturalIdentity()
                                .GetPostCombatLocalLoyalty();
                        } else {
                            iLoyaltyChange = kPlayer.GetCulturalIdentity()
                                .GetPostCombatForeignLoyalty();
                            if (iLoyaltyChange != 0 && kOtherPlayer.GetEras().HasGoldenAge())
                                iLoyaltyChange += kPlayer.GetCulturalIdentity()
                                    .GetAdditionalGoldenAgePostCombatLoyalty();
                        }
                        if (iLoyaltyChange != 0) {
                            pkCity->EditCulturalIdentity().ChangeLoyalty(
                                FixedPoint(iLoyaltyChange));
                            if (Context::Globals::GetLocalPlayerVisibility().IsVisible(kVictorLocation)) {
                                Localization::String szString;
                                if (iLoyaltyChange > 0) {
                                    const Localization::String szLookup =
                                        Localization::Lookup("LOC_POST_COMBAT_LOYALTY_PLUS");
                                    szString = szLookup;
                                } else {
                                    const Localization::String szLookup =
                                        Localization::Lookup("LOC_POST_COMBAT_LOYALTY_MINUS");
                                    szString = szLookup;
                                }
                                szString << iLoyaltyChange;
                                Reporting::Event::Send(Reporting::Event::Type(0x45b517d6u),
                                    pkVictor->GetComponentID(), pkCity->GetLocation(), szString);
                            }
                        }
                    }
                }
            } else if ((bDefenderDead = pkDefender->IsDead())) {
                kVictorLocation = pkVictor->GetLocation();
                iDefeatedStrength = pkDefeated->GetCombat(false);
                iDefeatedReligiousStrength =
                    pkDefeated->GetReligion().GetReligiousStrength();
                Player::Instance& kPlayer = Context::Globals::GetPlayer(pkVictor->GetOwner());
                Player::Instance& kOtherPlayer = Context::Globals::GetPlayer(pkDefeated->GetOwner());

                const auto& kGreatPersonClassDefinitions =
                    Definitions::GetGreatPersonClassDefinitions();
                for (auto it = kGreatPersonClassDefinitions.begin();
                        it != kGreatPersonClassDefinitions.end(); ++it) {
                    const auto* pkGreatPersonClass = *it;
                    const GreatPersonClassTypes eGreatPerson =
                        static_cast<GreatPersonClassTypes>(pkGreatPersonClass->GetCollectionIndex());
                    if (!kPlayer.GetGreatPeoplePoints().IsGreatPersonClassNoPoints(eGreatPerson)) {
                        const int iAmount = pkVictor->GetBonusPointsPerKill(eGreatPerson);
                        if (iAmount != 0) {
                            kPlayer.EditGreatPeoplePoints().ChangePointsTotal(
                                eGreatPerson, FixedPoint(iAmount));
                            if (Context::Globals::GetLocalPlayerVisibility().IsVisible(kVictorLocation)) {
                                Localization::String szString =
                                    Localization::Lookup("LOC_KILL_GREATPERSON_BONUS");
                                szString << iAmount << pkGreatPersonClass->GetName();
                                Reporting::Event::Send(Reporting::Event::Type(0x45b517d6u),
                                    pkVictor->GetComponentID(), kVictorLocation, szString);
                            }
                        }
                    }

                    int iPoints = pkVictor->GetBonusPointsPerKillStrength(eGreatPerson) *
                        iDefeatedStrength / 100;
                    iPoints = Rules::Economic::Get().AdjustForGameSpeed(iPoints);
                    if (iPoints <= 0) continue;
                    if (!Game::GreatPeople::Get().CanEverEarnClass(pkVictor->GetOwner(),
                            eGreatPerson, true, nullptr)) continue;
                    if (!kOtherPlayer.IsMajor() && !kOtherPlayer.IsMinor()) continue;

                    kPlayer.EditGreatPeoplePoints().ChangePointsTotal(
                        eGreatPerson, FixedPoint(iPoints));
                    if (Context::Globals::GetLocalPlayerVisibility().IsVisible(kVictorLocation)) {
                        Localization::String szString =
                            Localization::Lookup("LOC_KILL_GREATPERSON_BONUS");
                        szString << iPoints << pkGreatPersonClass->GetName();
                        Reporting::Event::Send(Reporting::Event::Type(0x45b517d6u),
                            pkVictor->GetComponentID(), kVictorLocation, szString);
                    }
                }

                const int iPostCombatHealAmount =
                    pkVictor->GetCombatModifiers().GetPostCombatHeal();
                if (iPostCombatHealAmount > 0)
                    pkVictor->ChangeDamage(-iPostCombatHealAmount);

                const Map::Plot::Instance* pkCombatPlot = pkVictor->GetPlot();
                if (pkCombatPlot) {
                    auto* pkCity = City::CManager::EditCity(
                        pkCombatPlot->GetCityAttributes().GetOwningCity());
                    if (pkCity) {
                        int iLoyaltyChange = 0;
                        if (pkCity->GetOwner() == pkVictor->GetOwner()) {
                            iLoyaltyChange = kPlayer.GetCulturalIdentity()
                                .GetPostCombatLocalLoyalty();
                        } else {
                            iLoyaltyChange = kPlayer.GetCulturalIdentity()
                                .GetPostCombatForeignLoyalty();
                            if (iLoyaltyChange != 0 && kOtherPlayer.GetEras().HasGoldenAge())
                                iLoyaltyChange += kPlayer.GetCulturalIdentity()
                                    .GetAdditionalGoldenAgePostCombatLoyalty();
                        }
                        if (iLoyaltyChange != 0) {
                            pkCity->EditCulturalIdentity().ChangeLoyalty(
                                FixedPoint(iLoyaltyChange));
                            if (Context::Globals::GetLocalPlayerVisibility().IsVisible(kVictorLocation)) {
                                Localization::String szString;
                                if (iLoyaltyChange > 0) {
                                    const Localization::String szLookup =
                                        Localization::Lookup("LOC_POST_COMBAT_LOYALTY_PLUS");
                                    szString = szLookup;
                                } else {
                                    const Localization::String szLookup =
                                        Localization::Lookup("LOC_POST_COMBAT_LOYALTY_MINUS");
                                    szString = szLookup;
                                }
                                szString << iLoyaltyChange;
                                Reporting::Event::Send(Reporting::Event::Type(0x45b517d6u),
                                    pkVictor->GetComponentID(), pkCity->GetLocation(), szString);
                            }
                        }
                    }
                }
            } else {
                iDefeatedStrength = -100;
                iDefeatedReligiousStrength = -100;
            }

            if ((bAttackerDead || bDefenderDead) &&
                (kResults.GetType() == CombatTypes::COMBAT_RELIGIOUS ||
                 pkDefender->GetReligion().GetReligiousStrength() > 0 ||
                 pkVictor->GetReligion().IsLandVictorySpread())) {
                Player::Instance& kPlayer = Context::Globals::GetPlayer(pkVictor->GetOwner());
                Player::Instance& kPlayerDefeated =
                    Context::Globals::GetPlayer(pkDefeated->GetOwner());
                if (kPlayerDefeated.IsMajor() || kPlayerDefeated.IsMinor()) {
                    ReligionTypes eVictorReligion = pkVictor->GetReligion().GetReligionType();
                    if (eVictorReligion == ReligionTypes::NO_RELIGION)
                        eVictorReligion = kPlayer.GetReligion().GetReligionTypeCreated();
                    if (eVictorReligion == ReligionTypes::NO_RELIGION)
                        eVictorReligion = kPlayer.GetReligion().GetReligionInMajorityOfCities();
                    const ReligionTypes eDefeatedReligion =
                        pkDefeated->GetReligion().GetReligionType();
                    kPlayer.EditReligion().ApplyReligiousCombatImpact(eVictorReligion,
                        eDefeatedReligion, kVictorLocation, pkVictor->GetOwner(), false);
                }
            }

            const Map::Plot::Instance* pkPlot =
                Context::Globals::GetMap()->GetPlot(kResults.GetLocation());
            auto& combatProposals = Context::Globals::GetGame()->GetGameEffects()
                ->GetCombatProposals();
            GameEffects::ProposedCombat combat(pkAttacker, pkDefender, pkPlot, kResults.GetType());
            const uint uiHandle = combatProposals.ProposeCombat(combat);
            const GameEffects::ProposedCombat* pkCombat = combatProposals.GetCombatInfo(uiHandle);
            if (pkCombat) {
                const auto& kEraDefinitions = Definitions::GetEraDefinitions();
                const auto* pkVictorEra = kEraDefinitions.At(
                    static_cast<uint>(pkVictor->GetEra()));
                const auto* pkDefeatedEra = kEraDefinitions.At(
                    static_cast<uint>(pkDefeated->GetEra()));
                const int iVictorChronologyIndex = pkVictorEra->GetChronologyIndex();
                const int iDefeatedChronologyIndex = pkDefeatedEra->GetChronologyIndex();
                const auto& aPostCombatYields =
                    pkCombat->GetPostCombatYields(pkVictor->GetOwner());
                for (const auto& postCombatYield : aPostCombatYields) {
                    const YieldTypes eYield = postCombatYield.m_eYield;
                    const int iPercentOfStrength =
                        postCombatYield.m_iPercentDefeatedStrength;
                    int iStrength = iDefeatedStrength;
                    if (postCombatYield.m_bReligiousCombat)
                        iStrength = iDefeatedReligiousStrength > 0
                            ? iDefeatedReligiousStrength : -100;
                    if (postCombatYield.m_bOnlyWhenDefeatedEarlierEraUnit &&
                        iVictorChronologyIndex <= iDefeatedChronologyIndex)
                        continue;
                    const int iAmount = Rules::Economic::Get().AdjustForGameSpeed(
                        iPercentOfStrength * iStrength / 100);
                    if (iAmount <= 0) continue;

                    Player::Instance& kPlayer =
                        Context::Globals::GetPlayer(pkVictor->GetOwner());
                    Localization::String szString;
                    if (eYield == YIELD_CULTURE) {
                        kPlayer.EditCulture().ChangeCurrentCulturalProgress(FixedPoint(iAmount));
                        const Localization::String szLookup =
                            Localization::Lookup("LOC_KILL_CULTURE");
                        szString = szLookup;
                    } else if (eYield == YIELD_FAITH) {
                        kPlayer.EditReligion().ChangeFaithBalance(FixedPoint(iAmount));
                        const Localization::String szLookup =
                            Localization::Lookup("LOC_KILL_FAITH");
                        szString = szLookup;
                    } else if (eYield == YIELD_GOLD) {
                        kPlayer.EditTreasury().ChangeGoldBalance(FixedPoint(iAmount));
                        const Localization::String szLookup =
                            Localization::Lookup("LOC_KILL_GOLD");
                        szString = szLookup;
                    } else if (eYield == YIELD_SCIENCE) {
                        kPlayer.EditTechs().ChangeCurrentResearchProgress(FixedPoint(iAmount));
                        const Localization::String szLookup =
                            Localization::Lookup("LOC_KILL_SCIENCE");
                        szString = szLookup;
                    }
                    if (szString.IsEmpty()) continue;
                    szString << iAmount;
                    if (Context::Globals::GetLocalPlayerVisibility().IsVisible(kVictorLocation))
                        Reporting::Event::Send(Reporting::Event::Type(0x45b517d6u,
                                static_cast<uint>(eYield)),
                            pkVictor->GetComponentID(), kVictorLocation, szString);
                }
            }
            combatProposals.ForgetCombat(uiHandle);
        }
    }

    const CombatMemberTypes combatTypes[] = {
        MEMBER_ATTACKER, MEMBER_DEFENDER, MEMBER_INTERCEPTOR, MEMBER_ANTI_AIR
    };
    for (const CombatMemberTypes eCombatType : combatTypes) {
        const Combat::Member* pMember = kResults.GetCombatMember(eCombatType);
        if (!pMember || !pMember->IsUnit() || !pMember->GetFlag(Member::FLAG_WOULD_HAVE_DIED))
            continue;
        Unit::Instance* pUnit = Unit::CManager::EditUnit(pMember->GetUnitID());
        if (!pUnit) continue;
        const PlotCoord iRetreatPlot = FindRetreatWhenKilledPlot(pUnit, false);
        if (iRetreatPlot.IsValid()) Unit::Placement::Set(pUnit, iRetreatPlot, 0, 0);
    }
}

// Linux XP2 RVA 0x28cbbe0
void Manager::ResolveCombat(Results& kResults) {
    const auto& visibility = Context::Globals::GetLocalPlayerVisibility();
    auto* pkAttacker = kResults.GetUnit(MEMBER_ATTACKER);
    if (pkAttacker)
        Reporting::Event::Send(Reporting::Event::Type(0xc1300ee7u), pkAttacker->GetComponentID(),
            static_cast<int>(visibility.GetRevealedState(pkAttacker)));
    auto* pkDefender = kResults.GetUnit(MEMBER_DEFENDER);
    if (pkDefender)
        Reporting::Event::Send(Reporting::Event::Type(0xc1300ee7u), pkDefender->GetComponentID(),
            static_cast<int>(visibility.GetRevealedState(pkDefender)));
    auto* pkInterceptor = kResults.GetUnit(MEMBER_INTERCEPTOR);
    if (pkInterceptor)
        Reporting::Event::Send(Reporting::Event::Type(0xc1300ee7u), pkInterceptor->GetComponentID(),
            static_cast<int>(visibility.GetRevealedState(pkInterceptor)));

    auto* pkAttackingDistrict = kResults.GetDistrict(MEMBER_ATTACKER);
    auto* pkDefendingDistrict = kResults.GetDistrict(MEMBER_DEFENDER);
    bool bVisualize = visibility.IsVisible(kResults.GetLocation());
    if (!bVisualize && kResults.GetUnit(MEMBER_ATTACKER))
        bVisualize = visibility.IsVisible(kResults.GetUnit(MEMBER_ATTACKER)->GetLocation());
    if (!bVisualize && kResults.GetUnit(MEMBER_DEFENDER))
        bVisualize = visibility.IsVisible(kResults.GetUnit(MEMBER_DEFENDER)->GetLocation());
    if (!bVisualize && !pkAttacker && kResults.GetType() == CombatTypes::COMBAT_ICBM) {
        auto* pkDistrict = kResults.GetDistrict(MEMBER_ATTACKER);
        if (pkDistrict) bVisualize = visibility.IsVisible(pkDistrict->GetLocation());
    }
    kResults.SetVisualizeCombat(bVisualize);
    kResults.SetAttackerAdvancedVisualization(bVisualize);

    Data::TypedVariantMap report;
    kResults.Write(report);
    const uint uiParentEventID = Reporting::Event::Send(0x8256dbe1u, report);
    switch (kResults.GetType()) {
    case CombatTypes::COMBAT_MELEE:
        ResolveMeleeCombat(kResults, uiParentEventID);
        break;
    case CombatTypes::COMBAT_RANGED:
        ResolveRangedCombat(kResults, uiParentEventID);
        break;
    case CombatTypes::COMBAT_BOMBARD:
        ResolveRangedCombat(kResults, uiParentEventID);
        break;
    case CombatTypes::COMBAT_AIR:
        ResolveAirCombat(kResults, uiParentEventID);
        break;
    case CombatTypes::COMBAT_ICBM:
        ResolveICBMCombat(kResults, uiParentEventID);
        break;
    case CombatTypes::COMBAT_RELIGIOUS:
        ResolveReligiousCombat(kResults, uiParentEventID);
        break;
    default:
        break;
    }

    if (pkAttacker) {
        pkAttacker->ChangeAttacksRemaining(-1);
        if (!pkAttacker->GetCanMoveAfterAttacking()) {
            if (pkAttacker->GetAttacksRemaining() <= 0) {
                auto* formation = pkAttacker->EditFormation();
                formation->FinishMoves();
            }
            pkAttacker->EditFormation()->SyncMovesRemaining();
        }
        if (pkAttacker->GetCombatModifiers().CanForceRetreat() && pkDefender)
            TryForcedRetreat(pkAttacker, pkDefender, kResults, uiParentEventID);
    }
    AwardPostCombatEffects(kResults);
    ApplyWarWeariness(kResults);

    if (pkDefender && pkDefender->GetActivityType() == UnitActivityTypes::ACTIVITY_SENTRY) {
        Unit::Operations::Manager::Edit().Clear(pkDefender);
        Unit::Operations::Manager::Edit().SetActivityType(pkDefender, UnitActivityTypes::ACTIVITY_AWAKE);
    }

    auto* log = Context::Globals::GetLogging()->GetLogFile(COMBAT_LOGGING);
    if (log && log->IsEnabled()) {
        if (kResults.GetCombatMember(MEMBER_ATTACKER) &&
            kResults.GetCombatMember(MEMBER_DEFENDER)) {
            const auto* attackerMember = kResults.GetCombatMember(MEMBER_ATTACKER);
            const auto* defenderMember = kResults.GetCombatMember(MEMBER_DEFENDER);
            const Player::ComponentID attackerId(attackerMember->GetID());
            const Player::ComponentID defenderId(defenderMember->GetID());
            const auto* attackerDefinition = pkAttacker ? pkAttacker->GetDefinition() : nullptr;
            const auto* defenderDefinition = pkDefender ? pkDefender->GetDefinition() : nullptr;
            const auto* attackerDistrictDefinition = pkAttackingDistrict
                ? pkAttackingDistrict->GetDefinition() : nullptr;
            const auto* defenderDistrictDefinition = pkDefendingDistrict
                ? pkDefendingDistrict->GetDefinition() : nullptr;
            const char* attackerName = attackerDefinition ? attackerDefinition->GetTypeName()
                : attackerDistrictDefinition ? attackerDistrictDefinition->GetTypeName() : "UNKNOWN";
            const char* defenderName = defenderDefinition ? defenderDefinition->GetTypeName()
                : defenderDistrictDefinition ? defenderDistrictDefinition->GetTypeName() : "UNKNOWN";
            log->Message("%d, %d, %d, %d:%d, %d:%d, %s, %s, %d, %d, %d, %d, %d, %d",
                Context::Globals::GetGame()->GetCurrentGameTurn(),
                static_cast<int>(attackerId.GetPlayer()), static_cast<int>(defenderId.GetPlayer()),
                static_cast<int>(attackerId.GetType()), static_cast<int>(attackerId.GetID()),
                static_cast<int>(defenderId.GetType()), static_cast<int>(defenderId.GetID()),
                attackerName, defenderName,
                kResults.GetCombatMember(MEMBER_ATTACKER)->GetCombatStrength(),
                kResults.GetCombatMember(MEMBER_DEFENDER)->GetCombatStrength(),
                kResults.GetCombatMember(MEMBER_ATTACKER)->GetStrengthModifier(),
                kResults.GetCombatMember(MEMBER_DEFENDER)->GetStrengthModifier(),
                kResults.GetDamageTo(MEMBER_ATTACKER), kResults.GetDamageTo(MEMBER_DEFENDER));
        }
    }
    Game::Stats::Edit().OnCombatOccuredBeforeSignal(kResults);
    Context::Globals::GetGame()->GetSignals().OnCombatOccurred.Dispatch(kResults);
    if (pkAttacker && pkDefender)
        Context::Globals::GetPlayer(pkDefender->GetOwner()).GetSignals().OnUnitDamagedBy.Dispatch(pkAttacker);
}

// Linux XP2 RVA 0x28c9e70
Unit::Instance* Manager::GetBestDefender(const PlotCoord& kLocation, PlayerTypes eDefendingPlayer,
        PlayerTypes eAttackingPlayer, const Unit::Instance* pkAttackingUnit, uint uiOptions) {
    const auto* map = Context::Globals::GetMap();
    bool cannotBypassCombatUnits = true;
    if (pkAttackingUnit)
        cannotBypassCombatUnits = !pkAttackingUnit->GetCombatModifiers().CanBypassCombatUnits();
    const uint layer = pkAttackingUnit ? pkAttackingUnit->GetLocationLayer() : 0;
    const auto& units = map->GetUnits().GetUnits(kLocation, layer);
    const auto* visibility = eAttackingPlayer == PlayerTypes::NO_PLAYER
        ? nullptr : &Context::Globals::GetPlayerVisibility(eAttackingPlayer);
    Unit::Instance* best = nullptr;
    const bool allowNonCombat = (uiOptions & CAN_BE_NON_COMBAT) ||
        ((uiOptions & BYPASS_COMBAT_UNIT) && !cannotBypassCombatUnits);
    const bool shouldCheckSpecialCombatUnits = (uiOptions & BYPASS_COMBAT_UNIT) && !cannotBypassCombatUnits;
    for (auto it = units.begin(); it != units.end(); ++it) {
        auto* unit = Unit::CManager::EditUnit(*it);
        if (!unit || unit->IsDelayedDeath()) continue;
        if (eDefendingPlayer != PlayerTypes::NO_PLAYER && unit->GetOwner() != eDefendingPlayer) continue;
        if (unit->GetOwner() == eAttackingPlayer) continue;
        if (eAttackingPlayer != PlayerTypes::NO_PLAYER && (uiOptions & MUST_BE_AT_WAR) &&
            !IsEnemy(unit->GetOwner(), eAttackingPlayer)) continue;
        if (allowNonCombat) {
            if (unit == pkAttackingUnit) continue;
        } else {
            const bool combat = unit->IsCombat();
            if (unit == pkAttackingUnit || !combat) continue;
        }
        if (visibility && !IsUnitVisible(eAttackingPlayer, unit, uiOptions)) continue;
        if ((uiOptions & MUST_BE_ABLE_TO_MOVE) && (!unit->CanMove() || unit->IsCargo())) continue;
        if ((uiOptions & MUST_NOT_BE_AIR_UNIT) && unit->GetDomain() == DomainTypes::DOMAIN_AIR) continue;
        if (pkAttackingUnit && pkAttackingUnit->GetReligion().GetReligiousStrength() > 0 &&
            unit->GetReligion().GetReligiousStrength() > 0) return unit;
        if (shouldCheckSpecialCombatUnits &&
            (unit->GetFormationClass() == FormationClassTypes::FORMATION_CLASS_SUPPORT ||
             (unit->IsEmbarked() && !unit->GetCombatModifiers().CanFightWhileEmbarked()))) return unit;
        if (Rules::Combat::Get().IsBetterDefenderThan(unit, best, pkAttackingUnit)) best = unit;
    }
    return best;
}

// Linux XP2 RVA 0x28cc7e0
Unit::Instance* Manager::GetBestDefender(const PlotCoord& kLocation, PlayerTypes eDefendingPlayer,
        const District::Instance* pkAttackingDistrict, uint uiOptions) {
    const auto* map = Context::Globals::GetMap();
    const auto& units = map->GetUnits().GetUnits(kLocation, uint{0});
    PlayerTypes attackingPlayer = PlayerTypes::NO_PLAYER;
    const Map::Player::Visibility::Instance* visibility = nullptr;
    bool skipWarCheck = true;
    if (pkAttackingDistrict) {
        attackingPlayer = pkAttackingDistrict->GetOwner();
        if (attackingPlayer != PlayerTypes::NO_PLAYER) {
            visibility = &Context::Globals::GetPlayerVisibility(attackingPlayer);
            skipWarCheck = false;
        }
    }
    Unit::Instance* best = nullptr;
    for (auto it = units.begin(); it != units.end(); ++it) {
        auto* unit = Unit::CManager::EditUnit(*it);
        if (!unit || unit->IsDelayedDeath()) continue;
        if (eDefendingPlayer != PlayerTypes::NO_PLAYER && unit->GetOwner() != eDefendingPlayer) continue;
        if (unit->GetOwner() == attackingPlayer) continue;
        if ((uiOptions & MUST_BE_AT_WAR) && !skipWarCheck && !IsEnemy(unit->GetOwner(), attackingPlayer)) continue;
        if (!(uiOptions & CAN_BE_NON_COMBAT) && !unit->IsCombat()) continue;
        if (visibility && !visibility->IsVisible(unit)) continue;
        if ((uiOptions & MUST_BE_ABLE_TO_MOVE) && (!unit->CanMove() || unit->IsCargo())) continue;
        if (Rules::Combat::Get().IsBetterDefenderThan(unit, best, pkAttackingDistrict)) best = unit;
    }
    return best;
}

// Linux XP2 RVA 0x28cd470
Unit::Instance* Manager::GetBestInterceptor(const PlotCoord& kLocation, const Unit::Instance* pkDefender,
        PlayerTypes eDefendingPlayer, PlayerTypes eAttackingPlayer, const Unit::Instance* pkAttacker,
        uint uiOptions) {
    const auto* map = Context::Globals::GetMap();
    const uint layer = pkAttacker ? pkAttacker->GetLocationLayer() : 0;
    const auto& unitContainer = map->GetUnits();
    const auto& units = unitContainer.GetUnits(kLocation, layer);
    const auto* visibility = eAttackingPlayer != PlayerTypes::NO_PLAYER && (uiOptions & USE_ATTACKER_VISIBLITY)
        ? &Context::Globals::GetPlayerVisibility(eAttackingPlayer) : nullptr;
    Unit::Instance* best = nullptr;
    for (auto it = units.begin(); it != units.end(); ++it) {
        auto* unit = Unit::CManager::EditUnit(*it);
        if (!unit || unit->IsDelayedDeath()) continue;
        if (unit->GetOwner() == eAttackingPlayer) continue;
        if (unit->GetDomain() != DomainTypes::DOMAIN_AIR) continue;
        if (unit->GetActivityType() != UnitActivityTypes::ACTIVITY_INTERCEPT) continue;
        if (eDefendingPlayer != PlayerTypes::NO_PLAYER && unit->GetOwner() != eDefendingPlayer) continue;
        if (eAttackingPlayer != PlayerTypes::NO_PLAYER && (uiOptions & MUST_BE_AT_WAR) &&
            !IsEnemy(unit->GetOwner(), eAttackingPlayer)) continue;
        if (unit == pkAttacker) continue;
        if (!(uiOptions & CAN_BE_NON_COMBAT) && !unit->IsCombat()) continue;
        if (visibility && !visibility->IsVisible(unit)) continue;
        if ((uiOptions & MUST_BE_ABLE_TO_MOVE) && (!unit->CanMove() || unit->IsCargo())) continue;
        if (Rules::Combat::Get().IsBetterInterceptorThan(unit, best, pkAttacker) && unit != pkDefender)
            best = unit;
    }
    if (best) return best;
    for (int direction = 0; direction < 6; ++direction) {
        const auto adjacent = map->GetAdjacentPlotLocation(kLocation, static_cast<DirectionTypes>(direction));
        const auto& adjacentUnits = unitContainer.GetUnits(adjacent, layer);
        for (auto it = adjacentUnits.begin(); it != adjacentUnits.end(); ++it) {
            auto* unit = Unit::CManager::EditUnit(*it);
            if (!unit || unit->IsDelayedDeath()) continue;
            if (unit->GetOwner() == eAttackingPlayer) continue;
            if (unit->GetDomain() != DomainTypes::DOMAIN_AIR) continue;
            if (unit->GetActivityType() != UnitActivityTypes::ACTIVITY_INTERCEPT) continue;
            if (eDefendingPlayer != PlayerTypes::NO_PLAYER && unit->GetOwner() != eDefendingPlayer) continue;
            if (eAttackingPlayer != PlayerTypes::NO_PLAYER && (uiOptions & MUST_BE_AT_WAR) &&
                !IsEnemy(unit->GetOwner(), eAttackingPlayer)) continue;
            if (unit == pkAttacker) continue;
            if (!(uiOptions & CAN_BE_NON_COMBAT) && !unit->IsCombat()) continue;
            if (visibility && !visibility->IsVisible(unit)) continue;
            if ((uiOptions & MUST_BE_ABLE_TO_MOVE) && (!unit->CanMove() || unit->IsCargo())) continue;
            if (Rules::Combat::Get().IsBetterInterceptorThan(unit, best, pkAttacker) && unit != pkDefender)
                best = unit;
        }
    }
    return best;
}

// Linux XP2 RVA 0x28cf430
PlotCoord Manager::FindRetreatWhenKilledPlot(const Unit::Instance* pkUnit, bool bExclusionTest) {
    const auto* map = Context::Globals::GetMap();
    if (!pkUnit || !map) return PlotCoord();
    if (!pkUnit->GetPlot()) return PlotCoord();
    const auto* player = Player::Manager::Get().GetValidPlayer(pkUnit->GetOwner());
    const auto& retreatDefinitions = Definitions::GetUnitRetreat_XP1Definitions();
    const auto& buildingDefinitions = Definitions::GetBuildingDefinitions();
    const auto& improvementDefinitions = Definitions::GetImprovementDefinitions();
    const auto& unitDefinitions = Definitions::GetUnitDefinitions();
    const auto* unitDefinition = unitDefinitions.At(static_cast<uint>(pkUnit->GetType()));
    if (!player || !unitDefinition) return PlotCoord();

    const PlotCoord origin = pkUnit->GetPlot()->GetLocation();
    PlotCoord best;
    int nearestDistance = INT_MAX;
    for (const auto* retreat : retreatDefinitions) {
        if (retreat->GetUnitTypeHash() != unitDefinition->GetTypeHash()) continue;
        if (retreat->GetBuildingType()) {
            const auto buildingIndex = buildingDefinitions.FindIndex(retreat->GetBuildingTypeHash());
            if (buildingIndex != static_cast<uint>(-1)) {
                const auto building = static_cast<BuildingTypes>(buildingIndex);
                for (const auto& city : player->GetCities()) {
                    if (!city.GetBuildings().HasBuilding(building)) continue;
                    const auto* plot = map->GetPlot(city.GetBuildings().GetBuildingLocation(building));
                    if (!plot) continue;
                    if (plot->GetLocation() != origin &&
                        Unit::Placement::IsValidLocation(pkUnit, plot->GetLocation(), 8, nullptr,
                            INT_MAX, {}) == 1) {
                        if (bExclusionTest) return plot->GetLocation();
                        const int distance = map->GetPlotDistance(plot->GetLocation(), origin);
                        if (distance < nearestDistance) {
                            nearestDistance = distance;
                            best = plot->GetLocation();
                        }
                    }
                }
            }
        }
        if (retreat->GetImprovementType()) {
            const auto improvementIndex = improvementDefinitions.FindIndex(retreat->GetImprovementTypeHash());
            if (improvementIndex == static_cast<uint>(-1)) continue;
            const auto improvement = static_cast<ImprovementTypes>(improvementIndex);
            for (const int& plotIndex : player->GetImprovements().GetImprovementPlots()) {
                const auto* plot = map->GetPlot(plotIndex);
                if (plot && plot->GetLocation() != origin &&
                    plot->GetImprovementType() == improvement && !plot->IsImprovementPillaged() &&
                    Unit::Placement::IsValidLocation(pkUnit, plot->GetLocation(), 8, nullptr,
                        INT_MAX, {}) == 1) {
                    if (bExclusionTest) return plot->GetLocation();
                    const int distance = map->GetPlotDistance(plot->GetLocation(), origin);
                    if (distance < nearestDistance) {
                        nearestDistance = distance;
                        best = plot->GetLocation();
                    }
                }
            }
        }
    }
    if (!best.IsValid()) return PlotCoord();
    return best;
}

// Linux XP2 RVA 0x28cd390
CombatTypes Manager::GetCombatTypeFromMembers(Results& kCombatResults) {
    if (auto* attacker = kCombatResults.GetUnit(MEMBER_ATTACKER)) {
        if (attacker->GetDomain() == DomainTypes::DOMAIN_AIR) return CombatTypes::COMBAT_AIR;
        if (kCombatResults.GetWMDType() != WMDTypes::NO_WMD) return CombatTypes::COMBAT_ICBM;
        if (auto* unit = kCombatResults.GetUnit(MEMBER_DEFENDER)) return GetCombatType(attacker, unit);
        if (auto* district = kCombatResults.GetDistrict(MEMBER_DEFENDER)) return GetCombatType(attacker, district);
    } else if (auto* district = kCombatResults.GetDistrict(MEMBER_ATTACKER)) {
        if (kCombatResults.GetWMDType() != WMDTypes::NO_WMD) return CombatTypes::COMBAT_ICBM;
        return GetCombatType(district, kCombatResults.GetUnit(MEMBER_DEFENDER));
    }
    return CombatTypes::NO_COMBAT;
}

// Linux XP2 RVA 0x28cf1a0
void Manager::SetCombatTypeFromMembers(Results* pkCombatResults) {
    if (pkCombatResults) pkCombatResults->SetType(GetCombatTypeFromMembers(*pkCombatResults));
}

// Linux XP2 RVA 0x28ca120
bool Manager::GenerateCombatResults(CombatTypes eType, Unit::Instance* pkAttacker, Unit::Instance* pkDefender,
        Results* pkCombatResults, uint uiOptions) {
    if (!pkAttacker || !pkDefender) return false;
    pkCombatResults->SetUnit(MEMBER_ATTACKER, pkAttacker);
    pkCombatResults->SetUnit(MEMBER_DEFENDER, pkDefender);
    if (!pkCombatResults->GetLocation().IsValid())
        pkCombatResults->SetLocation(pkDefender->GetLocation());
    pkCombatResults->SetType(eType);
    if (!(uiOptions & NO_SUPPORT_UNITS)) AddSupportMembers(pkCombatResults, uiOptions);
    return GenerateCombatResults(pkCombatResults, false, true);
}

// Linux XP2 RVA 0x28c9dd0
bool Manager::GenerateCombatResults(CombatTypes eType, Unit::Instance* pkAttacker,
        District::Instance* pkDefender, Results* pkCombatResults, uint uiOptions) {
    if (!pkAttacker || !pkDefender) return false;
    pkCombatResults->SetUnit(MEMBER_ATTACKER, pkAttacker);
    pkCombatResults->SetDistrict(MEMBER_DEFENDER, pkDefender);
    pkCombatResults->SetLocation(pkDefender->GetLocation());
    pkCombatResults->SetType(eType);
    if (!(uiOptions & NO_SUPPORT_UNITS)) AddSupportMembers(pkCombatResults, uiOptions);
    return GenerateCombatResults(pkCombatResults, false, true);
}

// Linux XP2 RVA 0x28cf1c0
bool Manager::GenerateMeleeCombatResults(Results* pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults) {
    if (!pkCombatResults) return false;
    switch (pkCombatResults->GetVersusType()) {
    case CombatVersusTypes::COMBAT_UNIT_VS_UNIT:
        GenerateMeleeUnitVsUnitCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
        return true;
    case CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT:
        GenerateMeleeUnitVsDistrictCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
        return true;
    default: return false;
    }
}

// Linux XP2 RVA 0x28d5540
void Manager::ResolveMeleeCombat(const Results& kResults, uint uiParentEventID) {
    switch (kResults.GetVersusType()) {
    case CombatVersusTypes::COMBAT_UNIT_VS_UNIT:
        ResolveMeleeUnitVsUnitCombat(kResults, uiParentEventID);
        return;
    case CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT:
        ResolveMeleeUnitVsDistrictCombat(kResults, uiParentEventID);
        return;
    default: return;
    }
}

// Linux XP2 RVA 0x28cf220
bool Manager::GenerateRangedCombatResults(Results* pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults) {
    if (!pkCombatResults) return false;
    switch (pkCombatResults->GetVersusType()) {
    case CombatVersusTypes::COMBAT_UNIT_VS_UNIT:
        GenerateRangedUnitVsUnitCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
        return true;
    case CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT:
        GenerateRangedUnitVsDistrictCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
        return true;
    case CombatVersusTypes::COMBAT_DISTRICT_VS_UNIT:
        GenerateRangedDistrictVsUnitCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
        return true;
    default: return false;
    }
}

// Linux XP2 RVA 0x28d5590
void Manager::ResolveRangedCombat(const Results& kResults, uint uiParentEventID) {
    switch (kResults.GetVersusType()) {
    case CombatVersusTypes::COMBAT_UNIT_VS_UNIT:
        ResolveRangedUnitVsUnitCombat(kResults, uiParentEventID);
        return;
    case CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT:
        ResolveRangedUnitVsDistrictCombat(kResults, uiParentEventID);
        return;
    case CombatVersusTypes::COMBAT_DISTRICT_VS_UNIT:
        ResolveRangedDistrictVsUnitCombat(kResults, uiParentEventID);
        return;
    default: return;
    }
}

// Linux XP2 RVA 0x28cf290
bool Manager::GenerateBombardCombatResults(Results* pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults) {
    if (!pkCombatResults) return false;
    switch (pkCombatResults->GetVersusType()) {
    case CombatVersusTypes::COMBAT_UNIT_VS_UNIT:
        GenerateBombardUnitVsUnitCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
        return true;
    case CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT:
        GenerateBombardUnitVsDistrictCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
        return true;
    default: return false;
    }
}

// Linux XP2 RVA 0x28cf2f0
bool Manager::GenerateAirCombatResults(Results* pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults) {
    if (!pkCombatResults) return false;
    switch (pkCombatResults->GetWMDType() != WMDTypes::NO_WMD
            ? CombatVersusTypes::COMBAT_UNIT_VS_LOCATION : pkCombatResults->GetVersusType()) {
    case CombatVersusTypes::COMBAT_UNIT_VS_UNIT:
        GenerateAirUnitVsUnitCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
        return true;
    case CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT:
        GenerateAirUnitVsDistrictCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
        return true;
    case CombatVersusTypes::COMBAT_UNIT_VS_LOCATION:
        GenerateAirUnitVsLocationCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
        return true;
    default: return false;
    }
}

// Linux XP2 RVA 0x28d9280
void Manager::ResolveRangedUnitVsDistrictCombat(const Results& kResults, uint uiParentEventID) {
    Unit::Instance* pkAttacker = kResults.GetUnit(CombatMemberTypes::MEMBER_ATTACKER);
    District::Instance* pkDefender = kResults.GetDistrict(CombatMemberTypes::MEMBER_DEFENDER);
    const Map::Plot::Instance* pkTargetPlot = Context::Globals::GetMap()->GetPlot(kResults.GetLocation());
    if (pkDefender && !pkTargetPlot)
        pkTargetPlot = Context::Globals::GetMap()->GetPlot(pkDefender->GetLocation());
    if (!pkAttacker || !pkDefender || !pkTargetPlot) return;

    const uint uiEventID = uiParentEventID;
    const int iDamageToDistrict = kResults.GetDamageTo(CombatMemberTypes::MEMBER_DEFENDER);
    const int iDamageToDistrictDefenses = kResults.GetDefenseDamageTo(CombatMemberTypes::MEMBER_DEFENDER);
    const int iDamageToAttacker = kResults.GetDamageTo(CombatMemberTypes::MEMBER_ATTACKER);
    const DefenseTypes eDefenseType = kResults.GetDefenseType();
    (void)iDamageToAttacker;
    (void)eDefenseType;

    Localization::String szString;
    if (iDamageToDistrictDefenses > 0 &&
        pkDefender->GetCity()->GetCombat().GetOuterDefenseHitPoints() > 0) {
        City::Manager::ChangeDamage(pkDefender, iDamageToDistrictDefenses,
            DefenseTypes::DISTRICT_DEFENSE_OUTER, pkAttacker->GetOwner());
        City::Manager::ChangeDamage(pkDefender, iDamageToDistrict,
            DefenseTypes::DISTRICT_DEFENSE_GARRISON, pkAttacker->GetOwner());

        {
            const Localization::String szLookup = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_ATTACKED_ENEMY_DISTRICT_DEFENSES");
            szString = szLookup;
        }
        szString << Unit::CManager::GetTypeName(pkAttacker)
            << City::CManager::GetTypeName(pkDefender)
            << iDamageToDistrict << iDamageToDistrictDefenses;
        Reporting::Status::Send(uiEventID, pkAttacker->GetOwner(), szString);

        {
            const Localization::String szLookup = Localization::Lookup("LOC_COMBAT_YOUR_DISTRICT_DEFENSE_WAS_ATTACKED_BY_ENEMY");
            szString = szLookup;
        }
        szString << City::CManager::GetTypeName(pkDefender)
            << Unit::CManager::GetTypeName(pkAttacker)
            << iDamageToDistrict << iDamageToDistrictDefenses;
        Reporting::Status::Send(uiEventID, pkDefender->GetOwner(), szString);
    } else {
        City::Manager::ChangeDamage(pkDefender, iDamageToDistrict,
            DefenseTypes::DISTRICT_DEFENSE_GARRISON, pkAttacker->GetOwner());

        {
            const Localization::String szLookup = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_ATTACKED_ENEMY_DISTRICT");
            szString = szLookup;
        }
        szString << Unit::CManager::GetTypeName(pkAttacker)
            << City::CManager::GetTypeName(pkDefender) << iDamageToDistrict;
        Reporting::Status::Send(uiEventID, pkAttacker->GetOwner(), szString);

        {
            const Localization::String szLookup = Localization::Lookup("LOC_COMBAT_YOUR_DISTRICT_WAS_ATTACKED_BY_ENEMY");
            szString = szLookup;
        }
        szString << City::CManager::GetTypeName(pkDefender)
            << Unit::CManager::GetTypeName(pkAttacker) << iDamageToDistrict;
        Reporting::Status::Send(uiEventID, pkDefender->GetOwner(), szString);
    }

    pkAttacker->EditExperience().ChangeExperience(
        kResults.GetExperience(CombatMemberTypes::MEMBER_ATTACKER));
    AwardJointWarExperience(pkAttacker->GetOwner(), pkDefender->GetOwner(),
        kResults.GetLocation(), kResults.GetExperience(CombatMemberTypes::MEMBER_ATTACKER));
    Unit::Operations::Manager::Edit().Clear(pkAttacker);
    pkAttacker->SetEligibleToHeal(pkAttacker->GetHealthModifiers().CanHealAfterAction());
}

// Linux XP2 RVA 0x28d96d0
void Manager::ResolveRangedDistrictVsUnitCombat(const Results& kResults, uint uiParentEventID) {
    District::Instance* pkAttacker = kResults.GetDistrict(CombatMemberTypes::MEMBER_ATTACKER);
    Unit::Instance* pkDefender = kResults.GetUnit(CombatMemberTypes::MEMBER_DEFENDER);
    const Map::Plot::Instance* pkTargetPlot = Context::Globals::GetMap()->GetPlot(kResults.GetLocation());
    if (pkDefender && !pkTargetPlot)
        pkTargetPlot = Context::Globals::GetMap()->GetPlot(pkDefender->GetLocation());
    if (!pkAttacker || !pkDefender || !pkTargetPlot) return;

    pkAttacker->ChangeRemainingAttackCount(-1);
    const int iDamageToDefender = kResults.GetDamageTo(CombatMemberTypes::MEMBER_DEFENDER);
    const int iDamageToAttacker = kResults.GetDamageTo(CombatMemberTypes::MEMBER_ATTACKER);
    Unit::Manager::Edit().ChangeDamage(pkDefender, iDamageToDefender, pkAttacker->GetOwner());
    pkDefender->EditExperience().ChangeExperience(kResults.GetExperience(CombatMemberTypes::MEMBER_DEFENDER));
    AwardJointWarExperience(pkDefender->GetOwner(), pkAttacker->GetOwner(), kResults.GetLocation(),
        kResults.GetExperience(CombatMemberTypes::MEMBER_DEFENDER));

    if (pkDefender->IsDead()) {
        const RelicSource eRelicSource = pkDefender->GetReligion().IsRelicUponDeath();
        if (eRelicSource == RelicSource::RELIC_SOURCE_GOVERNOR)
            Context::Globals::EditPlayer(pkDefender->GetOwner()).EditReligion().CreateRelic(
                pkDefender->GetLocation(), eRelicSource);
        const uint uiEventID = Reporting::Event::Send(Reporting::Event::Type(0x754cbd1bu),
            pkDefender->GetComponentID(), pkAttacker->GetComponentID());
        Localization::String szString;
        {
            const Localization::String szLookup = Localization::Lookup("LOC_COMBAT_YOUR_DISTRICT_DESTROYED_ENEMY");
            szString = szLookup;
        }
        szString << City::CManager::GetName(pkAttacker->GetCity());
        szString << Unit::CManager::GetTypeName(pkDefender);
        szString << iDamageToAttacker;
        Reporting::Status::Send(uiEventID, pkAttacker->GetOwner(), szString);

        {
            const Localization::String szLookup = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_DEFENDING");
            szString = szLookup;
        }
        szString << Unit::CManager::GetOwnerCivilizationAdjective(pkDefender);
        szString << Unit::CManager::GetTypeName(pkDefender);
        szString << City::CManager::GetOwnerCivilizationAdjective(pkAttacker);
        szString << City::CManager::GetTypeName(pkAttacker);
        szString << iDamageToAttacker;
        Reporting::Status::Send(uiEventID, pkDefender->GetOwner(), szString);
        SendUnitDeathNotification(pkDefender, nullptr, kResults.GetLocation(), szString);
    } else {
        Localization::String szString;
        {
            const Localization::String szLookup = Localization::Lookup("LOC_COMBAT_YOUR_DISTRICT_BOMBARDED_ENEMY");
            szString = szLookup;
        }
        szString << City::CManager::GetName(pkAttacker->GetCity());
        szString << Unit::CManager::GetTypeName(pkDefender);
        szString << iDamageToDefender;
        Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);

        {
            const Localization::String szLookup = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_WAS_BOMBARDED_BY_ENEMY_DISTRICT");
            szString = szLookup;
        }
        szString << Unit::CManager::GetTypeName(pkDefender);
        szString << City::CManager::GetTypeName(pkAttacker);
        szString << iDamageToDefender;
        Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);

        if (Context::Globals::GetConfiguration()->IsAnyMultiplayer()) {
            Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_UNIT_ATTACKED_MESSAGE");
            Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_UNIT_ATTACKED_SUMMARY");
            szSummary << Unit::CManager::GetTypeName(pkDefender);
            szSummary << Context::Globals::GetPlayer(pkAttacker->GetOwner()).GetCivilizationDescription();
            Reporting::Notification::Send(pkDefender->GetOwner(),
                Reporting::Notification::Type(0x1ed7d191u), pkDefender->GetLocation(),
                szMessage, szSummary);
        }
    }

    Unit::Operations::Manager::Edit().Clear(pkDefender);
    Reporting::Event::Send(Reporting::Event::Type(0x47261a7du, 0x599feed4u),
        pkAttacker->GetComponentID());
}

// Linux XP2 RVA 0x28d89a0
void Manager::ResolveRangedUnitVsUnitCombat(const Results& kResults, uint uiParentEventID) {
    Unit::Instance* pkAttacker = kResults.GetUnit(CombatMemberTypes::MEMBER_ATTACKER);
    Unit::Instance* pkDefender = kResults.GetUnit(CombatMemberTypes::MEMBER_DEFENDER);
    const Map::Plot::Instance* pkTargetPlot = Context::Globals::GetMap()->GetPlot(kResults.GetLocation());
    if (pkDefender && !pkTargetPlot)
        pkTargetPlot = Context::Globals::GetMap()->GetPlot(pkDefender->GetLocation());
    if (!pkAttacker || !pkDefender || !pkTargetPlot) return;

    const int iDamageToDefender = kResults.GetDamageTo(CombatMemberTypes::MEMBER_DEFENDER);
    const int iDamageToAttacker = kResults.GetDamageTo(CombatMemberTypes::MEMBER_ATTACKER);
    Unit::Manager::Edit().ChangeDamage(pkDefender, iDamageToDefender, pkAttacker->GetOwner());
    pkAttacker->EditExperience().ChangeExperience(
        kResults.GetExperience(CombatMemberTypes::MEMBER_ATTACKER));
    pkDefender->EditExperience().ChangeExperience(
        kResults.GetExperience(CombatMemberTypes::MEMBER_DEFENDER));
    AwardJointWarExperience(pkAttacker->GetOwner(), pkDefender->GetOwner(),
        kResults.GetLocation(), kResults.GetExperience(CombatMemberTypes::MEMBER_ATTACKER));
    AwardJointWarExperience(pkDefender->GetOwner(), pkAttacker->GetOwner(),
        kResults.GetLocation(), kResults.GetExperience(CombatMemberTypes::MEMBER_DEFENDER));

    if (pkDefender->IsDead()) {
        Game::Instance* pInstance = Context::Globals::GetGame();
        GameEffects::Instance* gameEffects = pInstance->GetGameEffects();
        GameEffects::CombatProposals& combatProposals = gameEffects->GetCombatProposals();
        GameEffects::ProposedCombat combat(pkAttacker, pkDefender, pkTargetPlot,
            CombatTypes::COMBAT_RANGED);
        const uint handle = combatProposals.ProposeCombat(combat);
        const GameEffects::ProposedCombat* combatReference = combatProposals.GetCombatInfo(handle);
        const bool bCanCaptureCombatUnits = combatReference->CanCaptureCombatUnits();
        bool bUnitCaptured = false;
        if (bCanCaptureCombatUnits && pkAttacker->GetDomain() == pkDefender->GetDomain()) {
            if (TryCaptureUnit(pkDefender, pkAttacker, pkTargetPlot->GetLocation(),
                    combatReference->GetCaptureUnitType(), bCanCaptureCombatUnits,
                    Player::CityID()) ==
                    CaptureResultTypes::CAPTURE_RESULT_CAPTURED) {
                bUnitCaptured = true;
                Localization::String szString;
                {
                    const Localization::String szLookup = Localization::Lookup(
                        "LOC_COMBAT_YOUR_UNIT_CAPTURED_ENEMY_UNIT");
                    szString = szLookup;
                }
                szString << Unit::CManager::GetTypeName(pkAttacker)
                    << Unit::CManager::GetTypeName(pkDefender);
                Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);

                {
                    const Localization::String szLookup = Localization::Lookup(
                        "LOC_COMBAT_YOUR_UNIT_WAS_CAPTURED_BY_ENEMY_UNIT");
                    szString = szLookup;
                }
                szString << Unit::CManager::GetTypeName(pkDefender)
                    << Unit::CManager::GetTypeName(pkAttacker);
                Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);
            }
        }
        if (!bUnitCaptured) {
            const RelicSource eRelicSource = pkDefender->GetReligion().IsRelicUponDeath();
            if (eRelicSource == RelicSource::RELIC_SOURCE_GOVERNOR)
                Context::Globals::EditPlayer(pkDefender->GetOwner()).EditReligion().CreateRelic(
                    pkDefender->GetLocation(), eRelicSource);
            const uint uiEventID = Reporting::Event::Send(Reporting::Event::Type(0x754cbd1bu),
                pkDefender->GetComponentID(), pkAttacker->GetComponentID());
            Localization::String szString;
            {
                const Localization::String szLookup = Localization::Lookup(
                    "LOC_COMBAT_YOUR_UNIT_DESTROYED_ENEMY");
                szString = szLookup;
            }
            szString << Unit::CManager::GetTypeName(pkAttacker) << iDamageToAttacker
                << Unit::CManager::GetTypeName(pkDefender);
            Reporting::Status::Send(uiEventID, pkAttacker->GetOwner(), szString);

            {
                const Localization::String szLookup = Localization::Lookup(
                    "LOC_COMBAT_YOUR_UNIT_DIED_DEFENDING");
                szString = szLookup;
            }
            szString << Unit::CManager::GetOwnerCivilizationAdjective(pkDefender)
                << Unit::CManager::GetTypeName(pkDefender)
                << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
                << Unit::CManager::GetTypeName(pkAttacker) << iDamageToAttacker;
            Reporting::Status::Send(uiEventID, pkDefender->GetOwner(), szString);
            SendUnitDeathNotification(pkDefender, pkAttacker, kResults.GetLocation(), szString);
        }
        combatProposals.ForgetCombat(handle);
    } else {
        Localization::String szString;
        {
            const Localization::String szLookup = Localization::Lookup(
                "LOC_COMBAT_YOUR_UNIT_BOMBARDED_ENEMY");
            szString = szLookup;
        }
        szString << Unit::CManager::GetTypeName(pkAttacker)
            << Unit::CManager::GetTypeName(pkDefender) << iDamageToDefender;
        Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);

        {
            const Localization::String szLookup = Localization::Lookup(
                "LOC_COMBAT_YOUR_UNIT_WAS_BOMBARDED_BY_ENEMY");
            szString = szLookup;
        }
        szString << Unit::CManager::GetTypeName(pkDefender)
            << Unit::CManager::GetTypeName(pkAttacker) << iDamageToDefender;
        Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);

        if (Context::Globals::GetConfiguration()->IsAnyMultiplayer()) {
            Localization::String szMessage = Localization::Lookup(
                "LOC_NOTIFICATION_UNIT_ATTACKED_MESSAGE");
            Localization::String szSummary = Localization::Lookup(
                "LOC_NOTIFICATION_UNIT_ATTACKED_SUMMARY");
            szSummary << Unit::CManager::GetTypeName(pkDefender)
                << Context::Globals::GetPlayer(pkAttacker->GetOwner()).GetCivilizationDescription();
            Reporting::Notification::Send(pkDefender->GetOwner(),
                Reporting::Notification::Type(0x1ed7d191u), pkDefender->GetLocation(),
                szMessage, szSummary);
        }
    }

    Unit::Operations::Manager::Edit().Clear(pkAttacker);
    Unit::Operations::Manager::Edit().Clear(pkDefender);
    pkAttacker->SetEligibleToHeal(pkAttacker->GetHealthModifiers().CanHealAfterAction());
}

} // namespace GameCore::Combat

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/City/Commands/Destroy.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Commands/Request.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/Rules/Players/Instance.hpp"
#include "GameCore/Rules/Units/Functions.hpp"
#include "GameCore/Rules/Units/Instance.hpp"

namespace GameCore::Combat {

// Linux XP2 RVA 0x28d8380
District::Instance* Manager::Capture(District::Instance* pkDistrict,
        PlayerTypes eCapturingPlayer, Unit::Instance* pkCapturingUnit) {
    City::Instance* pkCity = pkDistrict->EditCity();
    bool bIsCityCapture = pkDistrict->IsCityCenter();

    KillCaptureGarrisonUnits(pkDistrict, eCapturingPlayer, pkCapturingUnit, bIsCityCapture);
    RemoveDefensiveBuildings(pkDistrict);
    DestroyBuildingsOnCapture(pkDistrict);

    if (bIsCityCapture) {
        PlayerTypes ePreviousOwner = pkCity->GetOwner();
        bool bWasCapital = pkCity->IsCapital();
        bool bWasOriginalCapital = pkCity->IsOriginalCapital();
        (void)bWasCapital;
        (void)bWasOriginalCapital;
        const City::Districts& kCityDistricts = pkCity->GetDistricts();
        auto districtId = kCityDistricts.begin();
        const auto kCityDistrictEnd = kCityDistricts.end();
        for (; districtId != kCityDistrictEnd; ++districtId) {
            District::Instance* pkCityDistrict =
                pkCity->EditDistricts().EditDistrictByID(*districtId);
            if (!pkCityDistrict || pkCityDistrict == pkDistrict || pkCityDistrict->IsPillaged() ||
                pkCityDistrict->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON) <= 0)
                continue;
            KillCaptureGarrisonUnits(pkCityDistrict, eCapturingPlayer, pkCapturingUnit,
                bIsCityCapture);
        }

        bool bOccupiedBeforeCapture = pkCity->IsOccupied(true);
        PlayerTypes eOwnerBeforeOccupation = pkCity->GetOwnerBeforeOccupation();
        PlayerTypes eOriginalOwner = pkCity->GetOriginalOwner();
        PlayerTypes eOwnerBeforeCapture = pkCity->GetOwner();
        PlotCoord kOriginalLocation = pkCity->GetLocation();
        City::Commands::Request aiCityDispositionCommand;
        const Player::Instance& kCapturingPlayer =
            Player::Manager::GetInstance().GetPlayer(eCapturingPlayer);

        if (kCapturingPlayer.IsMajor()) {
            Context::Globals::GetGame()->GetSignals().OnPreCityConquered.Dispatch(
                eCapturingPlayer, pkCity, pkCapturingUnit);
            pkCity = City::Manager::Transfer(pkCity, eCapturingPlayer, CityTransferTypes::BY_COMBAT);
            Context::Globals::GetGame()->GetSignals().OnCityConquered.Dispatch(
                ePreviousOwner, pkCity);

            if (pkCapturingUnit &&
                kCapturingPlayer.GetUnits().IsUpgradeMilitaryFormationOnCityConquest()) {
                const MilitaryFormationTypes eMilitaryFormation = pkCapturingUnit->GetMilitaryFormation();
                if (eMilitaryFormation == MilitaryFormationTypes::CORPS_MILITARY_FORMATION) {
                    if (Rules::Units::Get().CanFormMilitaryFormation(eCapturingPlayer,
                            pkCapturingUnit->GetDomain(), MilitaryFormationTypes::ARMY_MILITARY_FORMATION,
                            pkCapturingUnit))
                        pkCapturingUnit->SetMilitaryFormation(MilitaryFormationTypes::ARMY_MILITARY_FORMATION);
                } else if (eMilitaryFormation == MilitaryFormationTypes::STANDARD_MILITARY_FORMATION &&
                        Rules::Units::Get().CanFormMilitaryFormation(eCapturingPlayer,
                            pkCapturingUnit->GetDomain(), MilitaryFormationTypes::CORPS_MILITARY_FORMATION,
                            pkCapturingUnit)) {
                    pkCapturingUnit->SetMilitaryFormation(MilitaryFormationTypes::CORPS_MILITARY_FORMATION);
                }
            }
        } else {
            City::Manager::Destroy(pkDistrict, false);
            return nullptr;
        }

        pkCity->SetOwnerBeforeOccupation(eOwnerBeforeOccupation);
        int iNumOptions = 1;
        if (!Context::Globals::GetParameters()->COMBAT_KEEP_ALL_CITIES_ON_CAPTURE()) {
            iNumOptions = 2;
            if (eOwnerBeforeOccupation == eCapturingPlayer) --iNumOptions;
            if (eOriginalOwner != eCapturingPlayer) ++iNumOptions;
            if (Rules::Players::Get().CanRaze(pkCity, eCapturingPlayer)) ++iNumOptions;
        }

        if (Context::Globals::GetPlayer(eCapturingPlayer).IsHuman()) {
            if (iNumOptions >= 2) {
                pkCity->SetJustConqueredFrom(eOwnerBeforeCapture);
                Reporting::Notification::Send(pkCity->GetOwner(),
                    Reporting::Notification::Type(0xdac0133bu), pkCity->GetLocation());
            } else if (Context::Globals::GetParameters()->COMBAT_KEEP_ALL_CITIES_ON_CAPTURE()) {
                Context::Globals::EditPlayer(pkCity->GetOwner()).EditDiplomacy().SetOccupyingOriginalCity(
                    pkCity->GetOwnerBeforeOccupation(), true);
                Context::Globals::GetGame()->GetSignals().OnCityOccupied.Dispatch(
                    pkCity->GetOwnerBeforeOccupation(), pkCity);
            }
        } else {
            pkCity->SetJustConqueredFrom(eOwnerBeforeCapture);
            const AI::CityDisposition aiCityDisposition =
                Player::Manager::GetInstance().GetPlayer(eCapturingPlayer)
                    .GetDiplomaticAI().DisposeOfCapturedCity(pkCity);
            switch (aiCityDisposition) {
            case AI::CityDisposition::OCCUPY:
                City::Commands::Destroy::MakeRequest(
                    City::Commands::Destroy::DirectiveTypes::KEEP, &aiCityDispositionCommand);
                break;
            case AI::CityDisposition::LIBERATE_PREVIOUS_OWNER:
                City::Commands::Destroy::MakeRequest(
                    City::Commands::Destroy::DirectiveTypes::LIBERATE_PREVIOUS_OWNER, &aiCityDispositionCommand);
                break;
            case AI::CityDisposition::LIBERATE_ORIGINAL_OWNER:
                City::Commands::Destroy::MakeRequest(
                    City::Commands::Destroy::DirectiveTypes::LIBERATE_FOUNDER, &aiCityDispositionCommand);
                break;
            case AI::CityDisposition::RAZE:
                City::Commands::Destroy::MakeRequest(
                    City::Commands::Destroy::DirectiveTypes::RAZE, &aiCityDispositionCommand);
                break;
            default:
                break;
            }
        }

        if (bOccupiedBeforeCapture) {
            if (eOwnerBeforeOccupation == eCapturingPlayer)
                pkCity->SetOccupied(false);
        } else {
            pkCity->SetOwnerBeforeOccupation(ePreviousOwner);
        }
        Context::Globals::EditPlayer(eCapturingPlayer).EditDiplomacy().CheckIfOccupyingCities(
            eOwnerBeforeOccupation);

        if (City::Commands::Manager::Edit().CanStart(pkCity, pkDistrict,
                aiCityDispositionCommand, false, nullptr)) {
            const PlotCoord kLocation = pkCity->GetLocation();
            City::Commands::Manager::Edit().Start(pkCity, pkDistrict, aiCityDispositionCommand);
            pkCity = City::CManager::EditCityAt(kLocation);
        }

        if (pkCity && pkCapturingUnit && pkCity->GetOwner() == pkCapturingUnit->GetOwner() &&
            pkCity->IsOccupied(false) && pkCity->HasCityBuildAI())
            pkCity->EditCityBuildAI().AssignDefender(pkCapturingUnit);

        return pkCity ? &pkCity->EditDistrict() : nullptr;
    }

    if (pkDistrict->IsDefensible()) {
        City::Instance* pkCity = pkDistrict->EditCity();
        City::Districts& kCityDistricts = pkCity->EditDistricts();
        const DistrictTypes eDistrictType = pkDistrict->GetType();
        kCityDistricts.SetPillaged(eDistrictType, pkDistrict->GetLocation(), true,
            PlayerTypes::NO_PLAYER, CityTransferTypes::NO_TRANSFER_TYPE);
        return pkDistrict;
    }
    return nullptr;
}

// Linux XP2 RVA 0x28d9cf0
void Manager::ResolveAirUnitVsLocationCombat(const Results& kResults, uint uiParentEventID) {
    Unit::Instance* pkAttacker = kResults.GetUnit(MEMBER_ATTACKER);
    Unit::Instance* pkInterceptor = kResults.GetUnit(MEMBER_INTERCEPTOR);
    Unit::Instance* pkAntiAir = kResults.GetUnit(MEMBER_ANTI_AIR);
    const Map::Plot::Instance* pkTargetPlot =
        Context::Globals::GetMap()->GetPlot(kResults.GetLocation());
    if (!pkAttacker || !pkTargetPlot) return;

    const int iAttackerMaxDamage = pkAttacker->GetMaxDamage();
    const int iStartingDamage = pkAttacker->GetDamage();
    const int iDamageAfterInteceptor = iStartingDamage +
        kResults.GetDamageFrom(MEMBER_INTERCEPTOR);
    const int iDamageAfterAA = iDamageAfterInteceptor +
        kResults.GetDamageFrom(MEMBER_ANTI_AIR);
    const bool bAttackerKilledByInterceptor = iDamageAfterInteceptor >= iAttackerMaxDamage;
    const bool bAttackerKilledByAA = iDamageAfterAA >= iAttackerMaxDamage;
    (void)kResults.GetFinalDamageTo(MEMBER_ATTACKER);

    Unit::Manager::Edit().ChangeDamage(pkAttacker,
        kResults.GetDamageTo(MEMBER_ATTACKER), PlayerTypes::NO_PLAYER);
    if (pkInterceptor) {
        Unit::Manager::Edit().ChangeDamage(pkInterceptor,
            kResults.GetDamageTo(MEMBER_INTERCEPTOR), pkInterceptor->GetOwner());
        pkInterceptor->EditExperience().ChangeExperience(
            kResults.GetExperience(MEMBER_INTERCEPTOR));
        AwardJointWarExperience(pkInterceptor->GetOwner(), pkAttacker->GetOwner(),
            kResults.GetLocation(), kResults.GetExperience(MEMBER_INTERCEPTOR));
        if (pkInterceptor->IsDead()) {
            ResolveInterceptorKilledByAttacker(pkAttacker, pkInterceptor,
                kResults, uiParentEventID);
        } else if (iDamageAfterInteceptor >= iAttackerMaxDamage) {
            ResolveAttackerKilledByInterceptor(pkAttacker, pkInterceptor,
                kResults, uiParentEventID);
        } else {
            ResolveNonFatalAttackerInterception(pkAttacker, pkInterceptor,
                kResults, uiParentEventID);
        }
    }

    if (pkAntiAir && !bAttackerKilledByInterceptor) {
        if (bAttackerKilledByAA && iDamageAfterInteceptor < iAttackerMaxDamage)
            ResolveAttackerKilledByAntiAir(pkAttacker, pkAntiAir, kResults, uiParentEventID);
        else
            ResolveNonFatalAttackerAntiAir(pkAttacker, pkAntiAir, kResults, uiParentEventID);
    }

    const int iDamageToAttackerFromInterceptor = kResults.GetDamageFrom(MEMBER_INTERCEPTOR);
    const int iDamageToInterceptor = kResults.GetDamageTo(MEMBER_INTERCEPTOR);
    (void)iDamageToAttackerFromInterceptor;
    (void)iDamageToInterceptor;
    PlayerTypes eDefendingPlayer =
        Context::Globals::EditMap()->GetPlot(kResults.GetLocation())->GetOwner();
    if (kResults.GetWMDType() != WMDTypes::NO_WMD && kResults.GetWMDStatus() == WMD_OK) {
        DetonateWMD(pkAttacker->GetOwner(), kResults.GetWMDType(), kResults.GetLocation());
        Localization::String szString;
        {
            const Localization::String szLookup =
                Localization::Lookup("LOC_COMBAT_YOUR_WMD_SUCCEEDED");
            szString = szLookup;
        }
        szString << Unit::CManager::GetTypeName(pkAttacker);
        Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);

        {
            const Localization::String szLookup =
                Localization::Lookup("LOC_COMBAT_ENEMY_WMD_SUCCEEDED");
            szString = szLookup;
        }
        szString << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker);
        szString << Unit::CManager::GetTypeName(pkAttacker);
        Reporting::Status::Send(uiParentEventID, eDefendingPlayer, szString);
    } else if (kResults.GetWMDStatus() == WMD_FAIL_ATTACKER_LOW_HEALTH) {
        Context::Globals::GetPlayer(pkAttacker->GetOwner()).EditWMDs().ChangeWeaponCount(
            kResults.GetWMDType(), -1);
        Localization::String szString;
        {
            const Localization::String szLookup =
                Localization::Lookup("LOC_COMBAT_YOUR_WMD_FAILED_HIGH_DAMAGE");
            szString = szLookup;
        }
        szString << Unit::CManager::GetTypeName(pkAttacker);
        Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);

        {
            const Localization::String szLookup =
                Localization::Lookup("LOC_COMBAT_ENEMY_WMD_FAILED_HIGH_DAMAGE");
            szString = szLookup;
        }
        szString << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker);
        szString << Unit::CManager::GetTypeName(pkAttacker);
        szString << kResults.GetDamageTo(MEMBER_ATTACKER);
        Reporting::Status::Send(uiParentEventID, eDefendingPlayer, szString);
    }

    eDefendingPlayer = PlayerTypes::NO_PLAYER;
    if (kResults.GetLocationIsPillaged()) {
        bool bPillageComplete = false;
        Player::Instance& pkPlayer =
            Context::Globals::GetPlayer(pkAttacker->GetOwner());
        Map::Plot::Instance* pkPlot = Context::Globals::EditMap()->EditPlot(kResults.GetLocation());
        eDefendingPlayer = pkPlot->GetOwner();
        ImprovementTypes eImprovement = pkPlot->GetImprovementType();
        BuildingTypes eBuildingToPillage = BuildingTypes::NO_BUILDING;
        DistrictTypes eDistrictToPillage = DistrictTypes::NO_DISTRICT;
        if (eImprovement != ImprovementTypes::NO_IMPROVEMENT) {
            Context::Globals::EditMap()->GetImprovementBuilder().SetImprovementPillaged(
                pkPlot, true, pkAttacker->GetOwner());
            pkPlayer.EditStats().ChangeNumPillagedTiles(1);
            bPillageComplete = true;
        } else {
            District::Instance* pkDistrict = City::CManager::EditDistrictAt(pkPlot->GetLocation());
            if (pkDistrict) {
                City::Instance* pkCity = pkDistrict->EditCity();
                eBuildingToPillage = pkDistrict->GetFirstPillagableBuilding();
                if (eBuildingToPillage != BuildingTypes::NO_BUILDING) {
                    pkCity->EditBuildings().SetPillaged(eBuildingToPillage, true, false,
                        pkAttacker->GetOwner());
                    bPillageComplete = true;
                } else if (pkDistrict->IsComplete() && !pkDistrict->IsPillaged() &&
                        !Definitions::GetDistrictDefinitions().At(static_cast<uint32_t>(pkDistrict->GetType()))->IsInternalOnly()) {
                    eDistrictToPillage = pkDistrict->GetType();
                    pkCity->EditDistricts().SetPillaged(pkDistrict->GetType(), pkDistrict->GetLocation(),
                        true, pkAttacker->GetOwner(), CityTransferTypes::NO_TRANSFER_TYPE);
                    bPillageComplete = true;
                }
            }
        }
        if (bPillageComplete) {
            Context::Globals::GetGame()->GetSignals().OnPillage.Dispatch(pkAttacker,
                eImprovement, eBuildingToPillage, eDistrictToPillage, pkPlot->GetIndex());
        }
    }

    pkAttacker->EditExperience().ChangeExperience(kResults.GetExperience(MEMBER_ATTACKER));
    if (eDefendingPlayer != PlayerTypes::NO_PLAYER)
        AwardJointWarExperience(pkAttacker->GetOwner(), eDefendingPlayer,
            kResults.GetLocation(), kResults.GetExperience(MEMBER_ATTACKER));
    Unit::Operations::Manager::Edit().Clear(pkAttacker);
    pkAttacker->SetEligibleToHeal(pkAttacker->GetHealthModifiers().CanHealAfterAction());
}

// Linux XP2 RVA 0x28d55f0
void Manager::ResolveAirCombat(const Results& kResults, uint uiParentEventID) {
    switch (kResults.GetWMDType() != WMDTypes::NO_WMD
            ? CombatVersusTypes::COMBAT_UNIT_VS_LOCATION : kResults.GetVersusType()) {
    case CombatVersusTypes::COMBAT_UNIT_VS_UNIT:
        ResolveAirUnitVsUnitCombat(kResults, uiParentEventID);
        return;
    case CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT:
        ResolveAirUnitVsDistrictCombat(kResults, uiParentEventID);
        return;
    case CombatVersusTypes::COMBAT_UNIT_VS_LOCATION:
        ResolveAirUnitVsLocationCombat(kResults, uiParentEventID);
        return;
    default: return;
    }
}

// Linux XP2 RVA 0x28da4f0
void Manager::ResolveAirUnitVsUnitCombat(const Results& kResults, uint uiParentEventID) {
    Unit::Instance* pkAttacker = kResults.GetUnit(MEMBER_ATTACKER);
    Unit::Instance* pkDefender = kResults.GetUnit(MEMBER_DEFENDER);
    Unit::Instance* pkInterceptor = kResults.GetUnit(MEMBER_INTERCEPTOR);
    Unit::Instance* pkAntiAir = kResults.GetUnit(MEMBER_ANTI_AIR);
    const Map::Plot::Instance* pkTargetPlot =
        Context::Globals::GetMap()->GetPlot(kResults.GetLocation());
    if (pkDefender && !pkTargetPlot)
        pkTargetPlot = Context::Globals::GetMap()->GetPlot(pkDefender->GetLocation());
    if (!pkAttacker || !pkDefender || !pkTargetPlot) return;

    const int iDamageToDefender = kResults.GetDamageTo(MEMBER_DEFENDER);
    const int iDamageToAttacker = kResults.GetDamageTo(MEMBER_ATTACKER);
    const int iAttackerMaxDamage = pkAttacker->GetMaxDamage();
    const int iStartingDamage = pkAttacker->GetDamage();
    const int iDamageAfterInterceptor = iStartingDamage +
        kResults.GetDamageFrom(MEMBER_INTERCEPTOR);
    const int iDamageAfterAntiAir = iDamageAfterInterceptor +
        kResults.GetDamageFrom(MEMBER_ANTI_AIR);
    const int iDamageAfterDefender = iDamageAfterAntiAir +
        kResults.GetDamageFrom(MEMBER_DEFENDER);
    const bool bAttackerKilledByInterceptor = iDamageAfterInterceptor >= iAttackerMaxDamage;
    const bool bAttackerKilledByAntiAir = iDamageAfterAntiAir >= iAttackerMaxDamage;
    const bool bAttackerKilledByDefender = iDamageAfterDefender >= iAttackerMaxDamage;
    (void)kResults.GetFinalDamageTo(MEMBER_ATTACKER);

    Unit::Manager::Edit().ChangeDamage(pkDefender, iDamageToDefender, pkAttacker->GetOwner());
    Unit::Manager::Edit().ChangeDamage(pkAttacker, iDamageToAttacker, pkDefender->GetOwner());

    if (pkInterceptor) {
        Unit::Manager::Edit().ChangeDamage(pkInterceptor,
            kResults.GetDamageTo(MEMBER_INTERCEPTOR), pkInterceptor->GetOwner());
        pkInterceptor->EditExperience().ChangeExperience(kResults.GetExperience(MEMBER_INTERCEPTOR));
        AwardJointWarExperience(pkInterceptor->GetOwner(), pkAttacker->GetOwner(),
            kResults.GetLocation(), kResults.GetExperience(MEMBER_INTERCEPTOR));
        if (pkInterceptor->IsDead())
            ResolveInterceptorKilledByAttacker(pkAttacker, pkInterceptor, kResults, uiParentEventID);
        else if (bAttackerKilledByInterceptor)
            ResolveAttackerKilledByInterceptor(pkAttacker, pkInterceptor, kResults, uiParentEventID);
        else
            ResolveNonFatalAttackerInterception(pkAttacker, pkInterceptor, kResults, uiParentEventID);
    }

    if (!bAttackerKilledByInterceptor && pkAntiAir) {
        if (bAttackerKilledByAntiAir && iDamageAfterInterceptor < iAttackerMaxDamage)
            ResolveAttackerKilledByAntiAir(pkAttacker, pkAntiAir, kResults, uiParentEventID);
        else
            ResolveNonFatalAttackerAntiAir(pkAttacker, pkAntiAir, kResults, uiParentEventID);
    }

    if (!bAttackerKilledByInterceptor && !bAttackerKilledByAntiAir) {
        if (bAttackerKilledByDefender) {
            const RelicSource eRelicSource = pkAttacker->GetReligion().IsRelicUponDeath();
            if (eRelicSource == RelicSource::RELIC_SOURCE_GOVERNOR)
                Context::Globals::EditPlayer(pkAttacker->GetOwner()).EditReligion().CreateRelic(
                    pkAttacker->GetLocation(), eRelicSource);
            const uint uiEventID = Reporting::Event::Send(Reporting::Event::Type(0x754cbd1bu),
                pkAttacker->GetComponentID(), pkDefender->GetComponentID());
            Localization::String szString;
            {
                const Localization::String szLookup =
                    Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_ATTACKING");
                szString = szLookup;
            }
            szString << Unit::CManager::GetTypeName(pkAttacker)
                << Unit::CManager::GetTypeName(pkDefender) << iDamageToAttacker;
            Reporting::Status::Send(uiEventID, pkAttacker->GetOwner(), szString);
            SendUnitDeathNotification(pkAttacker, pkDefender, kResults.GetLocation(), szString);
            {
                const Localization::String szLookup =
                    Localization::Lookup("LOC_COMBAT_YOU_KILLED_ENEMY_UNIT");
                szString = szLookup;
            }
            szString << Unit::CManager::GetOwnerCivilizationAdjective(pkDefender)
                << Unit::CManager::GetTypeName(pkDefender)
                << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
                << Unit::CManager::GetTypeName(pkAttacker)
                << kResults.GetDamageFrom(MEMBER_DEFENDER);
            Reporting::Status::Send(uiEventID, pkDefender->GetOwner(), szString);
        } else if (pkDefender->IsDead()) {
            const RelicSource eRelicSource = pkDefender->GetReligion().IsRelicUponDeath();
            if (eRelicSource == RelicSource::RELIC_SOURCE_GOVERNOR)
                Context::Globals::EditPlayer(pkDefender->GetOwner()).EditReligion().CreateRelic(
                    pkDefender->GetLocation(), eRelicSource);
            const uint uiEventID = Reporting::Event::Send(Reporting::Event::Type(0x754cbd1bu),
                pkDefender->GetComponentID(), pkAttacker->GetComponentID());
            Localization::String szString;
            {
                const Localization::String szLookup =
                    Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DESTROYED_ENEMY");
                szString = szLookup;
            }
            szString << Unit::CManager::GetTypeName(pkAttacker)
                << kResults.GetDamageFrom(MEMBER_DEFENDER)
                << Unit::CManager::GetTypeName(pkDefender);
            Reporting::Status::Send(uiEventID, pkAttacker->GetOwner(), szString);
            {
                const Localization::String szLookup =
                    Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_DEFENDING");
                szString = szLookup;
            }
            szString << Unit::CManager::GetOwnerCivilizationAdjective(pkDefender)
                << Unit::CManager::GetTypeName(pkDefender)
                << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
                << Unit::CManager::GetTypeName(pkAttacker)
                << kResults.GetDamageFrom(MEMBER_DEFENDER);
            Reporting::Status::Send(uiEventID, pkDefender->GetOwner(), szString);
            SendUnitDeathNotification(pkDefender, pkAttacker, kResults.GetLocation(), szString);
        } else {
            Localization::String szStringAttacker;
            Localization::String szStringDefender;
            if (kResults.GetType() == CombatTypes::COMBAT_BOMBARD &&
                    kResults.GetDefenderRetaliates()) {
                {
                    const Localization::String szLookup = Localization::Lookup(
                        "LOC_COMBAT_YOUR_UNIT_WITHDREW");
                    szStringAttacker = szLookup;
                }
                szStringAttacker << Unit::CManager::GetTypeName(pkAttacker)
                    << kResults.GetDamageFrom(MEMBER_DEFENDER)
                    << Unit::CManager::GetTypeName(pkDefender) << iDamageToAttacker;
                {
                    const Localization::String szLookup = Localization::Lookup(
                        "LOC_COMBAT_ENEMY_UNIT_WITHDREW");
                    szStringDefender = szLookup;
                }
                szStringDefender << Unit::CManager::GetTypeName(pkDefender) << iDamageToAttacker
                    << Unit::CManager::GetTypeName(pkAttacker)
                    << kResults.GetDamageFrom(MEMBER_DEFENDER);
            } else {
                if (kResults.GetAttackIsRanged()) {
                    {
                        const Localization::String szLookup = Localization::Lookup(
                            "LOC_COMBAT_YOUR_UNIT_STRAFED_ENEMY");
                        szStringAttacker = szLookup;
                    }
                    szStringAttacker << Unit::CManager::GetTypeName(pkAttacker)
                        << Unit::CManager::GetTypeName(pkDefender) << iDamageToDefender;
                    {
                        const Localization::String szLookup = Localization::Lookup(
                            "LOC_COMBAT_YOUR_UNIT_WAS_STRAFED_BY_ENEMY");
                        szStringDefender = szLookup;
                    }
                    szStringDefender << Unit::CManager::GetTypeName(pkDefender)
                        << Unit::CManager::GetTypeName(pkAttacker) << iDamageToDefender;
                } else if (kResults.GetAttackIsBombard()) {
                    if (pkAttacker->GetBombardCombat() > 0) {
                        {
                            const Localization::String szLookup = Localization::Lookup(
                                "LOC_COMBAT_YOUR_UNIT_BOMBARDED_ENEMY");
                            szStringAttacker = szLookup;
                        }
                        szStringAttacker << Unit::CManager::GetTypeName(pkAttacker)
                            << Unit::CManager::GetTypeName(pkDefender) << iDamageToDefender;
                        {
                            const Localization::String szLookup = Localization::Lookup(
                                "LOC_COMBAT_YOUR_UNIT_WAS_BOMBARDED_BY_ENEMY");
                            szStringDefender = szLookup;
                        }
                        szStringDefender << Unit::CManager::GetTypeName(pkDefender)
                            << Unit::CManager::GetTypeName(pkAttacker) << iDamageToDefender;
                    } else {
                        {
                            const Localization::String szLookup = Localization::Lookup(
                                "LOC_COMBAT_YOUR_UNIT_STRAFED_ENEMY");
                            szStringAttacker = szLookup;
                        }
                        szStringAttacker << Unit::CManager::GetTypeName(pkAttacker)
                            << Unit::CManager::GetTypeName(pkDefender) << iDamageToDefender;
                        {
                            const Localization::String szLookup = Localization::Lookup(
                                "LOC_COMBAT_YOUR_UNIT_WAS_STRAFED_BY_ENEMY");
                            szStringDefender = szLookup;
                        }
                        szStringDefender << Unit::CManager::GetTypeName(pkDefender)
                            << Unit::CManager::GetTypeName(pkAttacker) << iDamageToDefender;
                    }
                } else {
                    {
                        const Localization::String szLookup = Localization::Lookup(
                            "LOC_COMBAT_YOUR_UNIT_STRAFED_ENEMY");
                        szStringAttacker = szLookup;
                    }
                    szStringAttacker << Unit::CManager::GetTypeName(pkAttacker)
                        << Unit::CManager::GetTypeName(pkDefender) << iDamageToDefender;
                    {
                        const Localization::String szLookup = Localization::Lookup(
                            "LOC_COMBAT_YOUR_UNIT_WAS_STRAFED_BY_ENEMY");
                        szStringDefender = szLookup;
                    }
                    szStringDefender << Unit::CManager::GetTypeName(pkDefender)
                        << Unit::CManager::GetTypeName(pkAttacker) << iDamageToDefender;
                }
            }
            Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szStringAttacker);
            Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szStringDefender);
            if (Context::Globals::GetConfiguration()->IsAnyMultiplayer()) {
                Localization::String szMessage =
                    Localization::Lookup("LOC_NOTIFICATION_UNIT_ATTACKED_MESSAGE");
                Localization::String szSummary =
                    Localization::Lookup("LOC_NOTIFICATION_UNIT_ATTACKED_SUMMARY");
                szSummary << Unit::CManager::GetTypeName(pkDefender)
                    << Context::Globals::GetPlayer(pkAttacker->GetOwner()).GetCivilizationDescription();
                Reporting::Notification::Send(pkDefender->GetOwner(),
                    Reporting::Notification::Type(0x1ed7d191u), pkDefender->GetLocation(),
                    szMessage, szSummary);
            }
        }
    }

    pkAttacker->EditExperience().ChangeExperience(kResults.GetExperience(MEMBER_ATTACKER));
    pkDefender->EditExperience().ChangeExperience(kResults.GetExperience(MEMBER_DEFENDER));
    AwardJointWarExperience(pkDefender->GetOwner(), pkAttacker->GetOwner(),
        kResults.GetLocation(), kResults.GetExperience(MEMBER_DEFENDER));
    AwardJointWarExperience(pkAttacker->GetOwner(), pkDefender->GetOwner(),
        kResults.GetLocation(), kResults.GetExperience(MEMBER_ATTACKER));
    Unit::Operations::Manager::Edit().Clear(pkAttacker);
    Unit::Operations::Manager::Edit().Clear(pkDefender);
    Formation::Instance* pkAttackerFormation = pkAttacker->EditFormation();
    pkAttacker->SetEligibleToHeal(pkAttacker->GetHealthModifiers().CanHealAfterAction());
    pkAttackerFormation->FinishMoves();
    pkAttackerFormation->SyncMovesRemaining();
}

// Linux XP2 RVA 0x28d63e0
void Manager::ResolveMeleeUnitVsUnitCombat(const Results& kResults, uint uiParentEventID) {
    Unit::Instance* pkAttacker = kResults.GetUnit(MEMBER_ATTACKER);
    Unit::Instance* pkDefender = kResults.GetUnit(MEMBER_DEFENDER);
    const Map::Plot::Instance* pkTargetPlot =
        Context::Globals::GetMap()->GetPlot(kResults.GetLocation());
    if (pkDefender && !pkTargetPlot)
        pkTargetPlot = Context::Globals::GetMap()->GetPlot(pkDefender->GetLocation());

    bool bCombatUnitCaptured = false;
    if (pkAttacker && pkDefender && pkTargetPlot && pkDefender->IsCombat()) {
        int iDamageToAttacker = kResults.GetDamageTo(MEMBER_ATTACKER);
        int iDamageToDefender = kResults.GetDamageTo(MEMBER_DEFENDER);
        Unit::Manager::Edit().ChangeDamage(pkDefender, iDamageToDefender,
            pkAttacker->GetOwner());
        Unit::Manager::Edit().ChangeDamage(pkAttacker, iDamageToAttacker,
            pkDefender->GetOwner());
        pkDefender->EditExperience().ChangeExperience(kResults.GetExperience(MEMBER_DEFENDER));
        pkAttacker->EditExperience().ChangeExperience(kResults.GetExperience(MEMBER_ATTACKER));
        AwardJointWarExperience(pkDefender->GetOwner(), pkAttacker->GetOwner(),
            kResults.GetLocation(), kResults.GetExperience(MEMBER_DEFENDER));
        AwardJointWarExperience(pkAttacker->GetOwner(), pkDefender->GetOwner(),
            kResults.GetLocation(), kResults.GetExperience(MEMBER_ATTACKER));

        if (pkAttacker->IsDead()) {
            RelicSource eRelicSource = pkAttacker->GetReligion().IsRelicUponDeath();
            if (eRelicSource == RelicSource::RELIC_SOURCE_GOVERNOR)
                Context::Globals::EditPlayer(pkAttacker->GetOwner()).EditReligion().CreateRelic(
                    pkAttacker->GetLocation(), eRelicSource);

            const uint uiEventID = Reporting::Event::Send(Reporting::Event::Type(0x754cbd1bu),
                pkAttacker->GetComponentID(), pkDefender->GetComponentID());
            Localization::String szString;
            {
                const Localization::String szLookup =
                    Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_ATTACKING");
                szString = szLookup;
            }
            szString << Unit::CManager::GetTypeName(pkAttacker)
                << Unit::CManager::GetTypeName(pkDefender) << iDamageToAttacker;
            Reporting::Status::Send(uiEventID, pkAttacker->GetOwner(), szString);
            SendUnitDeathNotification(pkAttacker, pkDefender, kResults.GetLocation(), szString);
            {
                const Localization::String szLookup =
                    Localization::Lookup("LOC_COMBAT_YOU_KILLED_ENEMY_UNIT");
                szString = szLookup;
            }
            szString << Unit::CManager::GetOwnerCivilizationAdjective(pkDefender)
                << Unit::CManager::GetTypeName(pkDefender)
                << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
                << Unit::CManager::GetTypeName(pkAttacker) << iDamageToAttacker;
            Reporting::Status::Send(uiEventID, pkDefender->GetOwner(), szString);
        } else if (pkDefender->IsDead()) {
            RelicSource eRelicSource = pkDefender->GetReligion().IsRelicUponDeath();
            if (eRelicSource == RelicSource::RELIC_SOURCE_GOVERNOR)
                Context::Globals::EditPlayer(pkDefender->GetOwner()).EditReligion().CreateRelic(
                    pkDefender->GetLocation(), eRelicSource);

            Reporting::Event::Send(Reporting::Event::Type(0x754cbd1bu),
                pkDefender->GetComponentID(), pkAttacker->GetComponentID());
            Game::Instance* pInstance = Context::Globals::GetGame();
            GameEffects::Instance* gameEffects = pInstance->GetGameEffects();
            GameEffects::CombatProposals& combatProposals = gameEffects->GetCombatProposals();
            GameEffects::ProposedCombat combat(pkAttacker, pkDefender, pkTargetPlot,
                CombatTypes::COMBAT_MELEE);
            const uint uiCombatHandle = combatProposals.ProposeCombat(combat);
            const GameEffects::ProposedCombat* pkCombat =
                combatProposals.GetCombatInfo(uiCombatHandle);
            bool bCanCaptureCombatUnits = pkCombat->CanCaptureCombatUnits();
            if (bCanCaptureCombatUnits && pkAttacker->GetDomain() == pkDefender->GetDomain()) {
                const UnitTypes eCaptureUnitType = pkCombat->GetCaptureUnitType();
                if (TryCaptureUnit(pkDefender, pkAttacker, pkTargetPlot->GetLocation(),
                        eCaptureUnitType, bCanCaptureCombatUnits, Player::CityID()) ==
                        CaptureResultTypes::CAPTURE_RESULT_CAPTURED) {
                    bCombatUnitCaptured = true;
                    Localization::String szString;
                    {
                        const Localization::String szLookup = Localization::Lookup(
                            "LOC_COMBAT_YOUR_UNIT_CAPTURED_ENEMY_UNIT");
                        szString = szLookup;
                    }
                    szString << Unit::CManager::GetTypeName(pkAttacker)
                        << Unit::CManager::GetTypeName(pkDefender);
                    Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);
                    {
                        const Localization::String szLookup = Localization::Lookup(
                            "LOC_COMBAT_YOUR_UNIT_WAS_CAPTURED_BY_ENEMY_UNIT");
                        szString = szLookup;
                    }
                    szString << Unit::CManager::GetTypeName(pkDefender)
                        << Unit::CManager::GetTypeName(pkAttacker);
                    Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);
                }
            }
            if (!bCombatUnitCaptured) {
                Localization::String szString;
                {
                    const Localization::String szLookup = Localization::Lookup(
                        "LOC_COMBAT_YOUR_UNIT_DESTROYED_ENEMY");
                    szString = szLookup;
                }
                szString << Unit::CManager::GetTypeName(pkAttacker) << iDamageToAttacker
                    << Unit::CManager::GetTypeName(pkDefender);
                Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);
                {
                    const Localization::String szLookup = Localization::Lookup(
                        "LOC_COMBAT_YOUR_UNIT_DIED_DEFENDING");
                    szString = szLookup;
                }
                szString << Unit::CManager::GetOwnerCivilizationAdjective(pkDefender)
                    << Unit::CManager::GetTypeName(pkDefender)
                    << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
                    << Unit::CManager::GetTypeName(pkAttacker) << iDamageToAttacker;
                Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);
                SendUnitDeathNotification(pkDefender, pkAttacker, kResults.GetLocation(), szString);
            }
            combatProposals.ForgetCombat(uiCombatHandle);
        } else {
            Localization::String szString;
            {
                const Localization::String szLookup =
                    Localization::Lookup("LOC_COMBAT_YOUR_UNIT_WITHDREW");
                szString = szLookup;
            }
            szString << Unit::CManager::GetTypeName(pkAttacker) << iDamageToDefender
                << Unit::CManager::GetTypeName(pkDefender) << iDamageToAttacker;
            Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);
            {
                const Localization::String szLookup =
                    Localization::Lookup("LOC_COMBAT_ENEMY_UNIT_WITHDREW");
                szString = szLookup;
            }
            szString << Unit::CManager::GetTypeName(pkDefender) << iDamageToAttacker
                << Unit::CManager::GetTypeName(pkAttacker) << iDamageToDefender;
            Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);
            if (Context::Globals::GetConfiguration()->IsAnyMultiplayer()) {
                Localization::String szMessage = Localization::Lookup(
                    "LOC_NOTIFICATION_UNIT_ATTACKED_MESSAGE");
                Localization::String szSummary = Localization::Lookup(
                    "LOC_NOTIFICATION_UNIT_ATTACKED_SUMMARY");
                szSummary << Unit::CManager::GetTypeName(pkDefender)
                    << Context::Globals::GetPlayer(pkAttacker->GetOwner()).GetCivilizationDescription();
                Reporting::Notification::Send(pkDefender->GetOwner(),
                    Reporting::Notification::Type(0x1ed7d191u), pkDefender->GetLocation(),
                    szMessage, szSummary);
            }
        }
    }

    if (pkAttacker) Unit::Operations::Manager::Edit().Clear(pkAttacker);
    if (pkDefender) Unit::Operations::Manager::Edit().Clear(pkDefender);
    if (!pkAttacker || pkAttacker->IsDead()) return;
    if (pkAttacker->IsSuicide()) {
        Unit::Manager::Edit().Kill(pkAttacker, true, PlayerTypes::NO_PLAYER);
        return;
    }
    Formation::Instance* pkAttackerFormation = pkAttacker->EditFormation();
    if (pkTargetPlot) {
        const Map::Plot::Instance* pkFromPlot =
            Context::Globals::GetMap()->GetPlot(pkAttacker->GetLocation());
        const DomainTypes eMovementDomain = pkTargetPlot->IsWater()
            ? DomainTypes::DOMAIN_SEA : DomainTypes::NO_DOMAIN;
        FixedPoint xMovementCost = Formation::Movement::MovementCost(pkAttackerFormation,
            pkFromPlot, pkTargetPlot, pkTargetPlot,
            pkAttackerFormation->GetBaseMoves(eMovementDomain),
            FixedPoint(pkAttackerFormation->GetMaxMoves()), FixedPoint(0), 0);
        const Map::ComponentIDFixedVector& kPlotUnits = Context::Globals::GetMap()->GetUnits().GetUnits(
            pkTargetPlot->GetLocation(), pkAttackerFormation->GetLocationLayer());
        bool bEnemyCombatUnit = false;
        const bool bAnyEnemyUnitPresent = Unit::Placement::HasVisibleEnemyUnit(
            pkAttackerFormation, kPlotUnits, &bEnemyCombatUnit);
        if (!kResults.GetAttackerAdvances() ||
                (bAnyEnemyUnitPresent && bEnemyCombatUnit) ||
                IsEnemyDefensibleDistrict(pkTargetPlot->GetLocation(), pkAttacker->GetOwner())) {
            pkAttacker->ChangeMovesRemaining(-xMovementCost);
            pkAttackerFormation->SyncMovesRemaining();
        } else {
            pkAttackerFormation->ChangeMovesRemaining(-xMovementCost);
            bool bCaptureCancelsAdvance = false;
            for (int i = static_cast<int>(kPlotUnits.size()); i > 0; --i) {
                Unit::Instance* pkPlotUnit = Unit::CManager::EditUnit(kPlotUnits[i - 1]);
                if (bCombatUnitCaptured && pkPlotUnit && pkPlotUnit->IsCombat())
                    bCaptureCancelsAdvance = true;
                if (!pkPlotUnit || pkPlotUnit->IsDelayedDeath() || pkPlotUnit->IsCombat() ||
                        !Context::Globals::GetPlayer(pkAttackerFormation->GetOwner()).IsAtWarWith(
                            pkPlotUnit->GetOwner()))
                    continue;
                if (TryCaptureUnit(pkPlotUnit, pkAttacker, pkPlotUnit->GetLocation(),
                        UnitTypes::NO_UNIT, false, Player::CityID()) ==
                        CaptureResultTypes::CAPTURE_RESULT_FAILED) {
                    Unit::Manager::Edit().Kill(pkPlotUnit, true, pkAttackerFormation->GetOwner());
                    Localization::String szString;
                    {
                        const Localization::String szLookup = Localization::Lookup(
                            "LOC_COMBAT_YOUR_UNIT_DESTROYED_ENEMY");
                        szString = szLookup;
                    }
                    szString << Unit::CManager::GetTypeName(pkAttacker)
                        << Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS()
                        << Unit::CManager::GetTypeName(pkPlotUnit);
                    Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);
                    const Localization::String szLookup = Localization::Lookup(
                        "LOC_COMBAT_YOUR_UNIT_DIED_DEFENDING");
                    szString = szLookup;
                    szString << Unit::CManager::GetOwnerCivilizationAdjective(pkPlotUnit)
                        << Unit::CManager::GetTypeName(pkPlotUnit)
                        << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
                        << Unit::CManager::GetTypeName(pkAttacker) << 0;
                    SendUnitDeathNotification(pkPlotUnit, pkAttacker,
                        kResults.GetLocation(), szString);
                    if (pkPlotUnit->GetReligion().GetReligiousStrength() > 0)
                        Context::Globals::GetPlayer(pkAttackerFormation->GetOwner()).EditReligion()
                            .ApplyReligiousCombatImpact(ReligionTypes::NO_RELIGION,
                                pkPlotUnit->GetReligion().GetReligionType(),
                                pkTargetPlot->GetLocation(), pkAttackerFormation->GetOwner(), true);
                }
            }
            if (bCaptureCancelsAdvance) {
                Unit::Placement::Set(pkAttackerFormation, pkAttacker->GetLocation(), 3, 1);
                Unit::Placement::CompleteMovement(pkAttackerFormation);
            } else if (kResults.GetAttackerAdvancedVisualization()) {
                auto& kPlayer = Context::Globals::GetPlayer(pkAttackerFormation->GetOwner());
                uint uiCount = pkAttackerFormation->GetUnitCount();
                for (uint uiIndex = 0; uiIndex < uiCount; ++uiIndex) {
                    Unit::Instance* pkUnit = kPlayer.GetUnits().Find(
                        pkAttackerFormation->GetUnitID(uiIndex));
                    if (!pkUnit) continue;
                    if (pkUnit == pkAttacker) {
                        Unit::Placement::Set(pkUnit, pkTargetPlot->GetLocation(), 1, 0);
                    } else {
                        Unit::Placement::Set(pkUnit, pkTargetPlot->GetLocation(), 3, 1);
                        Unit::Placement::CompleteMovement(pkAttackerFormation);
                    }
                }
            } else {
                Unit::Placement::Set(pkAttackerFormation, pkTargetPlot->GetLocation(), 3, 1);
                Unit::Placement::CompleteMovement(pkAttackerFormation);
            }
        }
    }
    pkAttacker->SetEligibleToHeal(pkAttacker->GetHealthModifiers().CanHealAfterAction());
}

// Linux XP2 RVA 0x28d75d0
void Manager::ResolveMeleeUnitVsDistrictCombat(const Results& kResults, uint uiParentEventID) {
    Unit::Instance* pkAttacker = kResults.GetUnit(MEMBER_ATTACKER);
    District::Instance* pkDefender = kResults.GetDistrict(MEMBER_DEFENDER);
    const Map::Plot::Instance* pkTargetPlot =
        Context::Globals::GetMap()->GetPlot(kResults.GetLocation());
    if (pkDefender && !pkTargetPlot)
        pkTargetPlot = Context::Globals::GetMap()->GetPlot(pkDefender->GetLocation());

    if (pkAttacker && pkDefender && pkTargetPlot) {
        int iDamageToAttacker = kResults.GetDamageTo(MEMBER_ATTACKER);
        int iDamageToDistrict = kResults.GetDamageTo(MEMBER_DEFENDER);
        int iDamageToDistrictDefenses = kResults.GetDefenseDamageTo(MEMBER_DEFENDER);
        (void)kResults.GetDefenseType();
        Unit::Manager::Edit().ChangeDamage(pkAttacker, iDamageToAttacker, pkDefender->GetOwner());

        Localization::String szString;
        if (iDamageToDistrictDefenses > 0 &&
                pkDefender->GetCity()->GetCombat().GetOuterDefenseHitPoints() > 0) {
            City::Manager::ChangeDamage(pkDefender, iDamageToDistrictDefenses,
                DefenseTypes::DISTRICT_DEFENSE_OUTER, pkAttacker->GetOwner());
            City::Manager::ChangeDamage(pkDefender, iDamageToDistrict,
                DefenseTypes::DISTRICT_DEFENSE_GARRISON, pkAttacker->GetOwner());
            {
                const Localization::String szLookup = Localization::Lookup(
                    "LOC_COMBAT_YOUR_UNIT_ATTACKED_ENEMY_DISTRICT_DEFENSES");
                szString = szLookup;
            }
            szString << Unit::CManager::GetTypeName(pkAttacker)
                << City::CManager::GetTypeName(pkDefender) << iDamageToDistrict
                << iDamageToDistrictDefenses;
            Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);
            {
                const Localization::String szLookup = Localization::Lookup(
                    "LOC_COMBAT_YOUR_DISTRICT_DEFENSE_WAS_ATTACKED_BY_ENEMY");
                szString = szLookup;
            }
            szString << City::CManager::GetTypeName(pkDefender)
                << Unit::CManager::GetTypeName(pkAttacker) << iDamageToDistrict
                << iDamageToDistrictDefenses;
            Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);
        } else {
            City::Manager::ChangeDamage(pkDefender, iDamageToDistrict,
                DefenseTypes::DISTRICT_DEFENSE_GARRISON, pkAttacker->GetOwner());
            {
                const Localization::String szLookup = Localization::Lookup(
                    "LOC_COMBAT_YOUR_UNIT_ATTACKED_ENEMY_DISTRICT");
                szString = szLookup;
            }
            szString << Unit::CManager::GetTypeName(pkAttacker)
                << City::CManager::GetTypeName(pkDefender) << iDamageToDistrict;
            Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);
            {
                const Localization::String szLookup = Localization::Lookup(
                    "LOC_COMBAT_YOUR_DISTRICT_WAS_ATTACKED_BY_ENEMY");
                szString = szLookup;
            }
            szString << City::CManager::GetTypeName(pkDefender)
                << Unit::CManager::GetTypeName(pkAttacker) << iDamageToDistrict;
            Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);
        }

        pkAttacker->EditExperience().ChangeExperience(kResults.GetExperience(MEMBER_ATTACKER));
        AwardJointWarExperience(pkDefender->GetOwner(), pkAttacker->GetOwner(),
            kResults.GetLocation(), kResults.GetExperience(MEMBER_DEFENDER));

        if (pkAttacker->IsDead()) {
            Localization::String szDeathString;
            RelicSource eRelicSource = pkAttacker->GetReligion().IsRelicUponDeath();
            if (eRelicSource == RelicSource::RELIC_SOURCE_GOVERNOR)
                Context::Globals::EditPlayer(pkAttacker->GetOwner()).EditReligion().CreateRelic(
                    pkAttacker->GetLocation(), eRelicSource);

            Reporting::Event::Send(Reporting::Event::Type(0x754cbd1bu),
                pkAttacker->GetComponentID(), pkDefender->GetComponentID());
            {
                const Localization::String szLookup =
                    Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_ATTACKING");
                szDeathString = szLookup;
            }
            szDeathString << Unit::CManager::GetTypeName(pkAttacker)
                << City::CManager::GetTypeName(pkDefender) << iDamageToAttacker;
            Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szDeathString);
            SendUnitDeathNotification(pkAttacker, nullptr, kResults.GetLocation(), szDeathString);
            {
                const Localization::String szLookup = Localization::Lookup(
                    "LOC_COMBAT_YOU_KILLED_ENEMY_UNIT_DEFENDING_CITY");
                szDeathString = szLookup;
            }
            szDeathString << City::CManager::GetOwnerCivilizationAdjective(pkDefender)
                << pkDefender->GetCity()->GetName()
                << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
                << Unit::CManager::GetTypeName(pkAttacker) << iDamageToAttacker;
            Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szDeathString);
        } else {
            Localization::String szCaptureString;
            if (pkDefender->HasMaxDamage() && pkDefender->IsCityCenter()) {
                {
                    const Localization::String szLookup = Localization::Lookup(
                        "LOC_COMBAT_YOUR_UNIT_CAPTURED_ENEMY_CITY");
                    szCaptureString = szLookup;
                }
                szCaptureString << Unit::CManager::GetTypeName(pkAttacker) << iDamageToAttacker
                    << pkDefender->GetCity()->GetName();
                Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szCaptureString);
                {
                    const Localization::String szLookup = Localization::Lookup(
                        "LOC_COMBAT_YOUR_CITY_WAS_CAPTURED");
                    szCaptureString = szLookup;
                }
                szCaptureString << pkDefender->GetCity()->GetName()
                    << Unit::CManager::GetTypeName(pkAttacker);
                Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szCaptureString);
            }
            if (pkDefender->HasMaxDamage())
                Capture(pkDefender, pkAttacker->GetOwner(), pkAttacker);
        }
    }

    if (pkAttacker) Unit::Operations::Manager::Edit().Clear(pkAttacker);
    if (!pkAttacker || pkAttacker->IsDead()) return;
    if (pkAttacker->IsSuicide()) {
        Unit::Manager::Edit().Kill(pkAttacker, true, PlayerTypes::NO_PLAYER);
        return;
    }
    if (!pkTargetPlot) return;

    Formation::Instance* pkAttackerFormation = pkAttacker->EditFormation();
    const Map::Plot::Instance* pkFromPlot = Map::GetInstance().GetPlot(pkAttacker->GetLocation());
    const DomainTypes eMovementDomain = pkTargetPlot->IsWater()
        ? DomainTypes::DOMAIN_SEA : DomainTypes::NO_DOMAIN;
    FixedPoint xMovementCost = Formation::Movement::MovementCost(pkAttackerFormation,
        pkFromPlot, pkTargetPlot, pkTargetPlot,
        pkAttackerFormation->GetBaseMoves(eMovementDomain),
        FixedPoint(pkAttackerFormation->GetMaxMoves()), FixedPoint(0), 0);
    pkAttackerFormation->ChangeMovesRemaining(-xMovementCost);

    const Map::ComponentIDFixedVector& kPlotUnits = Map::GetInstance().GetUnits().GetUnits(
        pkTargetPlot->GetLocation(), pkAttackerFormation->GetLocationLayer());
    if (!kResults.GetAttackerAdvances() || Unit::Placement::HasVisibleEnemyUnit(
            pkAttackerFormation, kPlotUnits) ||
            IsEnemyDefensibleDistrict(pkTargetPlot->GetLocation(), pkAttacker->GetOwner()))
        return;

    if (kResults.GetAttackerAdvancedVisualization())
        Unit::Placement::Set(pkAttackerFormation, pkTargetPlot->GetLocation(), 1, 0);
    else {
        Unit::Placement::Set(pkAttackerFormation, pkTargetPlot->GetLocation(), 3, 1);
        Unit::Placement::CompleteMovement(pkAttackerFormation);
    }
}

// Linux XP2 RVA 0x28db470
void Manager::ResolveAirUnitVsDistrictCombat(const Results& kResults, uint uiParentEventID) {
    Unit::Instance* pkAttacker = kResults.GetUnit(MEMBER_ATTACKER);
    District::Instance* pkDefender = kResults.GetDistrict(MEMBER_DEFENDER);
    Unit::Instance* pkInterceptor = kResults.GetUnit(MEMBER_INTERCEPTOR);
    Unit::Instance* pkAntiAir = kResults.GetUnit(MEMBER_ANTI_AIR);
    const Map::Plot::Instance* pkTargetPlot =
        Context::Globals::GetMap()->GetPlot(kResults.GetLocation());
    if (pkDefender && !pkTargetPlot)
        pkTargetPlot = Context::Globals::GetMap()->GetPlot(pkDefender->GetLocation());
    if (!pkAttacker || !pkDefender || !pkTargetPlot) return;

    const int iDamageToAttacker = kResults.GetDamageTo(MEMBER_ATTACKER);
    const int iDamageToDistrict = kResults.GetDamageTo(MEMBER_DEFENDER);
    const int iDamageToDistrictDefenses = kResults.GetDefenseDamageTo(MEMBER_DEFENDER);
    const int iAttackerMaxDamage = pkAttacker->GetMaxDamage();
    const int iStartingDamage = pkAttacker->GetDamage();
    const int iDamageAfterInteceptor = iStartingDamage +
        kResults.GetDamageFrom(MEMBER_INTERCEPTOR);
    const int iDamageAfterAA = iDamageAfterInteceptor +
        kResults.GetDamageFrom(MEMBER_ANTI_AIR);
    const int iCheck = kResults.GetFinalDamageTo(MEMBER_ATTACKER);
    const bool bAttackerKilledByAA = iDamageAfterAA >= iAttackerMaxDamage;
    const bool bAttackerKilledByInterceptor = iDamageAfterInteceptor >= iAttackerMaxDamage;
    (void)iCheck;

    Unit::Manager::Edit().ChangeDamage(pkAttacker, iDamageToAttacker, pkDefender->GetOwner());
    Localization::String szString;
    if (pkInterceptor) {
        Unit::Manager::Edit().ChangeDamage(pkInterceptor,
            kResults.GetDamageTo(MEMBER_INTERCEPTOR), pkInterceptor->GetOwner());
        pkInterceptor->EditExperience().ChangeExperience(kResults.GetExperience(MEMBER_INTERCEPTOR));
        AwardJointWarExperience(pkInterceptor->GetOwner(), pkAttacker->GetOwner(),
            kResults.GetLocation(), kResults.GetExperience(MEMBER_INTERCEPTOR));
        if (pkInterceptor->IsDead())
            ResolveInterceptorKilledByAttacker(pkAttacker, pkInterceptor, kResults, uiParentEventID);
        else if (bAttackerKilledByInterceptor)
            ResolveAttackerKilledByInterceptor(pkAttacker, pkInterceptor, kResults, uiParentEventID);
        else
            ResolveNonFatalAttackerInterception(pkAttacker, pkInterceptor, kResults, uiParentEventID);
    }
    if (pkAntiAir && !bAttackerKilledByInterceptor) {
        if (bAttackerKilledByAA)
            ResolveAttackerKilledByAntiAir(pkAttacker, pkAntiAir, kResults, uiParentEventID);
        else
            ResolveNonFatalAttackerAntiAir(pkAttacker, pkAntiAir, kResults, uiParentEventID);
    }

    if (iDamageToDistrictDefenses > 0 &&
            pkDefender->GetCity()->GetCombat().GetOuterDefenseHitPoints() > 0) {
        City::Manager::ChangeDamage(pkDefender, iDamageToDistrictDefenses,
            DefenseTypes::DISTRICT_DEFENSE_OUTER, pkAttacker->GetOwner());
        City::Manager::ChangeDamage(pkDefender, iDamageToDistrict,
            DefenseTypes::DISTRICT_DEFENSE_GARRISON, pkAttacker->GetOwner());
        {
            const Localization::String szLookup =
                Localization::Lookup("LOC_COMBAT_YOUR_UNIT_ATTACKED_ENEMY_DISTRICT_DEFENSES");
            szString = szLookup;
        }
        szString << Unit::CManager::GetTypeName(pkAttacker)
            << City::CManager::GetTypeName(pkDefender) << iDamageToDistrict
            << iDamageToDistrictDefenses;
        Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);
        {
            const Localization::String szLookup =
                Localization::Lookup("LOC_COMBAT_YOUR_DISTRICT_DEFENSE_WAS_ATTACKED_BY_ENEMY");
            szString = szLookup;
        }
        szString << City::CManager::GetTypeName(pkDefender)
            << Unit::CManager::GetTypeName(pkAttacker) << iDamageToDistrict
            << iDamageToDistrictDefenses;
        Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);
    } else {
        City::Manager::ChangeDamage(pkDefender, iDamageToDistrict,
            DefenseTypes::DISTRICT_DEFENSE_GARRISON, pkAttacker->GetOwner());
        {
            const Localization::String szLookup =
                Localization::Lookup("LOC_COMBAT_YOUR_UNIT_ATTACKED_ENEMY_DISTRICT");
            szString = szLookup;
        }
        szString << Unit::CManager::GetTypeName(pkAttacker)
            << City::CManager::GetTypeName(pkDefender) << iDamageToDistrict;
        Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);
        {
            const Localization::String szLookup =
                Localization::Lookup("LOC_COMBAT_YOUR_DISTRICT_WAS_ATTACKED_BY_ENEMY");
            szString = szLookup;
        }
        szString << City::CManager::GetTypeName(pkDefender)
            << Unit::CManager::GetTypeName(pkAttacker) << iDamageToDistrict;
        Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);
    }

    pkAttacker->EditExperience().ChangeExperience(kResults.GetExperience(MEMBER_ATTACKER));
    AwardJointWarExperience(pkAttacker->GetOwner(), pkDefender->GetOwner(),
        kResults.GetLocation(), kResults.GetExperience(MEMBER_ATTACKER));
    Unit::Operations::Manager::Edit().Clear(pkAttacker);
    pkAttacker->SetEligibleToHeal(pkAttacker->GetHealthModifiers().CanHealAfterAction());
}

// Linux XP2 RVA 0x28cf3f0
bool Manager::GenerateReligiousCombatResults(Results* pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults) {
    if (!pkCombatResults) return false;
    switch (pkCombatResults->GetVersusType()) {
    case CombatVersusTypes::COMBAT_UNIT_VS_UNIT:
        GenerateReligiousUnitVsUnitCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
        return true;
    default: return false;
    }
}

// Linux XP2 RVA 0x28d56a0
void Manager::ResolveReligiousCombat(const Results& kResults, uint uiParentEventID) {
    switch (kResults.GetVersusType()) {
    case CombatVersusTypes::COMBAT_UNIT_VS_UNIT:
        ResolveReligiousUnitVsUnitCombat(kResults, uiParentEventID);
        return;
    default: return;
    }
}

// Linux XP2 RVA 0x28ddac0
void Manager::ResolveReligiousUnitVsUnitCombat(const Results& kResults, uint uiParentEventID) {
    Unit::Instance* pkAttacker = kResults.GetUnit(CombatMemberTypes::MEMBER_ATTACKER);
    Unit::Instance* pkDefender = kResults.GetUnit(CombatMemberTypes::MEMBER_DEFENDER);
    const Map::Plot::Instance* pkTargetPlot =
        Context::Globals::GetMap()->GetPlot(kResults.GetLocation());
    if (pkDefender && !pkTargetPlot)
        pkTargetPlot = Context::Globals::GetMap()->GetPlot(pkDefender->GetLocation());

    if (pkAttacker && pkDefender && pkTargetPlot &&
            pkDefender->GetReligion().GetReligiousStrength() > 0) {
        const int iDamageToAttacker = kResults.GetDamageTo(CombatMemberTypes::MEMBER_ATTACKER);
        const int iDamageToDefender = kResults.GetDamageTo(CombatMemberTypes::MEMBER_DEFENDER);
        const PlotCoord kAttackerPosition = pkAttacker->GetLocation();
        const PlotCoord kDefenderPosition = pkDefender->GetLocation();
        Unit::Manager::Edit().ChangeDamage(pkDefender, iDamageToDefender, pkAttacker->GetOwner());
        Unit::Manager::Edit().ChangeDamage(pkAttacker, iDamageToAttacker, pkDefender->GetOwner());

        if (pkAttacker->IsDead()) {
            const RelicSource eRelicSource = pkAttacker->GetReligion().IsRelicUponDeath();
            if (eRelicSource == RelicSource::RELIC_SOURCE_RELIGIOUS_UNIT)
                Context::Globals::EditPlayer(pkAttacker->GetOwner()).EditReligion().CreateRelic(
                    kAttackerPosition, eRelicSource);

            const uint uiEventID = Reporting::Event::Send(Reporting::Event::Type(0x754cbd1bu),
                pkAttacker->GetComponentID(), pkDefender->GetComponentID());
            Localization::String szString;
            {
                const Localization::String szLookup =
                    Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_ATTACKING");
                szString = szLookup;
            }
            szString << Unit::CManager::GetTypeName(pkAttacker)
                << Unit::CManager::GetTypeName(pkDefender) << iDamageToAttacker;
            Reporting::Status::Send(uiEventID, pkAttacker->GetOwner(), szString);
            SendUnitDeathNotification(pkAttacker, pkDefender, kResults.GetLocation(), szString);

            {
                const Localization::String szLookup =
                    Localization::Lookup("LOC_COMBAT_YOU_KILLED_ENEMY_UNIT");
                szString = szLookup;
            }
            szString << Unit::CManager::GetOwnerCivilizationAdjective(pkDefender)
                << Unit::CManager::GetTypeName(pkDefender)
                << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
                << Unit::CManager::GetTypeName(pkAttacker) << iDamageToAttacker;
            Reporting::Status::Send(uiEventID, pkDefender->GetOwner(), szString);
        } else if (pkDefender->IsDead()) {
            const RelicSource eRelicSource = pkDefender->GetReligion().IsRelicUponDeath();
            if (eRelicSource == RelicSource::RELIC_SOURCE_RELIGIOUS_UNIT)
                Context::Globals::EditPlayer(pkDefender->GetOwner()).EditReligion().CreateRelic(
                    kDefenderPosition, eRelicSource);

            const uint uiEventID = Reporting::Event::Send(Reporting::Event::Type(0x754cbd1bu),
                pkDefender->GetComponentID(), pkAttacker->GetComponentID());
            Localization::String szString;
            {
                const Localization::String szLookup =
                    Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DESTROYED_ENEMY");
                szString = szLookup;
            }
            szString << Unit::CManager::GetTypeName(pkAttacker) << iDamageToDefender
                << Unit::CManager::GetTypeName(pkDefender);
            Reporting::Status::Send(uiEventID, pkAttacker->GetOwner(), szString);

            {
                const Localization::String szLookup =
                    Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_DEFENDING");
                szString = szLookup;
            }
            szString << Unit::CManager::GetOwnerCivilizationAdjective(pkDefender)
                << Unit::CManager::GetTypeName(pkDefender)
                << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
                << Unit::CManager::GetTypeName(pkAttacker) << iDamageToDefender;
            Reporting::Status::Send(uiEventID, pkDefender->GetOwner(), szString);
            SendUnitDeathNotification(pkDefender, pkAttacker, kResults.GetLocation(), szString);
        } else {
            Localization::String szString;
            {
                const Localization::String szLookup =
                    Localization::Lookup("LOC_COMBAT_YOUR_UNIT_WITHDREW");
                szString = szLookup;
            }
            szString << Unit::CManager::GetTypeName(pkAttacker) << iDamageToAttacker
                << Unit::CManager::GetTypeName(pkDefender) << iDamageToDefender;
            Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);

            {
                const Localization::String szLookup =
                    Localization::Lookup("LOC_COMBAT_ENEMY_UNIT_WITHDREW");
                szString = szLookup;
            }
            szString << Unit::CManager::GetTypeName(pkDefender) << iDamageToAttacker
                << Unit::CManager::GetTypeName(pkAttacker) << iDamageToDefender;
            Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);

            if (Context::Globals::GetConfiguration()->IsAnyMultiplayer()) {
                Localization::String szMessage =
                    Localization::Lookup("LOC_NOTIFICATION_UNIT_ATTACKED_MESSAGE");
                Localization::String szSummary =
                    Localization::Lookup("LOC_NOTIFICATION_UNIT_ATTACKED_SUMMARY");
                szSummary << Unit::CManager::GetTypeName(pkDefender)
                    << Context::Globals::GetPlayer(pkAttacker->GetOwner()).GetCivilizationDescription();
                Reporting::Notification::Send(pkDefender->GetOwner(),
                    Reporting::Notification::Type(0x1ed7d191u), pkDefender->GetLocation(),
                    szMessage, szSummary);
            }
        }
    }

    if (pkAttacker) Unit::Operations::Manager::Edit().Clear(pkAttacker);
    if (pkDefender) Unit::Operations::Manager::Edit().Clear(pkDefender);
    if (!pkAttacker || pkAttacker->IsDead()) return;

    Formation::Instance* pkAttackerFormation = pkAttacker->EditFormation();
    if (pkTargetPlot) {
        const Map::Plot::Instance* pkFromPlot =
            Context::Globals::GetMap()->GetPlot(pkAttacker->GetLocation());
        const DomainTypes eMovementDomain = pkTargetPlot->IsWater()
            ? DomainTypes::DOMAIN_SEA : DomainTypes::NO_DOMAIN;
        const FixedPoint xMaxMoves(pkAttackerFormation->GetMaxMoves());
        const FixedPoint xMovesRemaining(0);
        const FixedPoint xMovementCost = Formation::Movement::MovementCost(pkAttackerFormation,
            pkFromPlot, pkTargetPlot, pkTargetPlot,
            pkAttackerFormation->GetBaseMoves(eMovementDomain), xMaxMoves, xMovesRemaining, 0);
        pkAttackerFormation->ChangeMovesRemaining(-xMovementCost);

        const PlotCoord kTargetLocation = pkTargetPlot->GetLocation();
        const Map::ComponentIDFixedVector& kPlotUnits = Context::Globals::GetMap()->GetUnits().GetUnits(
            kTargetLocation, pkAttacker->GetLocationLayer());
        bool bEnemyCombatUnit = false;
        const bool bAnyEnemyUnitPresent = Unit::Placement::HasVisibleEnemyUnit(
            pkAttackerFormation, kPlotUnits, &bEnemyCombatUnit);
        if (!bAnyEnemyUnitPresent && kResults.GetAttackerAdvances() &&
                !IsEnemyDefensibleDistrict(kTargetLocation, pkAttacker->GetOwner())) {
            if (kResults.GetAttackerAdvancedVisualization())
                Unit::Placement::Set(pkAttackerFormation, kTargetLocation, 1, 0);
            else {
                Unit::Placement::Set(pkAttackerFormation, kTargetLocation, 3, 1);
                Unit::Placement::CompleteMovement(pkAttackerFormation);
            }
        }
    }
    pkAttacker->SetEligibleToHeal(pkAttacker->GetHealthModifiers().CanHealAfterAction());
}

// Linux XP2 RVA 0x28cf370
bool Manager::GenerateICBMCombatResults(Results* pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults) {
    if (!pkCombatResults) return false;
    if (pkCombatResults->GetUnit(MEMBER_ATTACKER)) {
        GenerateUnitICBMCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
        return true;
    }
    if (pkCombatResults->GetDistrict(MEMBER_ATTACKER))
        return GenerateCityICBMCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
    return false;
}

// Linux XP2 RVA 0x28d5660
void Manager::ResolveICBMCombat(const Results& kResults, uint uiParentEventID) {
    (void)uiParentEventID;
    if (kResults.GetUnit(MEMBER_ATTACKER)) ResolveUnitICBMCombat(kResults, 0);
    else if (kResults.GetDistrict(MEMBER_ATTACKER)) ResolveDistrictICBMCombat(kResults, 0);
}

// Linux XP2 RVA 0x28dd980
void Manager::ResolveDistrictICBMCombat(const Results& kResults, uint uiParentEventID) {
    (void)uiParentEventID;
    const auto* district = kResults.GetDistrict(MEMBER_ATTACKER);
    const auto* plot = Context::Globals::GetMap()->GetPlot(kResults.GetLocation());
    if (!district || !plot) return;
    const auto status = kResults.GetWMDStatus();
    const PlayerTypes eDefendingPlayer = district->GetOwner();
    if (status != WMD_OK) {
        Context::Globals::GetPlayer(eDefendingPlayer).EditWMDs().ChangeWeaponCount(kResults.GetWMDType(), -1);
        auto message = Localization::Lookup("LOC_COMBAT_ICBM_DESTROYED");
        Reporting::Event::Send(Reporting::Event::Type(0x45b517d6u), district->GetComponentID(),
                              plot->GetLocation(), message);
    } else {
        DetonateWMD(eDefendingPlayer, kResults.GetWMDType(), kResults.GetLocation());
    }
}

// Linux XP2 RVA 0x28dc990
bool Manager::DetonateWMD(PlayerTypes eAttackingPlayer, WMDTypes eWMD,
        const PlotCoord& kLocation) {
    if (!kLocation.IsValid()) return false;

    Player::Instance& pkPlayer = Context::Globals::GetPlayer(eAttackingPlayer);
    Player::WMDs& pkWMDs = pkPlayer.EditWMDs();
    if (eWMD == WMDTypes::NO_WMD || pkWMDs.GetWeaponCount(eWMD) <= 0)
        return false;

    const auto* weaponDefinition = Definitions::GetWMDDefinitions().At(
        static_cast<uint>(eWMD));
    if (!weaponDefinition) return false;

    pkWMDs.ChangeWeaponCount(eWMD, -1);
    const int iDestructiveRange = weaponDefinition->GetBlastRadius();
    const Map::Instance* pkMap = Context::Globals::GetMap();

    using AffectedPlotArray = ::Types::Vector<int,
        ::Types::LinearAlloc::DefaultInline<int, 8u, 51u, 0u>>;
    using AffectedUnitArray = ::Types::Vector<Player::ComponentID,
        ::Types::LinearAlloc::DefaultInline<Player::ComponentID, 24u, 51u, 0u>>;
    using AffectedCivsMap = eastl::map<PlayerTypes, bool>;

    struct cityPopulation {
        Player::ComponentID kCityID;
        int iWorkers;

        // Linux XP2 RVA 0x28df8a0
        cityPopulation() = default;
        // Linux XP2 RVA 0x28e02b0
        cityPopulation(const cityPopulation&) = default;
        // Linux XP2 RVA 0x28e0370
        cityPopulation(cityPopulation&&) = default;
    };
    using PopulationArray = ::Types::Vector<cityPopulation,
        ::Types::LinearAlloc::DefaultInline<cityPopulation, 24u, 51u, 0u>>;

    AffectedPlotArray aAffectedPlotIDs;
    AffectedCivsMap aAffectedCivIDs;
    // Linux XP2 RVA 0x28e00b0
    auto processAffectedPlotsFcn = [&aAffectedPlotIDs](const Map::Plot::Instance* pkPlot) {
        aAffectedPlotIDs.push_back(pkPlot->GetIndex());
    };
    pkMap->IterateNeighbors(kLocation, static_cast<uint>(iDestructiveRange),
        processAffectedPlotsFcn);

    PopulationArray aAffectedPopulations;
    AffectedUnitArray aAffectedUnits;
    AffectedUnitArray aSavedUnits;
    for (uint i = 0; i < aAffectedPlotIDs.size(); ++i) {
        Map::Plot::Instance* pkPlot = Context::Globals::EditMap()->EditPlot(
            aAffectedPlotIDs[i]);
        if (pkPlot->GetOwner() != PlayerTypes::NO_PLAYER) {
            const PlayerTypes cityOwner = pkPlot->GetOwner();
            aAffectedCivIDs[cityOwner] = true;
            if (pkPlot->IsCity()) {
                const PlayerTypes eCityOwner = pkPlot->GetOwner();
                if (eCityOwner != eAttackingPlayer && eCityOwner != PlayerTypes::NO_PLAYER) {
                    Player::Instance& pkCityPlayer = Context::Globals::GetPlayer(eCityOwner);
                    const TeamTypes eAttackerTeam = pkPlayer.GetTeam();
                    const TeamTypes eOwnerTeam = pkCityPlayer.GetTeam();
                    if (eAttackerTeam != TeamTypes::NO_TEAM) {
                        if (eOwnerTeam != eAttackerTeam) {
                            if (eOwnerTeam != TeamTypes::NO_TEAM)
                                pkPlayer.EditStats().ChangeWMDCityHits(1);
                        }
                    }
                }
            }
        }

        if (pkMap->GetPlotDistance(kLocation, pkPlot->GetLocation()) <= iDestructiveRange) {
            const Player::ComponentID& workingCityID =
                City::CManager::GetAttributes(pkPlot).GetWorkingCity();
            City::Instance* pkCity = City::CManager::EditCity(workingCityID);

            const bool bAffectPopulation = weaponDefinition->IsAffectPopulation();
            if (pkCity && bAffectPopulation &&
                pkPlot->IsBeingWorked() &&
                pkCity->GetCitizens().GetPlotWorkerCapacity(pkPlot) > 0) {
                const int numWorkers = pkCity->GetCitizens().GetPlotWorkers(pkPlot);
                bool bCityFound = false;
                for (auto itr = aAffectedPopulations.begin();
                        itr != aAffectedPopulations.end(); ++itr) {
                    if (itr->kCityID == pkCity->GetComponentID()) {
                        itr->iWorkers += numWorkers;
                        bCityFound = true;
                        break;
                    }
                }
                if (!bCityFound) {
                    cityPopulation newCityPopulationStruct;
                    newCityPopulationStruct.kCityID = pkCity->GetComponentID();
                    newCityPopulationStruct.iWorkers = numWorkers;
                    aAffectedPopulations.push_back(newCityPopulationStruct);
                }
            }

            if (pkCity && weaponDefinition->IsAffectBuildings()) {
                ::Types::Vector<BuildingTypes, ::Types::LinearAlloc::Default<1u, 0u>>
                    kBuildingList;
                pkCity->GetBuildings().GetBuildingsAtLocation(pkPlot->GetIndex(), kBuildingList);
                for (BuildingTypes eBuilding : kBuildingList) {
                    pkCity->EditBuildings().SetPillaged(eBuilding, true, false, eAttackingPlayer);
                    pkCity->EditBuildQueue().RemoveBuilding(eBuilding);
                }

                District::Instance* pkDistrict = pkCity->EditDistricts().EditDistrictAt(
                    pkPlot->GetLocation());
                if (pkDistrict) {
                    if (pkDistrict->IsComplete()) {
                        const auto* pkDistrictDefinition = Definitions::GetDistrictDefinitions().At(
                            static_cast<uint>(pkDistrict->GetType()));
                        if (!pkDistrictDefinition->IsInternalOnly()) {
                            pkCity->EditDistricts().SetPillaged(pkDistrict, true,
                                eAttackingPlayer, CityTransferTypes::NO_TRANSFER_TYPE);
                            const int iGarrisonMaxDamage = pkDistrict->GetMaxDamage(
                                DefenseTypes::DISTRICT_DEFENSE_GARRISON);
                            if (iGarrisonMaxDamage > 0 && pkDistrict->IsComplete()) {
                                pkDistrict->SetDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON,
                                    pkDistrict->GetMaxDamage(
                                        DefenseTypes::DISTRICT_DEFENSE_GARRISON));
                                pkDistrict->SetDamage(DefenseTypes::DISTRICT_DEFENSE_OUTER,
                                    pkDistrict->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_OUTER));
                            }

                            if (pkDistrict->IsPillaged()) {
                                const auto& kProjectDefinitions = Definitions::GetProjectDefinitions();
                                for (auto it = kProjectDefinitions.begin();
                                        it != kProjectDefinitions.end(); ++it) {
                                    const auto* pkProject = *it;
                                    const auto* pkProjectDistrict =
                                        pkProject->GetPrereqDistrictReference();
                                    if (pkProjectDistrict) {
                                        if (pkProjectDistrict->GetCollectionIndex() ==
                                                static_cast<uint>(pkDistrict->GetType()))
                                            pkCity->EditBuildQueue().RemoveProject(
                                                static_cast<ProjectTypes>(pkProject->GetCollectionIndex()));
                                    } else if (pkDistrict->IsCityCenter()) {
                                        pkCity->EditBuildQueue().RemoveProject(
                                            static_cast<ProjectTypes>(pkProject->GetCollectionIndex()));
                                    }
                                }
                            }
                        }
                    }

                    if (pkDistrict->IsCityCenter())
                        pkCity->EditBuildQueue().RemoveAll();
                    pkCity->EditBuildQueue().RemoveDistrict(pkDistrict->GetType());
                    pkCity->EditBuildQueue().CheckActiveProduction();
                }
            }

            if (weaponDefinition->IsAffectImprovements() &&
                pkPlot->GetImprovementType() != ImprovementTypes::NO_IMPROVEMENT) {
                Context::Globals::EditMap()->GetImprovementBuilder().SetImprovementPillaged(
                    pkPlot, true, eAttackingPlayer);
            }
            if (weaponDefinition->IsAffectRoutes() &&
                pkPlot->GetRouteType() != RouteTypes::NO_ROUTE) {
                Context::Globals::EditMap()->GetRouteBuilder().SetRoutePillaged(pkPlot, true);
            }

            if (weaponDefinition->IsAffectUnits()) {
                const Map::UnitContainer& kUnitContainer = pkMap->GetUnits();
                const auto& kPlotUnits = kUnitContainer.GetUnits(pkPlot->GetLocation(), 0u);
                for (auto itr = kPlotUnits.begin(); itr != kPlotUnits.end(); ++itr)
                    aAffectedUnits.push_back(*itr);

                const auto& kTradeUnits = kUnitContainer.GetUnits(pkPlot->GetX(),
                    pkPlot->GetY(), 1u);
                for (auto itr = kTradeUnits.begin(); itr != kTradeUnits.end(); ++itr)
                    aAffectedUnits.push_back(*itr);

                const auto& kSpyUnits = kUnitContainer.GetUnits(pkPlot->GetX(),
                    pkPlot->GetY(), 2u);
                for (auto itr = kSpyUnits.begin(); itr != kSpyUnits.end(); ++itr) {
                    const Unit::Instance* pkLoopUnit = Unit::CManager::GetUnit(*itr);
                    if (pkLoopUnit && pkLoopUnit->GetOwner() != eAttackingPlayer &&
                        !Game::DiplomaticRelations::Get().IsAllied(
                            Context::Globals::GetPlayer(pkLoopUnit->GetOwner()).GetID(),
                            eAttackingPlayer)) {
                        aAffectedUnits.push_back(*itr);
                    } else {
                        aSavedUnits.push_back(*itr);
                    }
                }

                const auto& kReligiousUnits = kUnitContainer.GetUnits(pkPlot->GetX(),
                    pkPlot->GetY(), 3u);
                for (auto itr = kReligiousUnits.begin(); itr != kReligiousUnits.end(); ++itr)
                    aAffectedUnits.push_back(*itr);
            }
        }

        Game::Fallout::Manager::GetInstance().AddFallout(pkPlot->GetIndex(),
            weaponDefinition->GetFalloutDuration());
    }

    for (auto itr = aAffectedPopulations.begin(); itr != aAffectedPopulations.end(); ++itr) {
        City::Instance* pkCity = City::CManager::EditCity(itr->kCityID);
        if (pkCity) pkCity->ChangePopulation(-itr->iWorkers);
    }

    Unit::Manager& kUnitManager = Unit::Manager::Edit();
    for (auto itr = aAffectedUnits.begin(); itr != aAffectedUnits.end(); ++itr) {
        Unit::Instance* pkLoopUnit = Unit::CManager::EditUnit(*itr);
        if (!pkLoopUnit) continue;

        int iDamageToUnit = Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
        const int iBlastResistPercent = pkLoopUnit->GetCombatModifiers().GetWMDBlastResistance();
        if (iBlastResistPercent > 0) {
            const FixedPoint kBlastResistance(static_cast<float>(iBlastResistPercent) * 0.01f);
            const FixedPoint kMaximumHitPoints(iDamageToUnit);
            iDamageToUnit -= (kBlastResistance * kMaximumHitPoints).AsInt();
        }
        kUnitManager.ChangeDamage(pkLoopUnit, iDamageToUnit, eAttackingPlayer);
        if (pkLoopUnit->IsDead()) {
            Reporting::Event::Send(Reporting::Event::Type(0x754cbd1bu),
                pkLoopUnit->GetComponentID());
        }
        const PlayerTypes eUnitOwner = pkLoopUnit->GetOwner();
        if (eUnitOwner != PlayerTypes::NO_PLAYER && pkLoopUnit->IsCombat()) {
            const PlayerTypes eCombatOwner = pkLoopUnit->GetOwner();
            aAffectedCivIDs[eCombatOwner] = true;
        }
    }

    for (auto itr = aSavedUnits.begin(); itr != aSavedUnits.end(); ++itr) {
        Unit::Instance* pkLoopUnit = Unit::CManager::EditUnit(*itr);
        if (!pkLoopUnit) continue;
        Player::Instance& kSpyPlayer = Context::Globals::GetPlayer(pkLoopUnit->GetOwner());
        if (pkLoopUnit->GetEspionage().GetOperation() != UnitOperationTypes::NO_OPERATION)
            Rules::Espionage::Get().AbortMission(pkLoopUnit->GetEspionage().GetOperation(),
                pkLoopUnit);
        const int iReturnTurn = Context::Globals::GetGame()->GetCurrentGameTurn() + 1;
        const PlotCoord kCapitalLocation = kSpyPlayer.GetCities().GetCapitalCity()->GetLocation();
        kSpyPlayer.EditEspionage().MoveSpyOffMap(pkLoopUnit, iReturnTurn, kCapitalLocation);
    }

    Context::Globals::GetGame()->GetSignals().OnNuclearWeaponDetonated.Dispatch(
        &pkPlayer, kLocation, eWMD);
    Reporting::Event::Send(Reporting::Event::Type(0x9cc603a8u), kLocation,
        static_cast<int>(eAttackingPlayer), static_cast<int>(eWMD));

    for (AffectedCivsMap::const_iterator itr = aAffectedCivIDs.begin();
            itr != aAffectedCivIDs.end(); ++itr) {
        if (!itr->second || itr->first == PlayerTypes::NO_PLAYER ||
            itr->first == pkPlayer.GetID())
            continue;
        if (pkPlayer.GetDiplomacy().CanDeclareWarOn(itr->first, WarTypes::SURPRISE_WAR,
                false, false, -1, nullptr)) {
            pkPlayer.EditDiplomacy().DeclareWarOn(itr->first, WarTypes::SURPRISE_WAR,
                false, false, false);
        }
    }

    return true;
}

// Linux XP2 RVA 0x28dd7e0
void Manager::ResolveUnitICBMCombat(const Results& kResults, uint uiParentEventID) {
    (void)uiParentEventID;
    auto* unit = kResults.GetUnit(MEMBER_ATTACKER);
    const auto* plot = Context::Globals::GetMap()->GetPlot(kResults.GetLocation());
    if (!unit || !plot) return;
    if (kResults.GetWMDStatus() == WMD_OK) {
        DetonateWMD(unit->GetOwner(), kResults.GetWMDType(), kResults.GetLocation());
    } else if (kResults.GetWMDStatus() == WMD_FAIL_ATTACKER_LOW_HEALTH) {
        Context::Globals::GetPlayer(unit->GetOwner()).EditWMDs().ChangeWeaponCount(kResults.GetWMDType(), -1);
        auto message = Localization::Lookup("LOC_COMBAT_ICBM_DESTROYED");
        Reporting::Event::Send(Reporting::Event::Type(0x45b517d6u), unit->GetComponentID(),
                              plot->GetLocation(), message);
    }
    unit->EditExperience().ChangeExperience(kResults.GetExperience(MEMBER_ATTACKER));
    Unit::Operations::Manager::Edit().Clear(unit);
    unit->SetEligibleToHeal(unit->GetHealthModifiers().CanHealAfterAction());
}

// Linux XP2 RVA 0x28cdef0
bool Manager::GenerateCombatResults(Results* pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults) {
    if (!pkCombatResults) return false;
    if (pkCombatResults->GetType() == CombatTypes::NO_COMBAT)
        SetCombatTypeFromMembers(pkCombatResults);
    bool generated = false;
    switch (pkCombatResults->GetType()) {
    case CombatTypes::COMBAT_MELEE:
        generated = GenerateMeleeCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
        break;
    case CombatTypes::COMBAT_RANGED:
        generated = GenerateRangedCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
        break;
    case CombatTypes::COMBAT_BOMBARD:
        generated = GenerateBombardCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
        break;
    case CombatTypes::COMBAT_AIR:
        generated = GenerateAirCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
        break;
    case CombatTypes::COMBAT_ICBM:
        generated = GenerateICBMCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
        break;
    case CombatTypes::COMBAT_RELIGIOUS:
        generated = GenerateReligiousCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
        break;
    default: break;
    }
    CombatMemberTypes combatTypes[] = {
        MEMBER_ATTACKER, MEMBER_DEFENDER, MEMBER_INTERCEPTOR, MEMBER_ANTI_AIR
    };
    for (CombatMemberTypes eCombatType : combatTypes) {
        auto* member = pkCombatResults->EditCombatMember(eCombatType);
        if (!member->IsUnit() || member->GetFinalDamageTo() < member->GetMaxHitPoints()) continue;
        const auto* unit = Unit::CManager::GetUnit(member->GetUnitID());
        if (!unit) continue;
        const auto& retreats = Definitions::GetUnitRetreat_XP1Definitions();
        const auto* definition = Definitions::GetUnitDefinitions().At(static_cast<uint>(unit->GetType()));
        if (!definition) continue;
        auto it = retreats.begin();
        const auto end = retreats.end();
        while (it != end && (*it)->GetUnitTypeHash() != definition->GetTypeHash()) ++it;
        if (it == end) continue;
        member->SetFlag(Member::FLAG_WOULD_HAVE_DIED, true);
        if (!FindRetreatWhenKilledPlot(unit, true).IsValid()) continue;
        const int damage = member->GetDamageTo() + unit->GetDamage();
        const int adjustment = member->GetMaxHitPoints() - damage;
        member->SetDamageTo(member->GetDamageTo() + adjustment - 1);
        member->SetFinalDamageTo(member->GetMaxHitPoints() - 1);
        for (CombatMemberTypes eOtherCombatType : combatTypes) {
            if (eCombatType == eOtherCombatType ||
                !pkCombatResults->EditCombatMember(eOtherCombatType)->IsValid()) continue;
            auto* source = pkCombatResults->EditCombatMember(eOtherCombatType);
            // XP2 adds the adjustment again after reading the updated damage.
            source->SetDamageFrom(member->GetDamageTo() + adjustment - 1);
            break;
        }
    }
    return generated;
}

// Linux XP2 RVA 0x28d4a40
bool Manager::GenerateUnitICBMCombatResults(Results* pkCombatResults, bool bUseAverageDamage,
        bool bAbridgedResults) {
    auto* attacker = pkCombatResults->GetUnit(MEMBER_ATTACKER);
    auto* antiAir = pkCombatResults->GetUnit(MEMBER_ANTI_AIR);
    auto* plot = Context::Globals::GetMap()->GetPlot(pkCombatResults->GetLocation());
    FixedPoint attackerStrength(attacker->GetCombat(false));
    FixedPoint attackerStrengthModifier(0);
    auto* gameEffects = Context::Globals::GetGame()->GetGameEffects();
    auto& combatProposals = gameEffects->GetCombatProposals();
    int damageToAttacker = 0;
    FixedPoint damagePenalty;

    if (antiAir) {
        GameEffects::ProposedCombat antiAirCombat(attacker, antiAir, plot, CombatTypes::COMBAT_RANGED);
        const auto antiAirHandle = combatProposals.ProposeCombat(antiAirCombat);
        FixedPoint antiAirStrength(antiAir->GetAntiAirCombat());
        FixedPoint antiAirStrengthModifier;
        if (bAbridgedResults) {
            attackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(attacker,
                pkCombatResults->GetLocation(), antiAir, CombatTypes::COMBAT_RANGED,
                antiAirHandle, nullptr, true);
            antiAirStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(antiAir, plot,
                attacker, CombatTypes::COMBAT_RANGED, antiAirHandle, nullptr, MEMBER_DEFENDER);
        } else {
            attackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(attacker,
                pkCombatResults->GetLocation(), antiAir, CombatTypes::COMBAT_RANGED,
                antiAirHandle, pkCombatResults, true);
            antiAirStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(antiAir, plot,
                attacker, CombatTypes::COMBAT_RANGED, antiAirHandle, pkCombatResults, MEMBER_DEFENDER);
        }
        damageToAttacker = Rules::Combat::Get().CalculateUnitVsUnitDamage(attackerStrength,
            attackerStrengthModifier, antiAirStrength, antiAirStrengthModifier, bUseAverageDamage);
        pkCombatResults->SetDamageFrom(MEMBER_ANTI_AIR, damageToAttacker);
        if (antiAir->GetCombat(false) > 0) {
            const int experience = Rules::Combat::Get().CalculateExperienceEarned(false, attacker,
                antiAir, CombatTypes::COMBAT_RANGED, CombatVersusTypes::COMBAT_UNIT_VS_UNIT, false,
                PlayerTypes::NO_PLAYER);
            pkCombatResults->SetExperience(MEMBER_DEFENDER, experience);
        }
        combatProposals.ForgetCombat(antiAirHandle);
    }

    Rules::Combat::Get().CanDeployWMD(attacker, damageToAttacker, pkCombatResults);
    return true;
}

// Linux XP2 RVA 0x28d4d70
bool Manager::GenerateCityICBMCombatResults(Results* pkCombatResults, bool bUseAverageDamage,
        bool bAbridgedResults) {
    auto* attacker = pkCombatResults->GetDistrict(MEMBER_ATTACKER);
    if (!attacker) return false;
    auto* antiAir = pkCombatResults->GetUnit(MEMBER_ANTI_AIR);
    Context::Globals::GetMap()->GetPlot(pkCombatResults->GetAltSourceLocation());
    auto* targetPlot = Context::Globals::GetMap()->GetPlot(pkCombatResults->GetLocation());
    FixedPoint attackerStrength(attacker->GetAttackStrength(true));
    FixedPoint attackerStrengthModifier(0);
    auto* gameEffects = Context::Globals::GetGame()->GetGameEffects();
    auto& combatProposals = gameEffects->GetCombatProposals();
    int damageToAttacker = 0;
    FixedPoint damagePenalty;

    if (antiAir) {
        GameEffects::ProposedCombat antiAirCombat(attacker, antiAir, targetPlot,
            CombatTypes::COMBAT_RANGED);
        auto antiAirHandle = combatProposals.ProposeCombat(antiAirCombat);
        FixedPoint antiAirStrength(antiAir->GetAntiAirCombat());
        FixedPoint antiAirStrengthModifier;
        if (bAbridgedResults) {
            antiAirStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(antiAir,
                targetPlot, attacker, CombatTypes::COMBAT_RANGED, antiAirHandle, nullptr,
                MEMBER_DEFENDER);
        } else {
            antiAirStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(antiAir,
                targetPlot, attacker, CombatTypes::COMBAT_RANGED, antiAirHandle, pkCombatResults,
                MEMBER_DEFENDER);
        }
        damageToAttacker = Rules::Combat::Get().CalculateUnitVsUnitDamage(attackerStrength,
            attackerStrengthModifier, antiAirStrength, antiAirStrengthModifier, bUseAverageDamage);
        pkCombatResults->SetDamageFrom(MEMBER_ANTI_AIR, damageToAttacker);
        combatProposals.ForgetCombat(antiAirHandle);
    }

    Rules::Combat::Get().CanDeployWMD(attacker, damageToAttacker, pkCombatResults);
    return true;
}

// Linux XP2 RVA 0x28d5000
bool Manager::GenerateReligiousUnitVsUnitCombatResults(Results* pkCombatResults,
        bool bUseAverageDamage, bool bAbridgedResults) {
    auto* pkAttacker = pkCombatResults->GetUnit(MEMBER_ATTACKER);
    auto* pkDefender = pkCombatResults->GetUnit(MEMBER_DEFENDER);
    auto* pkPlot = Context::Globals::GetMap()->GetPlot(pkCombatResults->GetLocation());
    FixedPoint xAttackerStrength(pkAttacker->GetReligion().GetReligiousStrength());
    FixedPoint xDefenderStrength(pkDefender->GetReligion().GetReligiousStrength());
    FixedPoint xAttackerStrengthModifier(0);
    FixedPoint xDefenseStrengthModifier(0);
    auto* pInstance = Context::Globals::GetGame();
    auto* gameEffects = pInstance->GetGameEffects();
    auto& combatProposals = gameEffects->GetCombatProposals();
    GameEffects::ProposedCombat combat(pkAttacker, pkDefender, pkPlot,
        CombatTypes::COMBAT_RELIGIOUS);
    auto handle = combatProposals.ProposeCombat(combat);

    if (bAbridgedResults) {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, CombatTypes::COMBAT_RELIGIOUS, handle,
            nullptr, true);
        xDefenseStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(pkDefender,
            pkPlot, pkAttacker, CombatTypes::COMBAT_RELIGIOUS, handle, nullptr, MEMBER_DEFENDER);
    } else {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, CombatTypes::COMBAT_RELIGIOUS, handle,
            pkCombatResults, true);
        xDefenseStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(pkDefender,
            pkPlot, pkAttacker, CombatTypes::COMBAT_RELIGIOUS, handle, pkCombatResults,
            MEMBER_DEFENDER);
    }
    combatProposals.ForgetCombat(handle);

    int iDamageToDefender = Rules::Combat::Get().CalculateUnitVsUnitDamage(xDefenderStrength,
        xDefenseStrengthModifier, xAttackerStrength, xAttackerStrengthModifier,
        bUseAverageDamage);
    int iDamageToAttacker = Rules::Combat::Get().CalculateUnitVsUnitDamage(xAttackerStrength,
        xAttackerStrengthModifier, xDefenderStrength, xDefenseStrengthModifier,
        bUseAverageDamage);
    int iTotalDamageToDefender = iDamageToDefender + pkDefender->GetDamage();
    int iTotalDamageToAttacker = iDamageToAttacker + pkAttacker->GetDamage();
    if (iTotalDamageToDefender >= pkDefender->GetMaxDamage() &&
        iTotalDamageToAttacker >= pkAttacker->GetMaxDamage()) {
        int attackerExcessDamage = iTotalDamageToAttacker - pkAttacker->GetMaxDamage();
        int defenderExcessDamage = iTotalDamageToDefender - pkDefender->GetMaxDamage();
        if (attackerExcessDamage > defenderExcessDamage) {
            iDamageToDefender = pkDefender->GetMaxDamage() - pkDefender->GetDamage() - 1;
            iTotalDamageToDefender = iDamageToDefender + pkDefender->GetDamage();
        } else {
            iDamageToAttacker = pkAttacker->GetMaxDamage() - pkAttacker->GetDamage() - 1;
            iTotalDamageToAttacker = iDamageToAttacker + pkAttacker->GetDamage();
        }
    }

    pkCombatResults->SetType(CombatTypes::COMBAT_RELIGIOUS);
    pkCombatResults->SetDamageTo(MEMBER_DEFENDER, iDamageToDefender);
    pkCombatResults->SetDamageFrom(MEMBER_DEFENDER, iDamageToAttacker);
    pkCombatResults->SetFinalDamageTo(MEMBER_DEFENDER, iTotalDamageToDefender);
    pkCombatResults->SetDamageTo(MEMBER_ATTACKER, iDamageToAttacker);
    pkCombatResults->SetFinalDamageTo(MEMBER_ATTACKER, iTotalDamageToAttacker);
    pkCombatResults->SetCombatStrength(MEMBER_ATTACKER, xAttackerStrength.AsInt());
    pkCombatResults->SetCombatStrength(MEMBER_DEFENDER, xDefenderStrength.AsInt());
    pkCombatResults->SetStrengthModifier(MEMBER_ATTACKER, xAttackerStrengthModifier.AsInt());
    pkCombatResults->SetStrengthModifier(MEMBER_DEFENDER, xDefenseStrengthModifier.AsInt());
    pkCombatResults->SetMaxHitPoints(MEMBER_ATTACKER, pkAttacker->GetMaxDamage());
    pkCombatResults->SetMaxHitPoints(MEMBER_DEFENDER, pkDefender->GetMaxDamage());
    bool bAdvance = true;
    if (GetDefenderCount(pkCombatResults->GetLocation(), pkDefender->GetOwner(), true) >= 2)
        bAdvance = false;
    pkCombatResults->SetAttackerAdvances(bAdvance);
    pkCombatResults->SetDefenderRetaliates(true);
    return true;
}

// Linux XP2 RVA 0x28cf960
bool Manager::GenerateMeleeUnitVsUnitCombatResults(Results* pkCombatResults,
        bool bUseAverageDamage, bool bAbridgedResults) {
    auto* pkAttacker = pkCombatResults->GetUnit(MEMBER_ATTACKER);
    auto* pkDefender = pkCombatResults->GetUnit(MEMBER_DEFENDER);
    auto* pkPlot = Context::Globals::GetMap()->GetPlot(pkCombatResults->GetLocation());
    FixedPoint xReturnValue(0);
    bool bAmphibiousAttack = false;
    if (pkPlot && pkAttacker->IsEmbarked())
        bAmphibiousAttack = pkPlot->IsCoastalLand(-1);
    FixedPoint xAttackerStrength(pkAttacker->GetCombat(bAmphibiousAttack));
    FixedPoint xDefenderStrength(pkDefender->GetCombat(false));
    FixedPoint xAttackerStrengthModifier(0);
    FixedPoint xDefenseStrengthModifier(0);
    int iDamageToDefender = 0;
    int iDamageToAttacker = 0;
    int iTotalDamageToDefender = 0;
    int iTotalDamageToAttacker = 0;

    if (pkDefender->GetFormationClass() != FormationClassTypes::FORMATION_CLASS_CIVILIAN) {
        auto* pInstance = Context::Globals::GetGame();
        auto* gameEffects = pInstance->GetGameEffects();
        auto& combatProposals = gameEffects->GetCombatProposals();
        GameEffects::ProposedCombat combat(pkAttacker, pkDefender, pkPlot,
            CombatTypes::COMBAT_MELEE);
        const auto handle = combatProposals.ProposeCombat(combat);
        if (bAbridgedResults) {
            xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
                pkCombatResults->GetLocation(), pkDefender, CombatTypes::COMBAT_MELEE, handle,
                nullptr, true);
            xDefenseStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(pkDefender,
                pkPlot, pkAttacker, CombatTypes::COMBAT_MELEE, handle, nullptr, MEMBER_DEFENDER);
        } else {
            xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
                pkCombatResults->GetLocation(), pkDefender, CombatTypes::COMBAT_MELEE, handle,
                pkCombatResults, true);
            xDefenseStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(pkDefender,
                pkPlot, pkAttacker, CombatTypes::COMBAT_MELEE, handle, pkCombatResults,
                MEMBER_DEFENDER);
        }

        iDamageToDefender = Rules::Combat::Get().CalculateUnitVsUnitDamage(xDefenderStrength,
            xDefenseStrengthModifier, xAttackerStrength, xAttackerStrengthModifier,
            bUseAverageDamage);
        if (pkDefender->IsEmbarked() &&
            !pkDefender->GetCombatModifiers().CanFightWhileEmbarked()) {
            iDamageToAttacker = 0;
        } else {
            iDamageToAttacker = Rules::Combat::Get().CalculateUnitVsUnitDamage(xAttackerStrength,
                xAttackerStrengthModifier, xDefenderStrength, xDefenseStrengthModifier,
                bUseAverageDamage);
        }
        if (pkDefender->GetFormationClass() == FormationClassTypes::FORMATION_CLASS_SUPPORT) {
            iDamageToDefender = Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
        }

        iTotalDamageToDefender = pkDefender->GetDamage() + iDamageToDefender;
        iTotalDamageToAttacker = pkAttacker->GetDamage() + iDamageToAttacker;
        if (iTotalDamageToDefender >= pkDefender->GetMaxDamage()) {
            const auto* combatReference = combatProposals.GetCombatInfo(handle);
            const bool bUnitCapture = combatReference->CanCaptureCombatUnits();
            if (bUnitCapture && pkAttacker->GetDomain() == pkDefender->GetDomain()) {
                if (pkCombatResults && !bAbridgedResults && !pkAttacker->IsBarbarian()) {
                    const int iCaptureChance = Rules::Combat::Get().GetCaptureChance(pkAttacker,
                        pkDefender);
                    auto szString = Localization::Lookup("LOC_COMBAT_PREVIEW_CAPTURE_CHANCE");
                    szString << iCaptureChance;
                    pkCombatResults->AddPreviewText(MEMBER_ATTACKER, Member::OPPONENT, szString);
                }
            }

            if (iTotalDamageToAttacker >= pkAttacker->GetMaxDamage()) {
                const int attackerExcessDamage = iTotalDamageToAttacker -
                    pkAttacker->GetMaxDamage();
                const int defenderExcessDamage = iTotalDamageToDefender -
                    pkDefender->GetMaxDamage();
                if (attackerExcessDamage > defenderExcessDamage) {
                    iDamageToDefender = pkDefender->GetMaxDamage() - pkDefender->GetDamage() - 1;
                    iTotalDamageToDefender = pkDefender->GetDamage() + iDamageToDefender;
                } else {
                    iDamageToAttacker = pkAttacker->GetMaxDamage() - pkAttacker->GetDamage() - 1;
                    iTotalDamageToAttacker = pkAttacker->GetDamage() + iDamageToAttacker;
                }
            }
        }
        combatProposals.ForgetCombat(handle);
    }

    pkCombatResults->SetType(CombatTypes::COMBAT_MELEE);
    pkCombatResults->SetDamageTo(MEMBER_DEFENDER, iDamageToDefender);
    pkCombatResults->SetDamageFrom(MEMBER_DEFENDER, iDamageToAttacker);
    pkCombatResults->SetFinalDamageTo(MEMBER_DEFENDER, iTotalDamageToDefender);
    pkCombatResults->SetDamageTo(MEMBER_ATTACKER, iDamageToAttacker);
    pkCombatResults->SetFinalDamageTo(MEMBER_ATTACKER, iTotalDamageToAttacker);
    pkCombatResults->SetCombatStrength(MEMBER_ATTACKER, xAttackerStrength.AsInt());
    pkCombatResults->SetCombatStrength(MEMBER_DEFENDER, xDefenderStrength.AsInt());
    pkCombatResults->SetStrengthModifier(MEMBER_ATTACKER, xAttackerStrengthModifier.Round());
    pkCombatResults->SetStrengthModifier(MEMBER_DEFENDER, xDefenseStrengthModifier.Round());
    pkCombatResults->SetMaxHitPoints(MEMBER_ATTACKER, pkAttacker->GetMaxDamage());
    pkCombatResults->SetMaxHitPoints(MEMBER_DEFENDER, pkDefender->GetMaxDamage());
    pkCombatResults->SetExperience(MEMBER_DEFENDER,
        Rules::Combat::Get().CalculateExperienceEarned(false, pkAttacker, pkDefender,
            CombatTypes::COMBAT_MELEE, CombatVersusTypes::COMBAT_UNIT_VS_UNIT,
            iTotalDamageToDefender >= Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS(),
            PlayerTypes::NO_PLAYER));
    pkCombatResults->SetExperience(MEMBER_ATTACKER,
        Rules::Combat::Get().CalculateExperienceEarned(true, pkAttacker, pkDefender,
            CombatTypes::COMBAT_MELEE, CombatVersusTypes::COMBAT_UNIT_VS_UNIT,
            iTotalDamageToDefender >= Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS(),
            PlayerTypes::NO_PLAYER));
    const int iMaxHP = Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
    (void)iMaxHP;
    const auto& location = pkCombatResults->GetLocation();
    const bool bAdvance = GetDefenderCount(location, pkDefender->GetOwner(), false) < 2;
    pkCombatResults->SetAttackerAdvances(bAdvance);
    pkCombatResults->SetDefenderRetaliates(true);
    return true;
}

// Linux XP2 RVA 0x28d0110
bool Manager::GenerateMeleeUnitVsDistrictCombatResults(Results* pkCombatResults,
        bool bUseAverageDamage, bool bAbridgedResults) {
    auto* pkAttacker = pkCombatResults->GetUnit(MEMBER_ATTACKER);
    auto* pkDefender = pkCombatResults->GetDistrict(MEMBER_DEFENDER);
    auto* pkPlot = Context::Globals::GetMap()->GetPlot(pkCombatResults->GetLocation());
    const auto eDefenseType = Rules::Combat::Get().GetDefenseType(pkDefender,
        pkCombatResults->GetLocation(), pkAttacker, CombatTypes::COMBAT_MELEE);
    bool bAmphibiousAttack = false;
    if (pkAttacker->IsEmbarked() && pkPlot)
        bAmphibiousAttack = pkPlot->IsCoastalLand(-1);
    FixedPoint xAttackerStrength(pkAttacker->GetCombat(bAmphibiousAttack));
    FixedPoint xDefenderStrength = pkDefender->GetBaseDefenseStrength();
    FixedPoint xAttackerStrengthModifier(0);
    FixedPoint xDefenseStrengthModifier = pkDefender->GetBaseDefenseStrengthModifiers(
        bAbridgedResults ? nullptr : pkCombatResults, false);
    auto* pInstance = Context::Globals::GetGame();
    auto* gameEffects = pInstance->GetGameEffects();
    auto& combatProposals = gameEffects->GetCombatProposals();
    GameEffects::ProposedCombat combat(pkAttacker, pkDefender, pkPlot,
        CombatTypes::COMBAT_MELEE);
    const auto handle = combatProposals.ProposeCombat(combat);
    if (bAbridgedResults) {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, eDefenseType, CombatTypes::COMBAT_MELEE,
            handle, nullptr, true);
        xDefenseStrengthModifier += Rules::Combat::Get().GetDefenseStrengthModifier(
            pkDefender, eDefenseType, pkAttacker, CombatTypes::COMBAT_MELEE, handle,
            nullptr, MEMBER_DEFENDER);
    } else {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, eDefenseType, CombatTypes::COMBAT_MELEE,
            handle, pkCombatResults, true);
        xDefenseStrengthModifier += Rules::Combat::Get().GetDefenseStrengthModifier(
            pkDefender, eDefenseType, pkAttacker, CombatTypes::COMBAT_MELEE, handle,
            pkCombatResults, MEMBER_DEFENDER);
    }
    combatProposals.ForgetCombat(handle);

    int iDamageToAttacker = Rules::Combat::Get().CalculateDamage(pkDefender,
        xDefenderStrength + xDefenseStrengthModifier, pkAttacker,
        xAttackerStrength + xAttackerStrengthModifier, CombatTypes::COMBAT_MELEE,
        bUseAverageDamage);
    int iDamageToDistrict = Rules::Combat::Get().CalculateDamage(pkAttacker,
        xAttackerStrength + xAttackerStrengthModifier, pkDefender,
        xDefenderStrength + xDefenseStrengthModifier,
        DefenseTypes::DISTRICT_DEFENSE_GARRISON, CombatTypes::COMBAT_MELEE,
        bUseAverageDamage);
    int iDamageToDistrictDefenses = Rules::Combat::Get().CalculateDamage(pkAttacker,
        xAttackerStrength + xAttackerStrengthModifier, pkDefender,
        xDefenderStrength + xDefenseStrengthModifier,
        DefenseTypes::DISTRICT_DEFENSE_OUTER, CombatTypes::COMBAT_MELEE,
        bUseAverageDamage);
    int iTotalDamageToAttacker = iDamageToAttacker + pkAttacker->GetDamage();
    int iTotalDamageToDistrict = iDamageToDistrict +
        pkDefender->GetDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON);
    int iTotalDamageToDistrictDefenses = iDamageToDistrictDefenses +
        pkDefender->GetDamage(DefenseTypes::DISTRICT_DEFENSE_OUTER);
    if (iTotalDamageToDistrict >= pkDefender->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON) &&
        iTotalDamageToAttacker >= pkAttacker->GetMaxDamage()) {
        const int attackerExcessDamage = iTotalDamageToAttacker - pkAttacker->GetMaxDamage();
        const int defenderExcessDamage = iTotalDamageToDistrict -
            pkDefender->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON);
        if (attackerExcessDamage > defenderExcessDamage) {
            iDamageToDistrict = pkDefender->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON) -
                pkDefender->GetDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON) - 1;
            iTotalDamageToDistrict = iDamageToDistrict +
                pkDefender->GetDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON);
        } else {
            iDamageToAttacker = pkAttacker->GetMaxDamage() - pkAttacker->GetDamage() - 1;
            iTotalDamageToAttacker = iDamageToAttacker + pkAttacker->GetDamage();
        }
    }
    const bool bIsCaptured = pkDefender->IsCityCenter() &&
        iTotalDamageToDistrict >= pkDefender->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON);

    pkCombatResults->SetType(CombatTypes::COMBAT_MELEE);
    pkCombatResults->SetDamageTo(MEMBER_DEFENDER, iDamageToDistrict);
    pkCombatResults->SetDamageFrom(MEMBER_DEFENDER, iDamageToAttacker);
    pkCombatResults->SetFinalDamageTo(MEMBER_DEFENDER, iTotalDamageToDistrict);
    pkCombatResults->SetDefenseDamageTo(MEMBER_DEFENDER, iDamageToDistrictDefenses);
    pkCombatResults->SetFinalDefenseDamageTo(MEMBER_DEFENDER, iTotalDamageToDistrictDefenses);
    pkCombatResults->SetDamageTo(MEMBER_ATTACKER, iDamageToAttacker);
    pkCombatResults->SetFinalDamageTo(MEMBER_ATTACKER, iTotalDamageToAttacker);
    pkCombatResults->SetDefenseType(eDefenseType);
    pkCombatResults->SetCombatStrength(MEMBER_ATTACKER, xAttackerStrength.AsInt());
    pkCombatResults->SetCombatStrength(MEMBER_DEFENDER, xDefenderStrength.AsInt());
    pkCombatResults->SetStrengthModifier(MEMBER_ATTACKER, xAttackerStrengthModifier.Round());
    pkCombatResults->SetStrengthModifier(MEMBER_DEFENDER, xDefenseStrengthModifier.Round());
    pkCombatResults->SetMaxHitPoints(MEMBER_ATTACKER, pkAttacker->GetMaxDamage());
    pkCombatResults->SetMaxHitPoints(MEMBER_DEFENDER,
        pkDefender->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON));
    pkCombatResults->SetMaxDefenseHitPoints(MEMBER_DEFENDER,
        pkDefender->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_OUTER));
    int iExperience = Rules::Combat::Get().CalculateExperienceEarned(true, pkAttacker,
        nullptr, CombatTypes::COMBAT_MELEE, CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT,
        bIsCaptured, pkDefender->GetOwner());
    pkCombatResults->SetExperience(MEMBER_DEFENDER, 0);
    pkCombatResults->SetExperience(MEMBER_ATTACKER, iExperience);
    bool bAdvance = false;
    if (iTotalDamageToDistrict >= pkDefender->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON)) {
        bAdvance = Rules::Combat::Get().CanCapture(pkAttacker, pkDefender);
        if (bAdvance && pkAttacker->GetDomain() == DomainTypes::DOMAIN_SEA &&
            pkDefender->IsCityCenter()) {
            bAdvance &= Player::Manager::GetInstance().GetPlayer(pkAttacker->GetOwner()).IsMajor();
        }
    }
    pkCombatResults->SetAttackerAdvances(bAdvance);
    pkCombatResults->SetDefenderRetaliates(true);
    auto& kAttackerPlayer = Context::Globals::GetPlayer(pkAttacker->GetOwner());
    pkCombatResults->SetEra(MEMBER_ATTACKER, kAttackerPlayer.GetEra());
    auto& kDefenderPlayer = Context::Globals::GetPlayer(pkDefender->GetOwner());
    pkCombatResults->SetEra(MEMBER_DEFENDER, kDefenderPlayer.GetEra());
    return true;
}

// Linux XP2 RVA 0x28d08c0
bool Manager::GenerateRangedUnitVsUnitCombatResults(Results* pkCombatResults,
        bool bUseAverageDamage, bool bAbridgedResults) {
    auto* pkAttacker = pkCombatResults->GetUnit(MEMBER_ATTACKER);
    auto* pkDefender = pkCombatResults->GetUnit(MEMBER_DEFENDER);
    auto* pkPlot = Context::Globals::GetMap()->GetPlot(pkCombatResults->GetLocation());
    FixedPoint xAttackerStrength(pkAttacker->GetRangedCombat());
    FixedPoint xDefenderStrength(pkDefender->GetCombat(false));
    FixedPoint xAttackerStrengthModifier(0);
    FixedPoint xDefenseStrengthModifier(0);
    auto* pInstance = Context::Globals::GetGame();
    auto* gameEffects = pInstance->GetGameEffects();
    auto& combatProposals = gameEffects->GetCombatProposals();
    GameEffects::ProposedCombat combat(pkAttacker, pkDefender, pkPlot,
        CombatTypes::COMBAT_RANGED);
    unsigned int handle = combatProposals.ProposeCombat(combat);
    if (bAbridgedResults) {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, CombatTypes::COMBAT_RANGED, handle,
            nullptr, true);
        xDefenseStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(pkDefender,
            pkPlot, pkAttacker, CombatTypes::COMBAT_RANGED, handle, nullptr, MEMBER_DEFENDER);
    } else {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, CombatTypes::COMBAT_RANGED, handle,
            pkCombatResults, true);
        xDefenseStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(pkDefender,
            pkPlot, pkAttacker, CombatTypes::COMBAT_RANGED, handle, pkCombatResults,
            MEMBER_DEFENDER);
    }
    int iDamageToDefender = Rules::Combat::Get().CalculateUnitVsUnitDamage(
        xDefenderStrength, xDefenseStrengthModifier, xAttackerStrength,
        xAttackerStrengthModifier, bUseAverageDamage);
    int iTotalDamageToDefender = pkDefender->GetDamage() + iDamageToDefender;
    if (iTotalDamageToDefender >= pkDefender->GetMaxDamage()) {
        const auto* combatReference = combatProposals.GetCombatInfo(handle);
        bool bUnitCapture = combatReference->CanCaptureCombatUnits();
        if (bUnitCapture && pkAttacker->GetDomain() == pkDefender->GetDomain() &&
            pkCombatResults && !bAbridgedResults && !pkAttacker->IsBarbarian()) {
            int iCaptureChance = Rules::Combat::Get().GetCaptureChance(pkAttacker, pkDefender);
            auto szString = Localization::Lookup("LOC_COMBAT_PREVIEW_CAPTURE_CHANCE");
            szString << iCaptureChance;
            pkCombatResults->AddPreviewText(MEMBER_ATTACKER, Member::OPPONENT, szString);
        }
    }
    combatProposals.ForgetCombat(handle);

    pkCombatResults->SetType(CombatTypes::COMBAT_RANGED);
    pkCombatResults->SetDamageTo(MEMBER_DEFENDER, iDamageToDefender);
    pkCombatResults->SetFinalDamageTo(MEMBER_DEFENDER, iTotalDamageToDefender);
    pkCombatResults->SetDamageTo(MEMBER_ATTACKER, 0);
    pkCombatResults->SetFinalDamageTo(MEMBER_ATTACKER, 0);
    pkCombatResults->SetCombatStrength(MEMBER_ATTACKER, xAttackerStrength.AsInt());
    pkCombatResults->SetCombatStrength(MEMBER_DEFENDER, xDefenderStrength.AsInt());
    pkCombatResults->SetStrengthModifier(MEMBER_ATTACKER, xAttackerStrengthModifier.Round());
    pkCombatResults->SetStrengthModifier(MEMBER_DEFENDER, xDefenseStrengthModifier.Round());
    pkCombatResults->SetMaxHitPoints(MEMBER_ATTACKER, pkAttacker->GetMaxDamage());
    pkCombatResults->SetMaxHitPoints(MEMBER_DEFENDER, pkDefender->GetMaxDamage());
    pkCombatResults->SetExperience(MEMBER_DEFENDER,
        Rules::Combat::Get().CalculateExperienceEarned(false, pkAttacker, pkDefender,
            CombatTypes::COMBAT_RANGED, CombatVersusTypes::COMBAT_UNIT_VS_UNIT, false,
            PlayerTypes::NO_PLAYER));
    bool bDefeated = iTotalDamageToDefender >=
        Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
    pkCombatResults->SetExperience(MEMBER_ATTACKER,
        Rules::Combat::Get().CalculateExperienceEarned(true, pkAttacker, pkDefender,
            CombatTypes::COMBAT_RANGED, CombatVersusTypes::COMBAT_UNIT_VS_UNIT, bDefeated,
            PlayerTypes::NO_PLAYER));
    pkCombatResults->SetAttackerAdvances(false);
    pkCombatResults->SetDefenderRetaliates(false);
    return true;
}

// Linux XP2 RVA 0x28d0de0
bool Manager::GenerateRangedUnitVsDistrictCombatResults(Results* pkCombatResults,
        bool bUseAverageDamage, bool bAbridgedResults) {
    auto* pkAttacker = pkCombatResults->GetUnit(MEMBER_ATTACKER);
    auto* pkDefender = pkCombatResults->GetDistrict(MEMBER_DEFENDER);
    auto* pkPlot = Context::Globals::GetMap()->GetPlot(pkCombatResults->GetLocation());
    GameCore::DefenseTypes eDefenseType = Rules::Combat::Get().GetDefenseType(pkDefender,
        pkCombatResults->GetLocation(), pkAttacker, CombatTypes::COMBAT_RANGED);
    FixedPoint xAttackerStrength(pkAttacker->GetRangedCombat());
    FixedPoint xDefenderStrength = pkDefender->GetBaseDefenseStrength();
    FixedPoint xAttackerStrengthModifier(0);
    FixedPoint xDefenseStrengthModifier = pkDefender->GetBaseDefenseStrengthModifiers(
        bAbridgedResults ? nullptr : pkCombatResults, false);
    auto* pInstance = Context::Globals::GetGame();
    auto* gameEffects = pInstance->GetGameEffects();
    auto& combatProposals = gameEffects->GetCombatProposals();
    GameEffects::ProposedCombat combat(pkAttacker, pkDefender, pkPlot,
        CombatTypes::COMBAT_RANGED);
    unsigned int handle = combatProposals.ProposeCombat(combat);
    if (bAbridgedResults) {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, eDefenseType, CombatTypes::COMBAT_RANGED,
            handle, nullptr, true);
        xDefenseStrengthModifier += Rules::Combat::Get().GetDefenseStrengthModifier(
            pkDefender, eDefenseType, pkAttacker, CombatTypes::COMBAT_RANGED, handle, nullptr,
            MEMBER_DEFENDER);
    } else {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, eDefenseType, CombatTypes::COMBAT_RANGED,
            handle, pkCombatResults, true);
        xDefenseStrengthModifier += Rules::Combat::Get().GetDefenseStrengthModifier(
            pkDefender, eDefenseType, pkAttacker, CombatTypes::COMBAT_RANGED, handle,
            pkCombatResults, MEMBER_DEFENDER);
    }
    combatProposals.ForgetCombat(handle);

    int iDamageToDistrict = Rules::Combat::Get().CalculateDamage(pkAttacker,
        xAttackerStrength + xAttackerStrengthModifier, pkDefender,
        xDefenderStrength + xDefenseStrengthModifier,
        DefenseTypes::DISTRICT_DEFENSE_GARRISON, CombatTypes::COMBAT_RANGED,
        bUseAverageDamage);
    int iDamageToDistrictDefenses = Rules::Combat::Get().CalculateDamage(pkAttacker,
        xAttackerStrength + xAttackerStrengthModifier, pkDefender,
        xDefenderStrength + xDefenseStrengthModifier,
        DefenseTypes::DISTRICT_DEFENSE_OUTER, CombatTypes::COMBAT_RANGED,
        bUseAverageDamage);
    int iTotalDamageToDistrict = iDamageToDistrict + pkDefender->GetDamage(
        DefenseTypes::DISTRICT_DEFENSE_GARRISON);
    int iTotalDamageToDistrictDefenses = iDamageToDistrictDefenses + pkDefender->GetDamage(
        DefenseTypes::DISTRICT_DEFENSE_OUTER);

    pkCombatResults->SetType(CombatTypes::COMBAT_RANGED);
    pkCombatResults->SetDamageTo(MEMBER_DEFENDER, iDamageToDistrict);
    pkCombatResults->SetFinalDamageTo(MEMBER_DEFENDER, iTotalDamageToDistrict);
    pkCombatResults->SetDefenseDamageTo(MEMBER_DEFENDER, iDamageToDistrictDefenses);
    pkCombatResults->SetFinalDefenseDamageTo(MEMBER_DEFENDER, iTotalDamageToDistrictDefenses);
    pkCombatResults->SetDamageTo(MEMBER_ATTACKER, 0);
    pkCombatResults->SetFinalDamageTo(MEMBER_ATTACKER, 0);
    pkCombatResults->SetDefenseType(eDefenseType);
    pkCombatResults->SetCombatStrength(MEMBER_ATTACKER, xAttackerStrength.AsInt());
    pkCombatResults->SetCombatStrength(MEMBER_DEFENDER, xDefenderStrength.AsInt());
    pkCombatResults->SetStrengthModifier(MEMBER_ATTACKER, xAttackerStrengthModifier.Round());
    pkCombatResults->SetStrengthModifier(MEMBER_DEFENDER, xDefenseStrengthModifier.Round());
    pkCombatResults->SetMaxHitPoints(MEMBER_ATTACKER, pkAttacker->GetMaxDamage());
    pkCombatResults->SetMaxHitPoints(MEMBER_DEFENDER,
        pkDefender->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON));
    pkCombatResults->SetMaxDefenseHitPoints(MEMBER_DEFENDER,
        pkDefender->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_OUTER));
    if (pkDefender->GetDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON) <
        pkDefender->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON)) {
        int iExperience = Rules::Combat::Get().CalculateExperienceEarned(true, pkAttacker, nullptr,
            CombatTypes::COMBAT_RANGED, CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT, false,
            pkDefender->GetOwner());
        pkCombatResults->SetExperience(MEMBER_ATTACKER, iExperience);
    }
    pkCombatResults->SetExperience(MEMBER_DEFENDER, 0);
    pkCombatResults->SetAttackerAdvances(false);
    pkCombatResults->SetDefenderRetaliates(false);
    auto& kAttackerPlayer = Context::Globals::GetPlayer(pkAttacker->GetOwner());
    pkCombatResults->SetEra(MEMBER_ATTACKER, kAttackerPlayer.GetEra());
    auto& kDefenderPlayer = Context::Globals::GetPlayer(pkDefender->GetOwner());
    pkCombatResults->SetEra(MEMBER_DEFENDER, kDefenderPlayer.GetEra());
    return true;
}

// Linux XP2 RVA 0x28d1340
bool Manager::GenerateRangedDistrictVsUnitCombatResults(Results* pkCombatResults,
        bool bUseAverageDamage, bool bAbridgedResults) {
    auto* pkAttacker = pkCombatResults->GetDistrict(MEMBER_ATTACKER);
    auto* pkDefender = pkCombatResults->GetUnit(MEMBER_DEFENDER);
    auto* pkPlot = Context::Globals::GetMap()->GetPlot(pkCombatResults->GetLocation());
    FixedPoint xAttackerStrength = pkAttacker->GetAttackStrength(false);
    FixedPoint xDefenderStrength(pkDefender->GetCombat(false));
    FixedPoint xAttackerStrengthModifier(0);
    FixedPoint xDefenseStrengthModifier(0);
    auto* pInstance = Context::Globals::GetGame();
    auto* gameEffects = pInstance->GetGameEffects();
    auto& combatProposals = gameEffects->GetCombatProposals();
    GameEffects::ProposedCombat combat(pkAttacker, pkDefender, pkPlot,
        CombatTypes::COMBAT_RANGED);
    unsigned int handle = combatProposals.ProposeCombat(combat);
    if (bAbridgedResults) {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkDefender, CombatTypes::COMBAT_RANGED, handle, nullptr, true);
        xDefenseStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(pkDefender,
            pkPlot, pkAttacker, CombatTypes::COMBAT_RANGED, handle, nullptr, MEMBER_DEFENDER);
    } else {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkDefender, CombatTypes::COMBAT_RANGED, handle, pkCombatResults, true);
        xDefenseStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(pkDefender,
            pkPlot, pkAttacker, CombatTypes::COMBAT_RANGED, handle, pkCombatResults,
            MEMBER_DEFENDER);
    }
    combatProposals.ForgetCombat(handle);

    int iDamageToDefender = Rules::Combat::Get().CalculateDamage(pkAttacker,
        xAttackerStrength + xAttackerStrengthModifier, pkDefender,
        xDefenderStrength + xDefenseStrengthModifier,
        CombatTypes::COMBAT_RANGED, bUseAverageDamage);
    int iTotalDamageToDefender = iDamageToDefender + pkDefender->GetDamage();

    pkCombatResults->SetType(CombatTypes::COMBAT_RANGED);
    pkCombatResults->SetDamageTo(MEMBER_DEFENDER, iDamageToDefender);
    pkCombatResults->SetFinalDamageTo(MEMBER_DEFENDER, iTotalDamageToDefender);
    pkCombatResults->SetDamageTo(MEMBER_ATTACKER, 0);
    pkCombatResults->SetFinalDamageTo(MEMBER_ATTACKER, 0);
    pkCombatResults->SetCombatStrength(MEMBER_ATTACKER, xAttackerStrength.AsInt());
    pkCombatResults->SetCombatStrength(MEMBER_DEFENDER, xDefenderStrength.AsInt());
    pkCombatResults->SetStrengthModifier(MEMBER_ATTACKER, xAttackerStrengthModifier.Round());
    pkCombatResults->SetStrengthModifier(MEMBER_DEFENDER, xDefenseStrengthModifier.Round());
    pkCombatResults->SetMaxHitPoints(MEMBER_ATTACKER,
        pkAttacker->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON));
    pkCombatResults->SetMaxDefenseHitPoints(MEMBER_ATTACKER,
        pkAttacker->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_OUTER));
    pkCombatResults->SetMaxHitPoints(MEMBER_DEFENDER, pkDefender->GetMaxDamage());
    int iExperience = Rules::Combat::Get().CalculateExperienceEarned(false, nullptr, pkDefender,
            CombatTypes::COMBAT_RANGED, CombatVersusTypes::COMBAT_DISTRICT_VS_UNIT, false,
            PlayerTypes::NO_PLAYER);
    pkCombatResults->SetExperience(MEMBER_DEFENDER, iExperience);
    pkCombatResults->SetExperience(MEMBER_ATTACKER, 0);
    pkCombatResults->SetAttackerAdvances(false);
    pkCombatResults->SetDefenderRetaliates(false);
    auto& kAttackerPlayer = Context::Globals::GetPlayer(pkAttacker->GetOwner());
    pkCombatResults->SetEra(MEMBER_ATTACKER, kAttackerPlayer.GetEra());
    auto& kDefenderPlayer = Context::Globals::GetPlayer(pkDefender->GetOwner());
    pkCombatResults->SetEra(MEMBER_DEFENDER, kDefenderPlayer.GetEra());
    return true;
}

// Linux XP2 RVA 0x28d1750
bool Manager::GenerateBombardUnitVsUnitCombatResults(Results* pkCombatResults,
        bool bUseAverageDamage, bool bAbridgedResults) {
    auto* pkAttacker = pkCombatResults->GetUnit(MEMBER_ATTACKER);
    auto* pkDefender = pkCombatResults->GetUnit(MEMBER_DEFENDER);
    auto* pkPlot = Context::Globals::GetMap()->GetPlot(pkCombatResults->GetLocation());
    FixedPoint xAttackerStrength(pkAttacker->GetBombardCombat());
    FixedPoint xDefenderStrength(pkDefender->GetCombat(false));
    FixedPoint xAttackerStrengthModifier(0);
    FixedPoint xDefenseStrengthModifier(0);
    auto* pInstance = Context::Globals::GetGame();
    auto* gameEffects = pInstance->GetGameEffects();
    auto& combatProposals = gameEffects->GetCombatProposals();
    GameEffects::ProposedCombat combat(pkAttacker, pkDefender, pkPlot,
        CombatTypes::COMBAT_BOMBARD);
    unsigned int handle = combatProposals.ProposeCombat(combat);
    if (!bAbridgedResults) {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, CombatTypes::COMBAT_BOMBARD, handle,
            pkCombatResults, true);
        xDefenseStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(pkDefender,
            pkPlot, pkAttacker, CombatTypes::COMBAT_BOMBARD, handle, pkCombatResults,
            MEMBER_DEFENDER);
    } else {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, CombatTypes::COMBAT_BOMBARD, handle,
            nullptr, true);
        xDefenseStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(pkDefender,
            pkPlot, pkAttacker, CombatTypes::COMBAT_BOMBARD, handle, nullptr, MEMBER_DEFENDER);
    }
    combatProposals.ForgetCombat(handle);

    int iDamageToDefender = Rules::Combat::Get().CalculateUnitVsUnitDamage(
        xDefenderStrength, xDefenseStrengthModifier, xAttackerStrength,
        xAttackerStrengthModifier, bUseAverageDamage);
    int iTotalDamageToDefender = iDamageToDefender + pkDefender->GetDamage();

    pkCombatResults->SetType(CombatTypes::COMBAT_BOMBARD);
    pkCombatResults->SetDamageTo(MEMBER_DEFENDER, iDamageToDefender);
    pkCombatResults->SetFinalDamageTo(MEMBER_DEFENDER, iTotalDamageToDefender);
    pkCombatResults->SetDamageTo(MEMBER_ATTACKER, 0);
    pkCombatResults->SetFinalDamageTo(MEMBER_ATTACKER, 0);
    pkCombatResults->SetCombatStrength(MEMBER_ATTACKER, xAttackerStrength.AsInt());
    pkCombatResults->SetCombatStrength(MEMBER_DEFENDER, xDefenderStrength.AsInt());
    pkCombatResults->SetStrengthModifier(MEMBER_ATTACKER, xAttackerStrengthModifier.Round());
    pkCombatResults->SetStrengthModifier(MEMBER_DEFENDER, xDefenseStrengthModifier.Round());
    pkCombatResults->SetMaxHitPoints(MEMBER_ATTACKER, pkAttacker->GetMaxDamage());
    pkCombatResults->SetMaxHitPoints(MEMBER_DEFENDER, pkDefender->GetMaxDamage());
    int iExperience = Rules::Combat::Get().CalculateExperienceEarned(false, pkAttacker, pkDefender,
            CombatTypes::COMBAT_BOMBARD, CombatVersusTypes::COMBAT_UNIT_VS_UNIT, false,
            PlayerTypes::NO_PLAYER);
    pkCombatResults->SetExperience(MEMBER_DEFENDER, iExperience);
    iExperience = Rules::Combat::Get().CalculateExperienceEarned(true, pkAttacker, pkDefender,
            CombatTypes::COMBAT_BOMBARD, CombatVersusTypes::COMBAT_UNIT_VS_UNIT,
            iTotalDamageToDefender >= Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS(),
            PlayerTypes::NO_PLAYER);
    pkCombatResults->SetExperience(MEMBER_ATTACKER, iExperience);
    pkCombatResults->SetAttackerAdvances(false);
    pkCombatResults->SetDefenderRetaliates(false);
    return true;
}

// Linux XP2 RVA 0x28d1b80
bool Manager::GenerateBombardUnitVsDistrictCombatResults(Results* pkCombatResults,
        bool bUseAverageDamage, bool bAbridgedResults) {
    auto* pkAttacker = pkCombatResults->GetUnit(MEMBER_ATTACKER);
    auto* pkDefender = pkCombatResults->GetDistrict(MEMBER_DEFENDER);
    auto* pkPlot = Context::Globals::GetMap()->GetPlot(pkCombatResults->GetLocation());
    GameCore::DefenseTypes eDefenseType = Rules::Combat::Get().GetDefenseType(pkDefender,
        pkCombatResults->GetLocation(), pkAttacker, CombatTypes::COMBAT_BOMBARD);
    FixedPoint xAttackerStrength(pkAttacker->GetBombardCombat());
    FixedPoint xDefenderStrength = pkDefender->GetBaseDefenseStrength();
    FixedPoint xAttackerStrengthModifier(0);
    FixedPoint xDefenseStrengthModifier = pkDefender->GetBaseDefenseStrengthModifiers(
        bAbridgedResults ? nullptr : pkCombatResults, false);
    auto* pInstance = Context::Globals::GetGame();
    auto* gameEffects = pInstance->GetGameEffects();
    auto& combatProposals = gameEffects->GetCombatProposals();
    GameEffects::ProposedCombat combat(pkAttacker, pkDefender, pkPlot,
        CombatTypes::COMBAT_BOMBARD);
    unsigned int handle = combatProposals.ProposeCombat(combat);
    if (bAbridgedResults) {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, eDefenseType, CombatTypes::COMBAT_BOMBARD,
            handle, nullptr, true);
        xDefenseStrengthModifier += Rules::Combat::Get().GetDefenseStrengthModifier(
            pkDefender, eDefenseType, pkAttacker, CombatTypes::COMBAT_BOMBARD, handle, nullptr,
            MEMBER_DEFENDER);
    } else {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, eDefenseType, CombatTypes::COMBAT_BOMBARD,
            handle, pkCombatResults, true);
        xDefenseStrengthModifier += Rules::Combat::Get().GetDefenseStrengthModifier(
            pkDefender, eDefenseType, pkAttacker, CombatTypes::COMBAT_BOMBARD, handle,
            pkCombatResults, MEMBER_DEFENDER);
    }
    combatProposals.ForgetCombat(handle);

    int iDamageToDistrict = Rules::Combat::Get().CalculateDamage(pkAttacker,
        xAttackerStrength + xAttackerStrengthModifier, pkDefender,
        xDefenderStrength + xDefenseStrengthModifier,
        DefenseTypes::DISTRICT_DEFENSE_GARRISON, CombatTypes::COMBAT_BOMBARD,
        bUseAverageDamage);
    int iTotalDamageToDistrict = iDamageToDistrict + pkDefender->GetDamage(
        DefenseTypes::DISTRICT_DEFENSE_GARRISON);
    int iDamageToDistrictDefenses = Rules::Combat::Get().CalculateDamage(pkAttacker,
        xAttackerStrength + xAttackerStrengthModifier, pkDefender,
        xDefenderStrength + xDefenseStrengthModifier,
        DefenseTypes::DISTRICT_DEFENSE_OUTER, CombatTypes::COMBAT_BOMBARD,
        bUseAverageDamage);
    int iTotalDamageToDistrictDefenses = iDamageToDistrictDefenses + pkDefender->GetDamage(
        DefenseTypes::DISTRICT_DEFENSE_OUTER);

    pkCombatResults->SetType(CombatTypes::COMBAT_BOMBARD);
    pkCombatResults->SetDamageTo(MEMBER_DEFENDER, iDamageToDistrict);
    pkCombatResults->SetFinalDamageTo(MEMBER_DEFENDER, iTotalDamageToDistrict);
    pkCombatResults->SetDefenseDamageTo(MEMBER_DEFENDER, iDamageToDistrictDefenses);
    pkCombatResults->SetFinalDefenseDamageTo(MEMBER_DEFENDER, iTotalDamageToDistrictDefenses);
    pkCombatResults->SetDamageTo(MEMBER_ATTACKER, 0);
    pkCombatResults->SetFinalDamageTo(MEMBER_ATTACKER, 0);
    pkCombatResults->SetDefenseType(eDefenseType);
    pkCombatResults->SetCombatStrength(MEMBER_ATTACKER, xAttackerStrength.AsInt());
    pkCombatResults->SetCombatStrength(MEMBER_DEFENDER, xDefenderStrength.AsInt());
    pkCombatResults->SetStrengthModifier(MEMBER_ATTACKER, xAttackerStrengthModifier.Round());
    pkCombatResults->SetStrengthModifier(MEMBER_DEFENDER, xDefenseStrengthModifier.Round());
    pkCombatResults->SetMaxHitPoints(MEMBER_ATTACKER, pkAttacker->GetMaxDamage());
    pkCombatResults->SetMaxHitPoints(MEMBER_DEFENDER,
        pkDefender->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON));
    pkCombatResults->SetMaxDefenseHitPoints(MEMBER_DEFENDER,
        pkDefender->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_OUTER));
    if (pkDefender->GetDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON) <
        pkDefender->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON)) {
        int iExperience = Rules::Combat::Get().CalculateExperienceEarned(true, pkAttacker, nullptr,
            CombatTypes::COMBAT_BOMBARD, CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT, false,
            pkDefender->GetOwner());
        pkCombatResults->SetExperience(MEMBER_ATTACKER, iExperience);
    }
    pkCombatResults->SetExperience(MEMBER_DEFENDER, 0);
    pkCombatResults->SetAttackerAdvances(false);
    pkCombatResults->SetDefenderRetaliates(false);
    auto& kAttackerPlayer = Context::Globals::GetPlayer(pkAttacker->GetOwner());
    pkCombatResults->SetEra(MEMBER_ATTACKER, kAttackerPlayer.GetEra());
    auto& kDefenderPlayer = Context::Globals::GetPlayer(pkDefender->GetOwner());
    pkCombatResults->SetEra(MEMBER_DEFENDER, kDefenderPlayer.GetEra());
    return true;
}

// Linux XP2 RVA 0x28d3a60
bool Manager::GenerateAirUnitVsDistrictCombatResults(Results* pkCombatResults,
        bool bUseAverageDamage, bool bAbridgedResults) {
    auto* pkAttacker = pkCombatResults->GetUnit(MEMBER_ATTACKER);
    auto* pkDefender = pkCombatResults->GetDistrict(MEMBER_DEFENDER);
    auto* pkInterceptor = pkCombatResults->GetUnit(MEMBER_INTERCEPTOR);
    auto* pkAntiAir = pkCombatResults->GetUnit(MEMBER_ANTI_AIR);
    auto* pkPlot = Context::Globals::GetMap()->GetPlot(pkCombatResults->GetLocation());
    FixedPoint xAttackerStrength(pkAttacker->GetCombat(true));
    FixedPoint xDefenderStrength = pkDefender->GetBaseDefenseStrength();
    FixedPoint xAttackerStrengthModifier(0);
    FixedPoint xDefenseStrengthModifier = pkDefender->GetBaseDefenseStrengthModifiers(
        bAbridgedResults ? nullptr : pkCombatResults, false);
    auto* pInstance = Context::Globals::GetGame();
    auto* gameEffects = pInstance->GetGameEffects();
    auto& combatProposals = gameEffects->GetCombatProposals();
    int iTotalDamageToAttacker = 0;
    int iTotalDamageToInterceptor = 0;
    FixedPoint xDamagePenalty(0);
    FixedPoint xInterceptorDamagePenalty(0);

    if (pkInterceptor) {
        GameEffects::ProposedCombat combat(pkAttacker, pkInterceptor, pkPlot,
            CombatTypes::COMBAT_MELEE);
        const auto handle = combatProposals.ProposeCombat(combat);
        FixedPoint xInterceptorStrength;
        xInterceptorStrength = pkInterceptor->GetCombat(false);
        FixedPoint xInterceptorStrengthModifier;
        if (bAbridgedResults) {
            xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(
                pkAttacker, pkCombatResults->GetLocation(), pkInterceptor,
                CombatTypes::COMBAT_MELEE, handle, nullptr, true);
            xInterceptorStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(
                pkInterceptor, pkPlot, pkAttacker, CombatTypes::COMBAT_MELEE, handle, nullptr,
                MEMBER_INTERCEPTOR);
        } else {
            xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(
                pkAttacker, pkCombatResults->GetLocation(), pkInterceptor,
                CombatTypes::COMBAT_MELEE, handle, pkCombatResults, true);
            xInterceptorStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(
                pkInterceptor, pkPlot, pkAttacker, CombatTypes::COMBAT_MELEE, handle,
                pkCombatResults, MEMBER_INTERCEPTOR);
        }
        int iDamageToAttacker = Rules::Combat::Get().CalculateUnitVsUnitDamage(
            xAttackerStrength, xAttackerStrengthModifier, xInterceptorStrength,
            xInterceptorStrengthModifier, bUseAverageDamage);
        int iDamageToInterceptor = Rules::Combat::Get().CalculateUnitVsUnitDamage(
            xInterceptorStrength, xInterceptorStrengthModifier, xAttackerStrength,
            xAttackerStrengthModifier,
            bUseAverageDamage);
        iTotalDamageToAttacker += iDamageToAttacker;
        if (!bAbridgedResults) {
            int iPercentDamaged = (pkAttacker->GetDamage() + iTotalDamageToAttacker) * 100 /
                Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
            xInterceptorDamagePenalty = Rules::Combat::Get().GetStrengthReductionForDamage(
                iPercentDamaged,
                pkAttacker->GetCombatModifiers().GetStrengthReductionForDamageModifier(), -1,
                nullptr);
            auto szString = Localization::Lookup("LOC_COMBAT_PREVIEW_DAMAGE_FROM_INTERCEPTOR");
            szString << xInterceptorDamagePenalty.Round();
            pkCombatResults->AddPreviewText(MEMBER_ATTACKER, Member::INTERCEPTOR, szString);
        }
        pkCombatResults->SetDamageTo(MEMBER_INTERCEPTOR, iDamageToInterceptor);
        pkCombatResults->SetDamageFrom(MEMBER_INTERCEPTOR, iDamageToAttacker);
        iTotalDamageToInterceptor = pkInterceptor->GetDamage() + iDamageToInterceptor;
        pkCombatResults->SetFinalDamageTo(MEMBER_INTERCEPTOR, iTotalDamageToInterceptor);
        pkCombatResults->SetCombatStrength(MEMBER_INTERCEPTOR, xInterceptorStrength.AsInt());
        pkCombatResults->SetStrengthModifier(MEMBER_INTERCEPTOR,
            xInterceptorStrengthModifier.Round());
        pkCombatResults->SetMaxHitPoints(MEMBER_INTERCEPTOR, pkInterceptor->GetMaxDamage());
        if (pkInterceptor->GetCombat(false) > 0) {
            const bool bInterceptorDefeated = iTotalDamageToInterceptor >=
                Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
            pkCombatResults->SetExperience(MEMBER_INTERCEPTOR,
                Rules::Combat::Get().CalculateExperienceEarned(false, pkAttacker, pkInterceptor,
                    CombatTypes::COMBAT_MELEE, CombatVersusTypes::COMBAT_UNIT_VS_UNIT,
                    bInterceptorDefeated,
                    PlayerTypes::NO_PLAYER));
        }
        combatProposals.ForgetCombat(handle);
    }

    if (pkAntiAir) {
        GameEffects::ProposedCombat combat(pkAttacker, pkAntiAir, pkPlot,
            CombatTypes::COMBAT_RANGED);
        const auto handle = combatProposals.ProposeCombat(combat);
        FixedPoint xAntiAirStrength(pkAntiAir->GetAntiAirCombat());
        FixedPoint xAntiAirStrengthModifier;
        if (bAbridgedResults) {
            xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(
                pkAttacker, pkCombatResults->GetLocation(), pkAntiAir, CombatTypes::COMBAT_RANGED,
                handle, nullptr, true);
            xAntiAirStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(
                pkAntiAir, pkPlot, pkAttacker, CombatTypes::COMBAT_RANGED, handle, nullptr,
                MEMBER_ANTI_AIR);
        } else {
            xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(
                pkAttacker, pkCombatResults->GetLocation(), pkAntiAir, CombatTypes::COMBAT_RANGED,
                handle, pkCombatResults, true);
            xAntiAirStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(
                pkAntiAir, pkPlot, pkAttacker, CombatTypes::COMBAT_RANGED, handle, pkCombatResults,
                MEMBER_ANTI_AIR);
        }
        int iDamageToAttacker = Rules::Combat::Get().CalculateUnitVsUnitDamage(
            xAttackerStrength, xAttackerStrengthModifier, xAntiAirStrength,
            xAntiAirStrengthModifier,
            bUseAverageDamage);
        iTotalDamageToAttacker += iDamageToAttacker;
        if (!bAbridgedResults) {
            int iPercentDamaged = (pkAttacker->GetDamage() + iTotalDamageToAttacker) * 100 /
                Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
            xDamagePenalty = Rules::Combat::Get().GetStrengthReductionForDamage(iPercentDamaged,
                pkAttacker->GetCombatModifiers().GetStrengthReductionForDamageModifier(), -1,
                nullptr) - xInterceptorDamagePenalty;
            auto szString = Localization::Lookup("LOC_COMBAT_PREVIEW_DAMAGE_FROM_ANTI_AIR");
            szString << xDamagePenalty.Round();
            pkCombatResults->AddPreviewText(MEMBER_ATTACKER, Member::ANTI_AIR, szString);
        }
        pkCombatResults->SetDamageFrom(MEMBER_ANTI_AIR, iDamageToAttacker);
        pkCombatResults->SetCombatStrength(MEMBER_ANTI_AIR, xAntiAirStrength.AsInt());
        pkCombatResults->SetStrengthModifier(MEMBER_ANTI_AIR, xAntiAirStrengthModifier.Round());
        pkCombatResults->SetExperience(MEMBER_ANTI_AIR,
            Rules::Combat::Get().CalculateExperienceEarned(false, pkAttacker, pkAntiAir,
                CombatTypes::COMBAT_RANGED, CombatVersusTypes::COMBAT_UNIT_VS_UNIT, false,
                PlayerTypes::NO_PLAYER));
        combatProposals.ForgetCombat(handle);
    }

    CombatTypes eCombat = CombatTypes::COMBAT_AIR;
    int iRangedStrength = pkAttacker->GetRangedCombat();
    int iBombardStrength = pkAttacker->GetBombardCombat();
    if (iRangedStrength > iBombardStrength) {
        xAttackerStrength = FixedPoint(iRangedStrength);
        eCombat = CombatTypes::COMBAT_RANGED;
    } else if (iBombardStrength > iRangedStrength) {
        xAttackerStrength = FixedPoint(iBombardStrength);
        eCombat = CombatTypes::COMBAT_BOMBARD;
    }
    auto eDefenseType = Rules::Combat::Get().GetDefenseType(pkDefender,
        pkCombatResults->GetLocation(), pkAttacker, eCombat);
    GameEffects::ProposedCombat combat(pkAttacker, pkDefender, pkPlot, eCombat);
    const auto handle = combatProposals.ProposeCombat(combat);
    if (!pkAttacker->GetCombatModifiers().IsNoReductionForDamage() && iTotalDamageToAttacker > 0) {
        int iPercentDamaged = (pkAttacker->GetDamage() + iTotalDamageToAttacker) * 100 /
            Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
        xAttackerStrengthModifier = xAttackerStrengthModifier -
            Rules::Combat::Get().GetStrengthReductionForDamage(iPercentDamaged,
                pkAttacker->GetCombatModifiers().GetStrengthReductionForDamageModifier(), -1,
                nullptr);
    }
    if (bAbridgedResults) {
        xAttackerStrengthModifier += Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, eDefenseType, eCombat, handle, nullptr,
            true);
        xDefenseStrengthModifier += Rules::Combat::Get().GetDefenseStrengthModifier(pkDefender,
            eDefenseType, pkAttacker, eCombat, handle, nullptr, MEMBER_DEFENDER);
    } else {
        xAttackerStrengthModifier += Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, eDefenseType, eCombat, handle,
            pkCombatResults, true);
        xDefenseStrengthModifier += Rules::Combat::Get().GetDefenseStrengthModifier(pkDefender,
            eDefenseType, pkAttacker, eCombat, handle, pkCombatResults, MEMBER_DEFENDER);
    }
    combatProposals.ForgetCombat(handle);

    int iDamageToDistrict = Rules::Combat::Get().CalculateDamage(pkAttacker,
        xAttackerStrength + xAttackerStrengthModifier, pkDefender,
        xDefenderStrength + xDefenseStrengthModifier,
        DefenseTypes::DISTRICT_DEFENSE_GARRISON, eCombat, bUseAverageDamage);
    int iDamageToDistrictDefenses = Rules::Combat::Get().CalculateDamage(pkAttacker,
        xAttackerStrength + xAttackerStrengthModifier, pkDefender,
        xDefenderStrength + xDefenseStrengthModifier,
        DefenseTypes::DISTRICT_DEFENSE_OUTER, eCombat, bUseAverageDamage);
    int iTotalDamageToDistrict = pkDefender->GetDamage(
        DefenseTypes::DISTRICT_DEFENSE_GARRISON) + iDamageToDistrict;
    int iTotalDamageToDistrictDefenses = pkDefender->GetDamage(
        DefenseTypes::DISTRICT_DEFENSE_OUTER) + iDamageToDistrictDefenses;

    pkCombatResults->SetType(eCombat);
    pkCombatResults->SetDamageTo(MEMBER_DEFENDER, iDamageToDistrict);
    pkCombatResults->SetFinalDamageTo(MEMBER_DEFENDER, iTotalDamageToDistrict);
    pkCombatResults->SetDefenseDamageTo(MEMBER_DEFENDER, iDamageToDistrictDefenses);
    pkCombatResults->SetFinalDefenseDamageTo(MEMBER_DEFENDER, iTotalDamageToDistrictDefenses);
    pkCombatResults->SetDamageTo(MEMBER_ATTACKER, iTotalDamageToAttacker);
    pkCombatResults->SetFinalDamageTo(MEMBER_ATTACKER,
        pkAttacker->GetDamage() + iTotalDamageToAttacker);
    pkCombatResults->SetFinalDamageTo(MEMBER_INTERCEPTOR, iTotalDamageToInterceptor);
    pkCombatResults->SetCombatStrength(MEMBER_ATTACKER, xAttackerStrength.AsInt());
    pkCombatResults->SetCombatStrength(MEMBER_DEFENDER, xDefenderStrength.AsInt());
    pkCombatResults->SetStrengthModifier(MEMBER_ATTACKER, xAttackerStrengthModifier.Round());
    pkCombatResults->SetStrengthModifier(MEMBER_DEFENDER, xDefenseStrengthModifier.Round());
    pkCombatResults->SetMaxHitPoints(MEMBER_ATTACKER, pkAttacker->GetMaxDamage());
    pkCombatResults->SetMaxHitPoints(MEMBER_DEFENDER,
        pkDefender->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON));
    pkCombatResults->SetMaxDefenseHitPoints(MEMBER_DEFENDER,
        pkDefender->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_OUTER));
    int iExperience = 0;
    if (pkDefender->GetDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON) <
            pkDefender->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON)) {
        const bool bDefeated = iTotalDamageToDistrict >=
            Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
        iExperience = Rules::Combat::Get().CalculateExperienceEarned(true, pkAttacker, nullptr,
            eCombat, CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT, bDefeated,
            pkDefender->GetOwner());
    }
    pkCombatResults->SetExperience(MEMBER_ATTACKER, iExperience);
    pkCombatResults->SetExperience(MEMBER_DEFENDER, 0);
    pkCombatResults->SetAttackerAdvances(false);
    pkCombatResults->SetDefenderRetaliates(false);
    auto& kAttackerPlayer = Context::Globals::GetPlayer(pkAttacker->GetOwner());
    auto& kDefenderPlayer = Context::Globals::GetPlayer(pkDefender->GetOwner());
    pkCombatResults->SetEra(MEMBER_ATTACKER, kAttackerPlayer.GetEra());
    pkCombatResults->SetEra(MEMBER_DEFENDER, kDefenderPlayer.GetEra());
    return true;
}

// Linux XP2 RVA 0x28d2a40
bool Manager::GenerateAirUnitVsUnitCombatResults(Results* pkCombatResults,
        bool bUseAverageDamage, bool bAbridgedResults) {
    auto* pkAttacker = pkCombatResults->GetUnit(MEMBER_ATTACKER);
    auto* pkDefender = pkCombatResults->GetUnit(MEMBER_DEFENDER);
    auto* pkInterceptor = pkCombatResults->GetUnit(MEMBER_INTERCEPTOR);
    auto* pkAntiAir = pkCombatResults->GetUnit(MEMBER_ANTI_AIR);
    auto* pkPlot = Context::Globals::GetMap()->GetPlot(pkCombatResults->GetLocation());
    const auto& definition = pkDefender->GetDefinition();
    const auto* promotionClass = definition ? definition->GetPromotionClass() : nullptr;
    bool bIgnoreDefenderEmbarked = promotionClass &&
        std::strcmp(promotionClass, "PROMOTION_CLASS_AIR_FIGHTER") == 0;
    FixedPoint xAttackerStrength(pkAttacker->GetCombat(true));
    FixedPoint xDefenderStrength(pkDefender->GetCombat(bIgnoreDefenderEmbarked));
    FixedPoint xAttackerStrengthModifier(0);
    FixedPoint xDefenseStrengthModifier(0);
    FixedPoint xDefenseAntiAir(pkDefender->GetAntiAirCombat());
    bool bDefenderCausesDamage = bIgnoreDefenderEmbarked;
    if (!bDefenderCausesDamage && xDefenseAntiAir > FixedPoint(0)) {
        xDefenderStrength = xDefenseAntiAir;
        bDefenderCausesDamage = true;
    }

    auto* pInstance = Context::Globals::GetGame();
    auto* gameEffects = pInstance->GetGameEffects();
    auto& combatProposals = gameEffects->GetCombatProposals();
    FixedPoint xDamagePenalty;
    FixedPoint xInterceptorDamagePenalty;
    int iTotalDamageToAttacker = 0;
    int iDamageToInterceptor = 0;
    if (pkInterceptor) {
        GameEffects::ProposedCombat combat(pkAttacker, pkInterceptor, pkPlot,
            CombatTypes::COMBAT_AIR);
        const auto handle = combatProposals.ProposeCombat(combat);
        FixedPoint xInterceptorStrength(pkInterceptor->GetCombat(false));
        FixedPoint xInterceptorStrengthModifier(0);
        if (bAbridgedResults) {
            xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(
                pkAttacker, pkCombatResults->GetLocation(), pkInterceptor, CombatTypes::COMBAT_AIR,
                handle, nullptr, true);
            xInterceptorStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(
                pkInterceptor, pkPlot, pkAttacker, CombatTypes::COMBAT_AIR, handle, nullptr,
                MEMBER_INTERCEPTOR);
        } else {
            xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(
                pkAttacker, pkCombatResults->GetLocation(), pkInterceptor, CombatTypes::COMBAT_AIR,
                handle, pkCombatResults, true);
            xInterceptorStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(
                pkInterceptor, pkPlot, pkAttacker, CombatTypes::COMBAT_AIR, handle,
                pkCombatResults, MEMBER_INTERCEPTOR);
        }
        int iDamageToAttackerFromInterceptor =
            Rules::Combat::Get().CalculateUnitVsUnitDamage(xAttackerStrength,
                xAttackerStrengthModifier, xInterceptorStrength, xInterceptorStrengthModifier,
                bUseAverageDamage);
        if (!bAbridgedResults) {
            int iPercentDamaged = (pkAttacker->GetDamage() + iDamageToAttackerFromInterceptor) * 100 /
                Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
            xInterceptorDamagePenalty = Rules::Combat::Get().GetStrengthReductionForDamage(
                iPercentDamaged,
                pkAttacker->GetCombatModifiers().GetStrengthReductionForDamageModifier(), -1,
                nullptr);
            auto szString = Localization::Lookup("LOC_COMBAT_PREVIEW_DAMAGE_FROM_INTERCEPTOR");
            szString << xInterceptorDamagePenalty.Round();
            pkCombatResults->AddPreviewText(MEMBER_ATTACKER, Member::INTERCEPTOR, szString);
        }
        iDamageToInterceptor = Rules::Combat::Get().CalculateUnitVsUnitDamage(
            xInterceptorStrength, xInterceptorStrengthModifier, xAttackerStrength,
            xAttackerStrengthModifier, bUseAverageDamage);
        iTotalDamageToAttacker += iDamageToAttackerFromInterceptor;
        pkCombatResults->SetDamageTo(MEMBER_INTERCEPTOR, iDamageToInterceptor);
        pkCombatResults->SetDamageFrom(MEMBER_INTERCEPTOR, iDamageToAttackerFromInterceptor);
        pkCombatResults->SetFinalDamageTo(MEMBER_INTERCEPTOR,
            pkInterceptor->GetDamage() + iDamageToInterceptor);
        pkCombatResults->SetCombatStrength(MEMBER_INTERCEPTOR, xInterceptorStrength.AsInt());
        pkCombatResults->SetStrengthModifier(MEMBER_INTERCEPTOR,
            xInterceptorStrengthModifier.Round());
        pkCombatResults->SetMaxHitPoints(MEMBER_INTERCEPTOR, pkInterceptor->GetMaxDamage());
        pkCombatResults->SetExperience(MEMBER_INTERCEPTOR,
            Rules::Combat::Get().CalculateExperienceEarned(false, pkAttacker, pkInterceptor,
                CombatTypes::COMBAT_AIR, CombatVersusTypes::COMBAT_UNIT_VS_UNIT, false,
                PlayerTypes::NO_PLAYER));
        combatProposals.ForgetCombat(handle);
    }

    if (pkAntiAir) {
        GameEffects::ProposedCombat combat(pkAttacker, pkAntiAir, pkPlot,
            CombatTypes::COMBAT_AIR);
        const auto handle = combatProposals.ProposeCombat(combat);
        FixedPoint xAntiAirStrength(pkAntiAir->GetAntiAirCombat());
        FixedPoint xAntiAirStrengthModifier(0);
        FixedPoint xDefenseAntiAirModifier(0);
        if (bAbridgedResults) {
            xAntiAirStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(
                pkAttacker, pkCombatResults->GetLocation(), pkAntiAir, CombatTypes::COMBAT_AIR,
                handle, nullptr, true);
            xAttackerStrengthModifier = xAntiAirStrengthModifier;
            xDefenseAntiAirModifier = Rules::Combat::Get().GetDefenseStrengthModifier(
                pkAntiAir, pkPlot, pkAttacker, CombatTypes::COMBAT_AIR, handle, nullptr,
                MEMBER_ANTI_AIR);
        } else {
            xAntiAirStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(
                pkAttacker, pkCombatResults->GetLocation(), pkAntiAir, CombatTypes::COMBAT_AIR,
                handle, pkCombatResults, true);
            xAttackerStrengthModifier = xAntiAirStrengthModifier;
            xDefenseAntiAirModifier = Rules::Combat::Get().GetDefenseStrengthModifier(
                pkAntiAir, pkPlot, pkAttacker, CombatTypes::COMBAT_AIR, handle,
                pkCombatResults, MEMBER_ANTI_AIR);
        }
        int iDamageToAttackerFromAA = Rules::Combat::Get().CalculateUnitVsUnitDamage(
            xAttackerStrength, xAttackerStrengthModifier, xAntiAirStrength,
            xDefenseAntiAirModifier, bUseAverageDamage);
        iTotalDamageToAttacker += iDamageToAttackerFromAA;
        if (!bAbridgedResults) {
            int iPercentDamaged = (pkAttacker->GetDamage() + iTotalDamageToAttacker) * 100 /
                Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
            xDamagePenalty = Rules::Combat::Get().GetStrengthReductionForDamage(
                iPercentDamaged,
                pkAttacker->GetCombatModifiers().GetStrengthReductionForDamageModifier(), -1,
                pkCombatResults);
            auto szString = Localization::Lookup("LOC_COMBAT_PREVIEW_DAMAGE_FROM_ANTI_AIR");
            szString << (xDamagePenalty - xInterceptorDamagePenalty).Round();
            pkCombatResults->AddPreviewText(MEMBER_ATTACKER, Member::ANTI_AIR, szString);
        }
        pkCombatResults->SetDamageFrom(MEMBER_ANTI_AIR, iDamageToAttackerFromAA);
        pkCombatResults->SetCombatStrength(MEMBER_ANTI_AIR, xAntiAirStrength.AsInt());
        pkCombatResults->SetStrengthModifier(MEMBER_ANTI_AIR,
            xAntiAirStrengthModifier.Round());
        if (pkAntiAir->GetCombat(false) > 0) {
            pkCombatResults->SetExperience(MEMBER_DEFENDER,
                Rules::Combat::Get().CalculateExperienceEarned(false, pkAttacker, pkAntiAir,
                    CombatTypes::COMBAT_AIR, CombatVersusTypes::COMBAT_UNIT_VS_UNIT, false,
                    PlayerTypes::NO_PLAYER));
        }
        combatProposals.ForgetCombat(handle);
    }

    CombatTypes eCombat = CombatTypes::COMBAT_AIR;
    if (pkDefender->GetDomain() != DomainTypes::DOMAIN_SEA) {
        int iRangedStrength = pkAttacker->GetRangedCombat();
        int iBombardStrength = pkAttacker->GetBombardCombat();
        if (iRangedStrength > iBombardStrength) {
            xAttackerStrength = iRangedStrength;
            eCombat = CombatTypes::COMBAT_RANGED;
        } else if (iBombardStrength > iRangedStrength) {
            xAttackerStrength = iBombardStrength;
            eCombat = CombatTypes::COMBAT_BOMBARD;
        }
    }
    GameEffects::ProposedCombat combat(pkAttacker, pkDefender, pkPlot, eCombat);
    const auto handle = combatProposals.ProposeCombat(combat);
    if (!pkAttacker->GetCombatModifiers().IsNoReductionForDamage() && iTotalDamageToAttacker > 0) {
        const int iPercentDamaged = (pkAttacker->GetDamage() + iTotalDamageToAttacker) * 100 /
            Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
        xAttackerStrengthModifier = xAttackerStrengthModifier -
            Rules::Combat::Get().GetStrengthReductionForDamage(
                iPercentDamaged,
                pkAttacker->GetCombatModifiers().GetStrengthReductionForDamageModifier(), -1,
                nullptr);
    }
    if (bAbridgedResults) {
        xAttackerStrengthModifier += Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, eCombat, handle, nullptr, true);
        xDefenseStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(pkDefender,
            pkPlot, pkAttacker, eCombat, handle, nullptr, MEMBER_DEFENDER);
    } else {
        xAttackerStrengthModifier += Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, eCombat, handle, pkCombatResults, true);
        xDefenseStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(pkDefender,
            pkPlot, pkAttacker, eCombat, handle, pkCombatResults, MEMBER_DEFENDER);
    }
    combatProposals.ForgetCombat(handle);

    int iDamageToDefender = Rules::Combat::Get().CalculateUnitVsUnitDamage(
        xDefenderStrength, xDefenseStrengthModifier, xAttackerStrength,
        xAttackerStrengthModifier, bUseAverageDamage);
    int iTotalDamageToDefender = pkDefender->GetDamage() + iDamageToDefender;
    if (bDefenderCausesDamage) {
        const int iDamageFromDefender = Rules::Combat::Get().CalculateUnitVsUnitDamage(
            xAttackerStrength, xAttackerStrengthModifier, xDefenderStrength,
            xDefenseStrengthModifier, bUseAverageDamage);
        iTotalDamageToAttacker += iDamageFromDefender;
        pkCombatResults->SetDamageFrom(MEMBER_DEFENDER, iDamageFromDefender);
    }
    pkCombatResults->SetType(eCombat);
    pkCombatResults->SetDamageTo(MEMBER_DEFENDER, iDamageToDefender);
    pkCombatResults->SetFinalDamageTo(MEMBER_DEFENDER, iTotalDamageToDefender);
    pkCombatResults->SetDamageTo(MEMBER_ATTACKER, iTotalDamageToAttacker);
    pkCombatResults->SetFinalDamageTo(MEMBER_ATTACKER,
        pkAttacker->GetDamage() + iTotalDamageToAttacker);
    pkCombatResults->SetCombatStrength(MEMBER_ATTACKER, xAttackerStrength.AsInt());
    pkCombatResults->SetCombatStrength(MEMBER_DEFENDER, xDefenderStrength.AsInt());
    pkCombatResults->SetStrengthModifier(MEMBER_ATTACKER, xAttackerStrengthModifier.Round());
    pkCombatResults->SetStrengthModifier(MEMBER_DEFENDER, xDefenseStrengthModifier.Round());
    pkCombatResults->SetMaxHitPoints(MEMBER_ATTACKER, pkAttacker->GetMaxDamage());
    pkCombatResults->SetMaxHitPoints(MEMBER_DEFENDER, pkDefender->GetMaxDamage());
    pkCombatResults->SetExperience(MEMBER_DEFENDER,
        Rules::Combat::Get().CalculateExperienceEarned(false, pkAttacker, pkDefender, eCombat,
            CombatVersusTypes::COMBAT_UNIT_VS_UNIT, false, PlayerTypes::NO_PLAYER));
    const bool bDefeated = iTotalDamageToDefender >=
        Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
    pkCombatResults->SetExperience(MEMBER_ATTACKER,
        Rules::Combat::Get().CalculateExperienceEarned(true, pkAttacker, pkDefender, eCombat,
            CombatVersusTypes::COMBAT_UNIT_VS_UNIT, bDefeated, PlayerTypes::NO_PLAYER));
    pkCombatResults->SetAttackerAdvances(false);
    pkCombatResults->SetDefenderRetaliates(eCombat == CombatTypes::COMBAT_AIR);
    return true;
}

// Linux XP2 RVA 0x28d20e0
bool Manager::GenerateAirUnitVsLocationCombatResults(Results* pkCombatResults,
        bool bUseAverageDamage, bool bAbridgedResults) {
    auto* pkAttacker = pkCombatResults->GetUnit(MEMBER_ATTACKER);
    auto* pkInterceptor = pkCombatResults->GetUnit(MEMBER_INTERCEPTOR);
    auto* pkAntiAir = pkCombatResults->GetUnit(MEMBER_ANTI_AIR);
    auto* pkPlot = Context::Globals::GetMap()->GetPlot(pkCombatResults->GetLocation());
    FixedPoint xAttackerStrength(pkAttacker->GetCombat(true));
    FixedPoint xAttackerStrengthModifier(0);
    FixedPoint xInterceptorStrength(0);
    FixedPoint xInterceptorStrengthModifier(0);
    int iDamageToAttacker = 0;
    int iTotalDamageToAttacker = 0;
    int iDamageToInterceptor = 0;
    auto* pInstance = Context::Globals::GetGame();
    auto* gameEffects = pInstance->GetGameEffects();
    auto& combatProposals = gameEffects->GetCombatProposals();
    FixedPoint xInterceptorDamagePenalty;

    if (pkInterceptor) {
        GameEffects::ProposedCombat combat(pkAttacker, pkInterceptor, pkPlot,
            CombatTypes::COMBAT_AIR);
        const auto handle = combatProposals.ProposeCombat(combat);
        xInterceptorStrength = pkInterceptor->GetCombat(false);
        if (bAbridgedResults) {
            xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(
                pkAttacker, pkCombatResults->GetLocation(), pkInterceptor, CombatTypes::COMBAT_AIR,
                handle, nullptr, true);
            xInterceptorStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(
                pkInterceptor, pkPlot, pkAttacker, CombatTypes::COMBAT_AIR, handle, nullptr,
                MEMBER_INTERCEPTOR);
        } else {
            xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(
                pkAttacker, pkCombatResults->GetLocation(), pkInterceptor, CombatTypes::COMBAT_AIR,
                handle, pkCombatResults, true);
            xInterceptorStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(
                pkInterceptor, pkPlot, pkAttacker, CombatTypes::COMBAT_AIR, handle,
                pkCombatResults, MEMBER_INTERCEPTOR);
        }
        iDamageToAttacker = Rules::Combat::Get().CalculateUnitVsUnitDamage(
            xAttackerStrength, xAttackerStrengthModifier, xInterceptorStrength,
            xInterceptorStrengthModifier, bUseAverageDamage);
        iDamageToInterceptor = Rules::Combat::Get().CalculateUnitVsUnitDamage(
            xInterceptorStrength, xInterceptorStrengthModifier, xAttackerStrength,
            xAttackerStrengthModifier, bUseAverageDamage);
        iTotalDamageToAttacker += iDamageToAttacker;
        int iTotalDamageToInterceptor = pkInterceptor->GetDamage() + iDamageToInterceptor;
        pkCombatResults->SetDamageTo(MEMBER_INTERCEPTOR, iDamageToInterceptor);
        pkCombatResults->SetDamageFrom(MEMBER_INTERCEPTOR, iDamageToAttacker);
        pkCombatResults->SetFinalDamageTo(MEMBER_INTERCEPTOR, iTotalDamageToInterceptor);
        pkCombatResults->SetCombatStrength(MEMBER_INTERCEPTOR, xInterceptorStrength.AsInt());
        pkCombatResults->SetStrengthModifier(MEMBER_INTERCEPTOR,
            xInterceptorStrengthModifier.Round());
        pkCombatResults->SetMaxHitPoints(MEMBER_INTERCEPTOR, pkInterceptor->GetMaxDamage());
        const bool bAttackerDefeated =
            pkCombatResults->GetFinalDamageTo(MEMBER_ATTACKER) >=
            Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
        pkCombatResults->SetExperience(MEMBER_ATTACKER,
            Rules::Combat::Get().CalculateExperienceEarned(true, pkAttacker, pkInterceptor,
                CombatTypes::COMBAT_AIR, CombatVersusTypes::COMBAT_UNIT_VS_UNIT,
                bAttackerDefeated, PlayerTypes::NO_PLAYER));
        const bool bInterceptorDefeated =
            pkCombatResults->GetFinalDamageTo(MEMBER_INTERCEPTOR) >=
            Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
        pkCombatResults->SetExperience(MEMBER_INTERCEPTOR,
            Rules::Combat::Get().CalculateExperienceEarned(false, pkAttacker, pkInterceptor,
                CombatTypes::COMBAT_AIR, CombatVersusTypes::COMBAT_UNIT_VS_UNIT,
                bInterceptorDefeated, PlayerTypes::NO_PLAYER));
        combatProposals.ForgetCombat(handle);
    }

    if (pkAntiAir) {
        GameEffects::ProposedCombat combat(pkAttacker, pkAntiAir, pkPlot,
            CombatTypes::COMBAT_AIR);
        const auto handle = combatProposals.ProposeCombat(combat);
        FixedPoint xAntiAirStrength(pkAntiAir->GetAntiAirCombat());
        FixedPoint xDefenseStrengthModifier(0);
        if (bAbridgedResults) {
            xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(
                pkAttacker, pkCombatResults->GetLocation(), pkAntiAir, CombatTypes::COMBAT_AIR,
                handle, nullptr, true);
            xDefenseStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(
                pkAntiAir, pkPlot, pkAttacker, CombatTypes::COMBAT_AIR, handle, nullptr,
                MEMBER_ANTI_AIR);
        } else {
            xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(
                pkAttacker, pkCombatResults->GetLocation(), pkAntiAir, CombatTypes::COMBAT_AIR,
                handle, pkCombatResults, true);
            xDefenseStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(
                pkAntiAir, pkPlot, pkAttacker, CombatTypes::COMBAT_AIR, handle,
                pkCombatResults, MEMBER_ANTI_AIR);
        }
        int iDamageToAttackerFromAA = Rules::Combat::Get().CalculateUnitVsUnitDamage(
            xAttackerStrength, xAttackerStrengthModifier, xAntiAirStrength,
            xDefenseStrengthModifier, bUseAverageDamage);
        iTotalDamageToAttacker += iDamageToAttackerFromAA;
        if (!bAbridgedResults) {
            int iPercentDamaged = (pkAttacker->GetDamage() + iTotalDamageToAttacker) * 100 /
                Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
            FixedPoint xDamagePenalty = Rules::Combat::Get().GetStrengthReductionForDamage(
                iPercentDamaged,
                pkAttacker->GetCombatModifiers().GetStrengthReductionForDamageModifier(), -1,
                nullptr);
            auto szString = Localization::Lookup("LOC_COMBAT_PREVIEW_DAMAGE_FROM_ANTI_AIR");
            szString << (xDamagePenalty - xInterceptorDamagePenalty).Round();
            pkCombatResults->AddPreviewText(MEMBER_ATTACKER, Member::ANTI_AIR, szString);
        }
        pkCombatResults->SetDamageFrom(MEMBER_ANTI_AIR, iDamageToAttackerFromAA);
        pkCombatResults->SetCombatStrength(MEMBER_ANTI_AIR, xAntiAirStrength.AsInt());
        pkCombatResults->SetStrengthModifier(MEMBER_ANTI_AIR, xAttackerStrengthModifier.Round());
        if (pkAntiAir->GetCombat(false) > 0) {
            pkCombatResults->SetExperience(MEMBER_DEFENDER,
                Rules::Combat::Get().CalculateExperienceEarned(false, pkAttacker, pkAntiAir,
                    CombatTypes::COMBAT_AIR, CombatVersusTypes::COMBAT_UNIT_VS_UNIT, false,
                    PlayerTypes::NO_PLAYER));
        }
        combatProposals.ForgetCombat(handle);
    }

    pkCombatResults->SetDamageTo(MEMBER_ATTACKER, iTotalDamageToAttacker);
    pkCombatResults->SetFinalDamageTo(MEMBER_ATTACKER,
        pkAttacker->GetDamage() + iTotalDamageToAttacker);
    pkCombatResults->SetCombatStrength(MEMBER_ATTACKER, xAttackerStrength.AsInt());
    pkCombatResults->SetStrengthModifier(MEMBER_ATTACKER, xAttackerStrengthModifier.Round());
    pkCombatResults->SetMaxHitPoints(MEMBER_ATTACKER, pkAttacker->GetMaxDamage());
    if (pkCombatResults->GetWMDType() != WMDTypes::NO_WMD) {
        Rules::Combat::Get().CanDeployWMD(pkAttacker, iTotalDamageToAttacker, pkCombatResults);
    } else if (Rules::Combat::Get().CanAirPillage(pkAttacker, iTotalDamageToAttacker,
            pkCombatResults->GetLocation())) {
        pkCombatResults->SetLocationIsPillaged(true);
    }
    return true;
}

// Linux XP2 RVA 0x28d56d0
bool Manager::TryForcedRetreat(Unit::Instance* pkAttacker, Unit::Instance* pkDefender,
        const Results& kResults, uint uiParentEventID) {
    if (!pkAttacker || !pkDefender) return false;
    auto* pkMap = Context::Globals::GetMap();
    if (!pkMap || !pkDefender->IsCombat()) return false;
    if (kResults.GetDamageTo(MEMBER_DEFENDER) <= kResults.GetDamageTo(MEMBER_ATTACKER))
        return false;

    const PlotCoord kOriginalDefenderLoc = pkDefender->GetLocation();
    const auto eAttackerDirection = pkMap->GetDirectionToPlot(kOriginalDefenderLoc,
        pkAttacker->GetLocation());
    const auto eRetreatDirection = Map::Hexspace::Direction::TurnAround(
        static_cast<int>(eAttackerDirection));
    auto* pkRetreatPlot = pkMap->GetAdjacentPlot(kOriginalDefenderLoc, eRetreatDirection);
    if (!pkRetreatPlot) return false;
    auto* pkDefenderFormation = pkDefender->EditFormation();
    if (!pkDefenderFormation) return false;
    PlotCoord pDestinationLoc;
    if (Formation::Movement::TestMoveTo(
            pkDefenderFormation, pkRetreatPlot, NO_OPTIONS) > 0) {
        pDestinationLoc = pkRetreatPlot->GetLocation();
    } else {
        const auto eRightRetreat = Map::Hexspace::Direction::TurnRight(
            static_cast<int>(eRetreatDirection));
        const auto eLeftRetreat = Map::Hexspace::Direction::TurnLeft(
            static_cast<int>(eRetreatDirection));
        pkRetreatPlot = pkMap->GetAdjacentPlot(kOriginalDefenderLoc, eRightRetreat);
        if (pkRetreatPlot && Formation::Movement::TestMoveTo(
                pkDefenderFormation, pkRetreatPlot,
                NO_OPTIONS) > 0) {
            pDestinationLoc = pkRetreatPlot->GetLocation();
        } else if (!pDestinationLoc.IsValid()) {
            pkRetreatPlot = pkMap->GetAdjacentPlot(kOriginalDefenderLoc, eLeftRetreat);
            if (pkRetreatPlot && Formation::Movement::TestMoveTo(
                    pkDefenderFormation, pkRetreatPlot,
                    NO_OPTIONS) > 0)
                pDestinationLoc = pkRetreatPlot->GetLocation();
        }
    }
    if (!pDestinationLoc.IsValid()) {
        const int pushbackStrMod = Context::Globals::GetParameters()->
            COMBAT_PUSHBACK_STRENGTH_MODIFIER();
        const FixedPoint xAttackerStr(kResults.GetCombatStrength(MEMBER_ATTACKER));
        const FixedPoint xAttackerStrMod(kResults.GetStrengthModifier(MEMBER_ATTACKER));
        const FixedPoint xDefenderStr(kResults.GetCombatStrength(MEMBER_DEFENDER));
        const FixedPoint xDefenderStrMod(kResults.GetStrengthModifier(MEMBER_DEFENDER));
        const FixedPoint xAdditionalAttackerModifier = xAttackerStrMod + FixedPoint(pushbackStrMod);
        const FixedPoint xAdditionalDamage(Rules::Combat::Get().CalculateUnitVsUnitDamage(
            xDefenderStr, xDefenderStrMod, xAttackerStr, xAdditionalAttackerModifier, false));
        const FixedPoint xModifiedDamage = xAdditionalDamage -
            FixedPoint(kResults.GetDamageTo(MEMBER_DEFENDER));
        Unit::Manager::Edit().ChangeDamage(pkDefender, xModifiedDamage.Round(),
            pkAttacker->GetOwner());
        return false;
    }

    Unit::Placement::Set(pkDefenderFormation, pDestinationLoc, 1, 0);
    Unit::Placement::CompleteMovement(pkDefenderFormation);
    auto* pkAttackerFormation = pkAttacker->EditFormation();
    Unit::Placement::Set(pkAttackerFormation, kOriginalDefenderLoc, 1, 0);
    if (pkAttackerFormation->CanCapture()) {
        const auto& plotUnits = pkMap->GetUnits().GetUnits(kOriginalDefenderLoc,
            pkAttackerFormation->GetLocationLayer());
        for (int i = static_cast<int>(plotUnits.size()) - 1; i >= 0; --i) {
            auto* plotUnit = Unit::CManager::EditUnit(plotUnits[static_cast<size_t>(i)]);
            if (!plotUnit || plotUnit->IsDelayedDeath() || plotUnit->IsCombat()) continue;
            const auto* definition = plotUnit->GetDefinition();
            if (definition->IsSpy()) continue;
            if (!Context::Globals::GetPlayer(pkAttackerFormation->GetOwner()).IsAtWarWith(
                    plotUnit->GetOwner())) continue;
            auto* capturingUnit = pkAttackerFormation->EditCombatUnit();
            if (!capturingUnit) continue;
            if (TryCaptureUnit(plotUnit, capturingUnit, plotUnit->GetLocation(), UnitTypes::NO_UNIT,
                    false, Player::CityID()) == CaptureResultTypes::CAPTURE_RESULT_FAILED) {
                Unit::Manager::Edit().Kill(plotUnit, true, pkAttackerFormation->GetOwner());
                Localization::String szSummary;
                Localization::String szMessage;
                szSummary = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DESTROYED_ENEMY");
                szSummary << Unit::CManager::GetTypeName(pkAttacker);
                szSummary << Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
                szSummary << Unit::CManager::GetTypeName(plotUnit);
                Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szSummary);

                szMessage = Localization::Lookup("LOC_NOTIFICATION_UNIT_DIED");
                szSummary = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_DEFENDING");
                szSummary << Unit::CManager::GetOwnerCivilizationAdjective(plotUnit);
                szSummary << Unit::CManager::GetTypeName(plotUnit);
                szSummary << Unit::CManager::GetOwnerCivilizationAdjective(capturingUnit);
                szSummary << Unit::CManager::GetTypeName(capturingUnit) << 0;
                Reporting::Notification::Send(plotUnit->GetOwner(),
                    Reporting::Notification::Type(0x3f11d594u), kOriginalDefenderLoc,
                    szMessage, szSummary);
                if (plotUnit->GetReligion().GetReligiousStrength() > 0) {
                    Context::Globals::EditPlayer(pkAttackerFormation->GetOwner()).EditReligion()
                        .ApplyReligiousCombatImpact(ReligionTypes::NO_RELIGION,
                            plotUnit->GetReligion().GetReligionType(),
                            pkAttackerFormation->GetLocation(), pkAttackerFormation->GetOwner(), true);
                }
            }
        }
    }
    Unit::Placement::CompleteMovement(pkAttackerFormation);
    return true;
}

// Linux XP2 RVA 0x28d8050
void Manager::AwardJointWarExperience(PlayerTypes eCombatant, PlayerTypes eOpponent,
        PlotCoord kLocation, int iExperience) {
    const auto* map = Context::Globals::GetMap();
    auto& combatant = Context::Globals::GetPlayer(eCombatant);
    int iJointExperienceRange = 0;
    auto aPlunderPartners = combatant.GetDiplomacy().GetJointWarExperiencePartners(
        eOpponent, iJointExperienceRange);
    for (PlayerTypes ePartner : aPlunderPartners) {
        if (ePartner == eCombatant) continue;
        auto& kPartner = Context::Globals::EditPlayer(ePartner);
        Unit::Instance* pkClosestUnit = nullptr;
        int iClosestUnitDistance = iJointExperienceRange + 1;
        for (auto iterator = kPartner.EditUnits().Begin();
             iterator != kPartner.EditUnits().End(); ++iterator) {
            if (!iterator->IsCombat()) continue;
            if (iterator->GetExperience().CanPromote()) continue;
            int iDistance = map->GetPlotDistance(iterator->GetLocation(), kLocation);
            if (iDistance >= iClosestUnitDistance) continue;
            iClosestUnitDistance = iDistance;
            pkClosestUnit = &*iterator;
        }
        if (!pkClosestUnit) continue;
        pkClosestUnit->EditExperience().ChangeExperience(iExperience);
        if (!Context::Globals::ObserverCanSeePlayer(eCombatant)) continue;
        Localization::String szMessage;
        if (pkClosestUnit->GetExperience().CanPromote()) {
            {
                const Localization::String szLookup =
                    Localization::Lookup("LOC_WORLD_UNIT_EXPERIENCE_INCREASE_LEVEL_FLOATER");
                szMessage = szLookup;
            }
            szMessage << iExperience;
        } else {
            {
                const Localization::String szLookup =
                    Localization::Lookup("LOC_WORLD_UNIT_EXPERIENCE_INCREASE_FLOATER");
                szMessage = szLookup;
            }
            szMessage << iExperience;
        }
        Reporting::Event::Send(Reporting::Event::Type(0x45b517d6u,
            static_cast<uint>(iExperience)), pkClosestUnit->GetComponentID(),
            pkClosestUnit->GetLocation(), szMessage);
    }
}

// Linux XP2 RVA 0x28d5eb0
void Manager::ApplyWarWeariness(const Results& kResults) {
    PlotCoord kCombatLocation = kResults.GetLocation();
    const auto eCombatType = kResults.GetType();
    if (eCombatType != CombatTypes::COMBAT_MELEE &&
        eCombatType != CombatTypes::COMBAT_RANGED &&
        eCombatType != CombatTypes::COMBAT_AIR &&
        eCombatType != CombatTypes::COMBAT_BOMBARD &&
        eCombatType != CombatTypes::COMBAT_ICBM)
        return;

    Unit::Instance* pkAttacker = nullptr;
    Unit::Instance* pkDefender = nullptr;
    PlayerTypes eAttackingPlayer = PlayerTypes::NO_PLAYER;
    PlayerTypes eDefendingPlayer = PlayerTypes::NO_PLAYER;
    if (eCombatType == CombatTypes::COMBAT_MELEE) {
        const auto eMeleeVersusType = kResults.GetVersusType();
        if (eMeleeVersusType == CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT) {
            pkAttacker = kResults.GetUnit(MEMBER_ATTACKER);
            eAttackingPlayer = pkAttacker->GetOwner();
            eDefendingPlayer = kResults.GetCombatMember(MEMBER_DEFENDER)->GetPlayer();
        } else if (eMeleeVersusType == CombatVersusTypes::COMBAT_DISTRICT_VS_UNIT) {
            pkDefender = kResults.GetUnit(MEMBER_DEFENDER);
            eAttackingPlayer = kResults.GetDistrict(MEMBER_ATTACKER)->GetOwner();
            eDefendingPlayer = pkDefender->GetOwner();
        } else if (eMeleeVersusType == CombatVersusTypes::COMBAT_UNIT_VS_UNIT) {
            pkAttacker = kResults.GetUnit(MEMBER_ATTACKER);
            pkDefender = kResults.GetUnit(MEMBER_DEFENDER);
            eAttackingPlayer = pkAttacker->GetOwner();
            eDefendingPlayer = pkDefender->GetOwner();
        } else {
            return;
        }
    } else {
        const auto eVersusType = kResults.GetVersusType();
        if (eVersusType == CombatVersusTypes::COMBAT_UNIT_VS_UNIT) {
            pkAttacker = kResults.GetUnit(MEMBER_ATTACKER);
            pkDefender = kResults.GetUnit(MEMBER_DEFENDER);
            eAttackingPlayer = pkAttacker->GetOwner();
            eDefendingPlayer = pkDefender->GetOwner();
        } else if (eVersusType == CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT) {
            pkAttacker = kResults.GetUnit(MEMBER_ATTACKER);
            eAttackingPlayer = pkAttacker->GetOwner();
            eDefendingPlayer = kResults.GetDistrict(MEMBER_DEFENDER)->GetOwner();
        } else if (eVersusType == CombatVersusTypes::COMBAT_DISTRICT_VS_UNIT) {
            pkDefender = kResults.GetUnit(MEMBER_DEFENDER);
            eAttackingPlayer = kResults.GetDistrict(MEMBER_ATTACKER)->GetOwner();
            eDefendingPlayer = pkDefender->GetOwner();
        } else if (eVersusType == CombatVersusTypes::COMBAT_UNIT_VS_LOCATION) {
            pkAttacker = kResults.GetUnit(MEMBER_ATTACKER);
            eAttackingPlayer = pkAttacker->GetOwner();
            eDefendingPlayer = Context::Globals::GetMap()->GetPlot(kCombatLocation)->GetOwner();
        } else if (eVersusType == CombatVersusTypes::COMBAT_DISTRICT_VS_LOCATION) {
            eAttackingPlayer = kResults.GetDistrict(MEMBER_ATTACKER)->GetOwner();
            eDefendingPlayer = Context::Globals::GetMap()->GetPlot(kCombatLocation)->GetOwner();
        } else {
            return;
        }
    }
    if (eAttackingPlayer == PlayerTypes::NO_PLAYER ||
        eDefendingPlayer == PlayerTypes::NO_PLAYER ||
        !Context::Globals::GetPlayer(eAttackingPlayer).IsMajor() ||
        !Context::Globals::GetPlayer(eDefendingPlayer).IsMajor())
        return;

    bool bDomestic;
    int iAttackerWeariness;
    if (pkAttacker && IsInAlliedLand(kCombatLocation, pkAttacker)) {
        iAttackerWeariness = Context::Globals::GetParameters()->
            WAR_WEARINESS_PER_COMBAT_IN_ALLIED_LANDS();
        bDomestic = true;
    } else {
        iAttackerWeariness = Context::Globals::GetParameters()->
            WAR_WEARINESS_PER_COMBAT_IN_FOREIGN_LANDS();
        bDomestic = false;
    }
    if (pkAttacker && pkAttacker->IsDead())
        iAttackerWeariness += Context::Globals::GetParameters()->WAR_WEARINESS_PER_UNIT_KILLED();
    if (kResults.GetWMDType() != WMDTypes::NO_WMD)
        iAttackerWeariness += Context::Globals::GetParameters()->WAR_WEARINESS_PER_WMD_LAUNCHED();

    auto& kDiplomacy = Context::Globals::EditPlayer(eAttackingPlayer).EditDiplomacy();
    const auto& kOpponentDiplomacy = Context::Globals::GetPlayer(eDefendingPlayer).GetDiplomacy();
    const auto warType = Game::DiplomaticRelations::Get().GetWarType(eAttackingPlayer,
        eDefendingPlayer);
    const int iModifiers = kDiplomacy.ComputeDOWWarmongerPoints(eDefendingPlayer, warType);
    auto eEra = Game::Eras::Get().GetCurrentEra();
    const Definition::EraReference kEraRef = Definitions::GetEraDefinitions().At(
        static_cast<uint>(eEra));
    int iEraWarmongerPoints = kEraRef->GetWarmongerPoints();
    const int iWarmongerBase = Context::Globals::GetParameters()->WAR_WEARINESS_WARMONGER_BASE();
    int iMultiplier = kDiplomacy.GetOverallWarWearinessMultiplier() +
        kOpponentDiplomacy.GetEnemyWarWearinessMultiplier();
    if (bDomestic) iMultiplier += kDiplomacy.GetDomesticWarWearinessMultiplier();
    if (iMultiplier >= -99) {
        const int iWarmonger = iWarmongerBase + iEraWarmongerPoints * iModifiers / 100;
        const int iWeariness = (iMultiplier + 100) * iWarmonger * iAttackerWeariness;
        if (iWeariness >= 10000)
            kDiplomacy.ChangeWarWearinessFrom(eDefendingPlayer, iWeariness / 10000, "Attacking");
    }

    int iDefenderWeariness;
    if (pkDefender && IsInAlliedLand(kCombatLocation, pkDefender)) {
        iDefenderWeariness = Context::Globals::GetParameters()->
            WAR_WEARINESS_PER_COMBAT_IN_ALLIED_LANDS();
        bDomestic = true;
    } else {
        iDefenderWeariness = Context::Globals::GetParameters()->
            WAR_WEARINESS_PER_COMBAT_IN_FOREIGN_LANDS();
        bDomestic = false;
    }
    if (pkDefender && pkDefender->IsDead())
        iDefenderWeariness += Context::Globals::GetParameters()->WAR_WEARINESS_PER_UNIT_KILLED();

    auto& kDefenderDiplomacy = Context::Globals::EditPlayer(eDefendingPlayer).EditDiplomacy();
    const auto& kAttackerDiplomacy = Context::Globals::GetPlayer(eAttackingPlayer).GetDiplomacy();
    const auto defenderWarType = Game::DiplomaticRelations::Get().GetWarType(eDefendingPlayer,
        eAttackingPlayer);
    const int iDefenderModifiers = kDefenderDiplomacy.ComputeDOWWarmongerPoints(
        eAttackingPlayer, defenderWarType);
    const int iDefenderWarmongerBase = Context::Globals::GetParameters()->
        WAR_WEARINESS_WARMONGER_BASE();
    int iDefenderMultiplier = kDefenderDiplomacy.GetOverallWarWearinessMultiplier() +
        kAttackerDiplomacy.GetEnemyWarWearinessMultiplier();
    if (bDomestic)
        iDefenderMultiplier += kDefenderDiplomacy.GetDomesticWarWearinessMultiplier();
    if (iDefenderMultiplier >= -99) {
        const int iWarmonger = iDefenderWarmongerBase - iDefenderModifiers;
        const int iWeariness = (iDefenderMultiplier + 100) * iWarmonger * iDefenderWeariness;
        if (iWeariness >= 10000)
            kDefenderDiplomacy.ChangeWarWearinessFrom(eAttackingPlayer, iWeariness / 10000,
                "Getting Attacked");
    }
}

// Linux XP2 RVA 0x28cd150
void Manager::AddSupportMembers(Results* pkCombatResults, uint uiOptions) {
    if (!pkCombatResults) return;
    auto type = pkCombatResults->GetType();
    if (type == CombatTypes::NO_COMBAT) type = GetCombatTypeFromMembers(*pkCombatResults);
    pkCombatResults->ClearSupportMembers();
    if (type != CombatTypes::COMBAT_AIR && type != CombatTypes::COMBAT_ICBM) return;
    auto* defender = pkCombatResults->GetUnit(MEMBER_DEFENDER);
    auto* district = pkCombatResults->GetDistrict(MEMBER_DEFENDER);
    auto* attacker = pkCombatResults->GetUnit(MEMBER_ATTACKER);
    if (defender && !district) {
        if (!attacker) return;
        PlotCoord location = pkCombatResults->GetLocation();
        if (!location.IsValid()) location = pkCombatResults->GetLocation(MEMBER_DEFENDER);
        if (!location.IsValid()) return;
        if (auto* interceptor = GetBestInterceptor(location, defender, PlayerTypes::NO_PLAYER,
                                                   attacker->GetOwner(), attacker, uiOptions))
            pkCombatResults->SetUnit(MEMBER_INTERCEPTOR, interceptor);
        if (auto* antiAir = GetBestAntiAir(location, defender, PlayerTypes::NO_PLAYER,
                                           attacker->GetOwner(), attacker, uiOptions))
            pkCombatResults->SetUnit(MEMBER_ANTI_AIR, antiAir);
    } else {
        if (!attacker) return;
        PlotCoord location = pkCombatResults->GetLocation();
        if (!location.IsValid()) location = pkCombatResults->GetLocation(MEMBER_DEFENDER);
        if (!location.IsValid()) return;
        if (type != CombatTypes::COMBAT_ICBM) {
            if (auto* interceptor = GetBestInterceptor(location, nullptr, PlayerTypes::NO_PLAYER,
                                                       attacker->GetOwner(), attacker, uiOptions)) {
                Unit::Operations::Manager::Edit().SetAutomateType(interceptor, UnitAutomateTypes::NO_AUTOMATE);
                pkCombatResults->SetUnit(MEMBER_INTERCEPTOR, interceptor);
            }
        }
        if (auto* antiAir = GetBestAntiAir(location, nullptr, PlayerTypes::NO_PLAYER,
                                           attacker->GetOwner(), attacker, uiOptions))
            pkCombatResults->SetUnit(MEMBER_ANTI_AIR, antiAir);
    }
}

// Linux XP2 RVA 0x28ce400
bool Manager::WMDStrikeInto(Unit::Instance* pkAttacker, const PlotCoord& kLocation, WMDTypes eWMD) {
    bool bResult = false;
    bool bDoCombat = false;
    Results kCombatResults;
    kCombatResults.SetLocation(kLocation);
    kCombatResults.SetUnit(MEMBER_ATTACKER, pkAttacker);
    kCombatResults.SetWMDType(eWMD);
    if (pkAttacker->GetDomain() == DomainTypes::DOMAIN_AIR)
        kCombatResults.SetType(CombatTypes::COMBAT_AIR);
    else
        kCombatResults.SetType(CombatTypes::COMBAT_ICBM);
    AddSupportMembers(&kCombatResults, NO_OPTIONS);

    auto* pkInterceptor = kCombatResults.GetUnit(MEMBER_INTERCEPTOR);
    if (pkInterceptor)
        Unit::Operations::Manager::Edit().SetAutomateType(pkInterceptor, UnitAutomateTypes::NO_AUTOMATE);

    if (GenerateCombatResults(&kCombatResults, false, true))
        bDoCombat = true;
    if (bDoCombat) {
        ResolveCombat(kCombatResults);
        bResult = true;
    }
    return bResult;
}

// Linux XP2 RVA 0x28ce4f0
bool Manager::WMDStrikeInto(District::Instance* pkDistrict, const PlotCoord& kSourceLocation,
        const PlotCoord& kTargetLocation, WMDTypes eWMD) {
    Results results;
    results.SetLocation(kTargetLocation);
    results.SetAltSourceLocation(kSourceLocation);
    results.SetDistrict(MEMBER_ATTACKER, pkDistrict);
    results.SetWMDType(eWMD);
    results.SetType(CombatTypes::COMBAT_ICBM);
    if (auto* antiAir = GetBestAntiAir(kTargetLocation, nullptr, PlayerTypes::NO_PLAYER,
                                       pkDistrict->GetOwner(), pkDistrict, NO_OPTIONS))
        results.SetUnit(MEMBER_ANTI_AIR, antiAir);
    if (!GenerateCombatResults(&results, false, true)) return false;
    ResolveCombat(results);
    return true;
}

// Linux XP2 RVA 0x28ccc20
bool Manager::TestPriorityTargetAttackInto(const Unit::Instance* pkAttacker, const PlotCoord& kLocation) {
    if (pkAttacker->GetAttacksRemaining() <= 0) return false;
    auto* district = GetEnemyDistrict(kLocation, pkAttacker->GetOwner());
    if (district && district->IsDefensible()) return false;
    const uint options = (!Rules::Combat::Get().CanAttackDomain(pkAttacker, DomainTypes::DOMAIN_AIR, 0) << 4) |
                         MUST_BE_AT_WAR | CAN_BE_NON_COMBAT | BYPASS_COMBAT_UNIT;
    auto* defender = GetBestDefender(kLocation, PlayerTypes::NO_PLAYER, pkAttacker->GetOwner(), pkAttacker, options);
    if (!defender || defender->IsCombat()) return false;
    return Rules::Combat::Get().CanAttackTarget(pkAttacker, defender, GetCombatType(pkAttacker, defender));
}

// Linux XP2 RVA 0x28cc330
bool Manager::TestAttackInto(const Unit::Instance* pkAttacker, const PlotCoord& kLocation) {
    if (pkAttacker->GetAttacksRemaining() <= 0 || !pkAttacker->CanAttack()) return false;
    if (Unit::Placement::IsValidLocation(pkAttacker->GetFormation(), kLocation, 1 /* VALIDATE_ALLOW_ATTACK */,
                                         nullptr, INT_MAX, {}) != 1 /* VALID_LOCATION */)
        return false;
    if (pkAttacker->GetReligion().GetReligiousStrength() > 0) {
        if (auto* religious = GetBestReligiousDefender(kLocation, PlayerTypes::NO_PLAYER, pkAttacker->GetOwner(),
                                                      pkAttacker, CAN_BE_NON_COMBAT))
            return Rules::Combat::Get().CanAttackTarget(pkAttacker, religious, CombatTypes::COMBAT_RELIGIOUS);
    }
    auto* district = GetEnemyDistrict(kLocation, pkAttacker->GetOwner());
    if (district && district->IsDefensible())
        return Rules::Combat::Get().CanAttackTarget(pkAttacker, district, CombatTypes::COMBAT_MELEE);
    const uint options = (!Rules::Combat::Get().CanAttackDomain(pkAttacker, DomainTypes::DOMAIN_AIR, 0) << 4) |
                         MUST_BE_AT_WAR | CAN_BE_NON_COMBAT;
    auto* defender = GetBestDefender(kLocation, PlayerTypes::NO_PLAYER, pkAttacker->GetOwner(), pkAttacker, options);
    return defender && Rules::Combat::Get().CanAttackTarget(pkAttacker, defender, CombatTypes::COMBAT_MELEE);
}

// Linux XP2 RVA 0x28ccde0
bool Manager::TestRangedAttackInto(const Unit::Instance* pkAttacker, const PlotCoord& kLocation) {
    if (pkAttacker->GetAttacksRemaining() <= 0) return false;
    auto type = CombatTypes::NO_COMBAT;
    if (pkAttacker->GetRangedCombat() > pkAttacker->GetBombardCombat()) type = CombatTypes::COMBAT_RANGED;
    else if (pkAttacker->GetBombardCombat() > pkAttacker->GetRangedCombat()) type = CombatTypes::COMBAT_BOMBARD;
    auto* district = GetEnemyDistrict(kLocation, pkAttacker->GetOwner());
    if (district && district->IsDefensible()) {
        if (type == CombatTypes::NO_COMBAT) type = GetCombatType(pkAttacker, district);
        return Rules::Combat::Get().CanAttackTarget(pkAttacker, district, type);
    }
    const uint options = (!Rules::Combat::Get().CanAttackDomain(pkAttacker, DomainTypes::DOMAIN_AIR, 0) << 4) |
                         MUST_BE_AT_WAR;
    auto* defender = GetBestDefender(kLocation, PlayerTypes::NO_PLAYER, pkAttacker->GetOwner(), pkAttacker, options);
    if (!defender) return false;
    if (type == CombatTypes::NO_COMBAT) type = GetCombatType(pkAttacker, defender);
    return Rules::Combat::Get().CanAttackTarget(pkAttacker, defender, type);
}

// Linux XP2 RVA 0x28ce260
bool Manager::TestAirAttackInto(const Unit::Instance* pkAttacker, const PlotCoord& kLocation) {
    if (pkAttacker->GetAttacksRemaining() <= 0) return false;
    const auto& diplomacy = Context::Globals::GetPlayer(pkAttacker->GetOwner()).GetDiplomacy();
    auto* district = GetEnemyDefensibleDistrict(kLocation, pkAttacker->GetOwner());
    if (district && district->IsComplete() && !diplomacy.AreTeamsFriendly(district->GetOwner()) &&
        Rules::Combat::Get().CanAttackTarget(pkAttacker, district, GetCombatType(pkAttacker, district)))
        return true;
    auto* defender = GetBestDefender(kLocation, PlayerTypes::NO_PLAYER, pkAttacker->GetOwner(),
                                     pkAttacker, CAN_BE_NON_COMBAT);
    if (!defender) return Rules::Combat::Get().CanAirPillage(pkAttacker, 0, kLocation);
    if (diplomacy.AreTeamsFriendly(defender->GetOwner())) return false;
    return Rules::Combat::Get().CanAttackTarget(pkAttacker, defender, GetCombatType(pkAttacker, defender));
}

// Linux XP2 RVA 0x28ccaf0
bool Manager::PriorityTargetAttackInto(Unit::Instance* pkAttacker, const PlotCoord& kLocation) {
    Results results;
    const auto type = pkAttacker->GetBombardCombat() > pkAttacker->GetRangedCombat()
        ? CombatTypes::COMBAT_BOMBARD : CombatTypes::COMBAT_RANGED;
    const uint options = (!Rules::Combat::Get().CanAttackDomain(pkAttacker, DomainTypes::DOMAIN_AIR, 0) << 4) |
                         MUST_BE_AT_WAR | CAN_BE_NON_COMBAT | BYPASS_COMBAT_UNIT;
    auto* defender = GetBestDefender(kLocation, PlayerTypes::NO_PLAYER, pkAttacker->GetOwner(), pkAttacker, options);
    if (!defender || !GenerateCombatResults(type, pkAttacker, defender, &results, NO_OPTIONS)) return false;
    Unit::Operations::Manager::Edit().SetAutomateType(defender, UnitAutomateTypes::NO_AUTOMATE);
    pkAttacker->SetFortifyTurns(0);
    Unit::Operations::Manager::Edit().SetAutomateType(pkAttacker, UnitAutomateTypes::NO_AUTOMATE);
    Unit::Placement::CompleteMovement(pkAttacker);
    ResolveCombat(results);
    return true;
}

// Linux XP2 RVA 0x28cc5a0
bool Manager::RangedAttackInto(Unit::Instance* pkAttacker, const PlotCoord& kLocation) {
    Results results;
    const auto type = pkAttacker->GetBombardCombat() > pkAttacker->GetRangedCombat()
        ? CombatTypes::COMBAT_BOMBARD : CombatTypes::COMBAT_RANGED;
    if (auto* district = GetEnemyDefensibleDistrict(kLocation, pkAttacker->GetOwner())) {
        if (!GenerateCombatResults(type, pkAttacker, district, &results, NO_OPTIONS)) return false;
    } else {
        const uint options = (!Rules::Combat::Get().CanAttackDomain(pkAttacker, DomainTypes::DOMAIN_AIR, 0) << 4) |
                         MUST_BE_AT_WAR;
        auto* defender = GetBestDefender(kLocation, PlayerTypes::NO_PLAYER, pkAttacker->GetOwner(), pkAttacker,
        options);
        if (!defender || !GenerateCombatResults(type, pkAttacker, defender, &results, NO_OPTIONS)) return false;
        Unit::Operations::Manager::Edit().SetAutomateType(defender, UnitAutomateTypes::NO_AUTOMATE);
    }
    pkAttacker->SetFortifyTurns(0);
    pkAttacker->SetForfeitHiddenVisibility();
    Unit::Operations::Manager::Edit().SetAutomateType(pkAttacker, UnitAutomateTypes::NO_AUTOMATE);
    Unit::Placement::CompleteMovement(pkAttacker);
    ResolveCombat(results);
    return true;
}

// Linux XP2 RVA 0x28cdcb0
bool Manager::AirAttackInto(Unit::Instance* pkAttacker, const PlotCoord& kLocation) {
    bool pillage = false;
    Results results;
    auto* combatResults = &results;
    combatResults->SetLocation(kLocation);
    combatResults->SetUnit(MEMBER_ATTACKER, pkAttacker);
    combatResults->SetType(CombatTypes::COMBAT_AIR);
    auto* district = GetEnemyDistrict(kLocation, pkAttacker->GetOwner());
    if (district && district->IsDefensible()) {
        combatResults->SetDistrict(MEMBER_DEFENDER, district);
        AddSupportMembers(combatResults, NO_OPTIONS);
        if (auto* interceptor = combatResults->GetUnit(MEMBER_INTERCEPTOR))
            Unit::Operations::Manager::Edit().SetAutomateType(interceptor, UnitAutomateTypes::NO_AUTOMATE);
    } else {
        const bool isBomber = pkAttacker->GetBombardCombat() > pkAttacker->GetRangedCombat();
        const uint options = (!Rules::Combat::Get().CanAttackDomain(pkAttacker, DomainTypes::DOMAIN_AIR, 0) << 4) |
                             MUST_BE_AT_WAR | CAN_BE_NON_COMBAT;
        auto* defender = GetBestDefender(kLocation, PlayerTypes::NO_PLAYER, pkAttacker->GetOwner(),
                                             pkAttacker, options);
        if (defender) {
            Unit::Operations::Manager::Edit().SetAutomateType(defender, UnitAutomateTypes::NO_AUTOMATE);
            combatResults->SetUnit(MEMBER_DEFENDER, defender);
        } else if (isBomber) {
            if (district) {
                pillage = true;
            } else {
                const auto* plot = Context::Globals::GetMap()->GetPlot(kLocation);
                pillage = plot->GetImprovementType() != ImprovementTypes::NO_IMPROVEMENT && !plot->IsImprovementPillaged();
            }
        }
        AddSupportMembers(combatResults, NO_OPTIONS);
        if (auto* interceptor = combatResults->GetUnit(MEMBER_INTERCEPTOR))
            Unit::Operations::Manager::Edit().SetAutomateType(interceptor, UnitAutomateTypes::NO_AUTOMATE);
    }
    if (!GenerateCombatResults(combatResults, false, true) && !pillage) return false;
    ResolveCombat(*combatResults);
    return true;
}

// Linux XP2 RVA 0x28cedd0
bool Manager::IsEnemy(PlayerTypes ePlayer1, PlayerTypes ePlayer2) {
    return Context::Globals::GetPlayer(ePlayer1).IsAtWarWith(ePlayer2);
}

// Linux XP2 RVA 0x28cf040
bool Manager::IsEnemyCity(const PlotCoord& kLocation, PlayerTypes ePlayer) {
    const auto city = Context::Globals::GetMap()->GetCities().GetCity(kLocation);
    return city.IsValid() && IsEnemy(city.GetOwner(), ePlayer);
}

// Linux XP2 RVA 0x28cc4c0
District::Instance* Manager::GetEnemyDistrict(const PlotCoord& kLocation, PlayerTypes ePlayer) {
    if (!kLocation.IsValid()) return nullptr;
    const auto id = Context::Globals::GetMap()->GetCities().GetCityAttributes(kLocation).GetDistrict();
    if (!id.IsValid() || !IsEnemy(id.GetOwner(), ePlayer)) return nullptr;
    return City::CManager::EditDistrict(id);
}

// Linux XP2 RVA 0x28cf0e0
District::Instance* Manager::GetDefensibleDistrict(const PlotCoord& kLocation) {
    if (!kLocation.IsValid()) return nullptr;
    const auto id = Context::Globals::GetMap()->GetCities().GetCityAttributes(kLocation).GetDistrict();
    if (!id.IsValid()) return nullptr;
    auto* district = City::CManager::EditDistrict(id);
    if (district) {
        if (district->IsDefensible()) return district;
    }
    return nullptr;
}

// Linux XP2 RVA 0x28c9da0
District::Instance* Manager::GetEnemyDefensibleDistrict(const PlotCoord& kLocation, PlayerTypes ePlayer) {
    auto* district = GetEnemyDistrict(kLocation, ePlayer);
    if (district) {
        if (district->IsDefensible()) return district;
    }
    return nullptr;
}

// Linux XP2 RVA 0x28cf0a0
bool Manager::IsEnemyDefensibleDistrict(const PlotCoord& kLocation, PlayerTypes ePlayer) {
    if (!kLocation.IsValid() || ePlayer == PlayerTypes::NO_PLAYER) return false;
    const auto* district = GetEnemyDistrict(kLocation, ePlayer);
    return district && district->IsDefensible();
}

// Linux XP2 RVA 0x28df930
void Manager::KillCaptureGarrisonUnits(District::Instance* pkDistrict, PlayerTypes eCapturingPlayer,
        Unit::Instance* pkCapturingUnit, bool bIsCityCapture) {
    KillCaptureGarrisonUnits(pkDistrict, eCapturingPlayer, pkCapturingUnit, 0, bIsCityCapture);
    KillCaptureGarrisonUnits(pkDistrict, eCapturingPlayer, pkCapturingUnit, 3, bIsCityCapture);
    KillCaptureGarrisonUnits(pkDistrict, eCapturingPlayer, pkCapturingUnit, 1, bIsCityCapture);
}

// Linux XP2 RVA 0x28dfc30
void Manager::KillCaptureGarrisonUnits(District::Instance* pkDistrict, PlayerTypes eCapturingPlayer,
        Unit::Instance* pkCapturingUnit, uint uiLayerID, bool bIsCityCapture) {
    const PlayerTypes eDistrictOwner = pkDistrict->GetOwner();
    Player::CityID kOfflimitsCity;
    if (bIsCityCapture) {
        kOfflimitsCity.SetOwner(pkDistrict->GetOwner());
        kOfflimitsCity.SetID(pkDistrict->GetCityID());
    }

    const Map::ComponentIDFixedVector plotUnits(Map::GetInstance().GetUnits().GetUnits(
        pkDistrict->GetLocation(), uiLayerID));
    for (int i = static_cast<int>(plotUnits.size()) - 1; i >= 0; --i) {
        auto& player = Context::Globals::GetPlayer(
            plotUnits[static_cast<uint>(i)].GetOwner());
        auto* unit = player.GetUnits().Find(plotUnits[static_cast<uint>(i)].GetID());
        if (!unit || unit->GetOwner() != eDistrictOwner) continue;
        if (TryCaptureUnit(unit, pkCapturingUnit, unit->GetLocation(), UnitTypes::NO_UNIT,
                false, kOfflimitsCity) != CaptureResultTypes::CAPTURE_RESULT_FAILED)
            continue;

        Unit::Manager::Edit().Kill(unit, true, PlayerTypes::NO_PLAYER);
        Localization::String szDeathReport;
        const Localization::String szLocalizedDeath =
            Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_DEFENDING");
        szDeathReport = szLocalizedDeath;
        szDeathReport << Unit::CManager::GetOwnerCivilizationAdjective(unit);
        szDeathReport << Unit::CManager::GetTypeName(unit);
        szDeathReport << Unit::CManager::GetOwnerCivilizationAdjective(pkCapturingUnit);
        szDeathReport << Unit::CManager::GetTypeName(pkCapturingUnit);
        szDeathReport << 0;
        SendUnitDeathNotification(unit, pkCapturingUnit, unit->GetLocation(), szDeathReport);

        if (unit->GetReligion().GetReligiousStrength() > 0) {
            Context::Globals::GetPlayer(eCapturingPlayer).EditReligion().ApplyReligiousCombatImpact(
                ReligionTypes::NO_RELIGION, unit->GetReligion().GetReligionType(),
                pkDistrict->GetLocation(), eCapturingPlayer, true);
        }
    }
}

// Linux XP2 RVA 0x28dff70
bool Manager::IsInAlliedLand(PlotCoord kLocation, const Unit::Instance* pkUnit) {
    if (pkUnit) {
        const auto owner = Context::Globals::GetMap()->GetPlot(kLocation)->GetOwner();
        if (owner == pkUnit->GetOwner()) return true;
        if (owner != PlayerTypes::NO_PLAYER &&
            Context::Globals::GetPlayer(pkUnit->GetOwner()).GetDiplomacy().HasAllied(owner))
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x28df180
PlunderTypes Manager::GetPlunderType(const Unit::Instance* pkUnit, const PlotCoord& kLocation) {
    const auto* plot = Context::Globals::GetMap()->GetPlot(kLocation);
    const auto district = plot->GetCityAttributes().GetDistrictType();
    const auto improvement = plot->GetImprovementType();
    if (district != DistrictTypes::NO_DISTRICT) {
        if (const auto* def = Definitions::GetDistrictDefinitions().At(static_cast<uint>(district)))
            return Definition::Utility::NameToPlunderType(def->GetPlunderTypeHash());
    } else if (const auto* def = Definitions::GetImprovementDefinitions().At(static_cast<uint>(improvement))) {
        return Definition::Utility::NameToPlunderType(def->GetPlunderTypeHash());
    }
    return PlunderTypes::NO_PLUNDER;
}

// Linux XP2 RVA 0x28df980
void Manager::RemoveDefensiveBuildings(District::Instance* pkDistrict) {
    const auto* district = Definitions::GetDistrictDefinitions().At(static_cast<uint>(pkDistrict->GetType()));
    if (!district->IsCaptureRemovesCityDefenses()) return;
    auto* city = pkDistrict->EditCity();
    const auto& buildings = Definitions::GetBuildingDefinitions();
    for (auto it = buildings.begin(); it != buildings.end(); ++it) {
        const auto building = static_cast<BuildingTypes>((*it)->GetCollectionIndex());
        if (!city->GetBuildings().HasBuilding(building)) continue;
        const auto outerDefense = (*it)->GetOuterDefenseHitPoints();
        if (!outerDefense.IsValid()) continue;
        auto outerDefenseValue = (*it)->GetOuterDefenseHitPoints();
        if (outerDefenseValue.Get() <= 0) continue;
        city->EditBuildings().RemoveBuilding(building);
    }
}

// Linux XP2 RVA 0x28dfaa0
void Manager::DestroyBuildingsOnCapture(District::Instance* pkDistrict) {
    const auto* district = Definitions::GetDistrictDefinitions().At(static_cast<uint>(pkDistrict->GetType()));
    const auto& buildingDefinitions = Definitions::GetBuildingDefinitions();
    if (!district->IsCaptureRemovesBuildings()) return;
    auto* city = pkDistrict->EditCity();
    ::Types::Vector<BuildingTypes, ::Types::LinearAlloc::Default<1, 0>> buildingsAtLocation;
    city->GetBuildings().GetBuildingsAtLocation(pkDistrict->GetPlot()->GetIndex(), buildingsAtLocation);
    auto it = buildingsAtLocation.begin();
    auto end = buildingsAtLocation.end();
    for (; it != end; ++it) {
        const auto building = *it;
        if (buildingDefinitions.At(static_cast<uint>(building))->IsCapital()) {
            city->EditBuildings().RemoveBuilding(building);
            continue;
        }
        if (buildingDefinitions.At(static_cast<uint>(building))->IsIsWonder()) continue;
        const auto* buildingXP2 = Definitions::GetBuilding_XP2Definitions().Find(
            buildingDefinitions.At(static_cast<uint>(building))->GetBuildingTypeHash());
        if (buildingXP2 && !buildingXP2->IsPillage()) continue;
        city->EditBuildings().SetPillaged(building, true, false, PlayerTypes::NO_PLAYER);
    }
}

// Linux XP2 RVA 0x28df520
void Manager::ExecutePostPillageEffects(Unit::Instance* pkPillagingUnit,
        const PlotCoord& kPillageLocation) {
    if (!pkPillagingUnit || !kPillageLocation.IsValid() ||
        pkPillagingUnit->GetOwner() == PlayerTypes::NO_PLAYER)
        return;

    const Player::Instance& kPlayer = Context::Globals::GetPlayer(pkPillagingUnit->GetOwner());
    const Player::CulturalIdentity& kIdentity = kPlayer.GetCulturalIdentity();
    (void)kIdentity;
    const Map::Plot::Instance* pkPlot =
        Context::Globals::GetMap()->GetPlot(kPillageLocation);
    City::Instance* pkCity = City::CManager::EditCity(
        pkPlot->GetCityAttributes().GetOwningCity());
    if (!pkCity) return;

    int iLoyaltyChange = 0;
    if (pkCity->GetOwner() == pkPillagingUnit->GetOwner()) {
        iLoyaltyChange = kPlayer.GetCulturalIdentity().GetPostPillageLocalLoyalty();
    } else if (kPlayer.GetDiplomacy().IsAtWarWith(pkCity->GetOwner())) {
        iLoyaltyChange = kPlayer.GetCulturalIdentity().GetPostPillageForeignLoyalty();
    }

    if (iLoyaltyChange != 0) {
        pkCity->EditCulturalIdentity().ChangeLoyalty(FixedPointT<8u>(iLoyaltyChange));
        if (Context::Globals::GetLocalPlayerVisibility().IsVisible(kPillageLocation)) {
            Localization::String szString;
            if (iLoyaltyChange > 0) {
                {
                    const Localization::String szLookup =
                        Localization::Lookup("LOC_POST_COMBAT_LOYALTY_PLUS");
                    szString = szLookup;
                }
                szString << iLoyaltyChange;
            } else {
                {
                    const Localization::String szLookup =
                        Localization::Lookup("LOC_POST_COMBAT_LOYALTY_MINUS");
                    szString = szLookup;
                }
                szString << iLoyaltyChange;
            }
            Reporting::Event::Send(Reporting::Event::Type(0x45b517d6u),
                pkPillagingUnit->GetComponentID(), pkCity->GetLocation(), szString);
        }
    }

    if (!kPlayer.GetDiplomacy().IsAtWarWith(pkCity->GetOwner())) return;
    const Data::TypedVariant* pkHealAmount =
        pkPillagingUnit->EditDynamicProperties().FindVariant(0x2c0247e5u);
    if (!pkHealAmount) return;
    const int iHealAmount = static_cast<int>(*pkHealAmount);
    if (iHealAmount == 0) return;

    const int iPreHealDamage = pkPillagingUnit->GetDamage();
    pkPillagingUnit->ChangeDamage(-iHealAmount);
    const int iDamageHealed = iPreHealDamage - pkPillagingUnit->GetDamage();
    Context::Globals::GetGame()->GetSignals().UnitHealed.Dispatch(
        pkPillagingUnit, iHealAmount, iDamageHealed);
}

// Linux XP2 RVA 0x28de530
void Manager::AwardPlunder(Unit::Instance* pkUnit, const PlotCoord& kLocation) {
    const Map::Instance* pkMap = Context::Globals::GetMap();
    const Map::Plot::Instance* pkPlot = pkMap->GetPlot(kLocation);
    const DistrictTypes eDistrict = pkPlot->GetCityAttributes().GetDistrictType();
    const ImprovementTypes eImprovement = pkPlot->GetImprovementType();
    const bool bIsDistrict = eDistrict != DistrictTypes::NO_DISTRICT;
    Player::Instance& kPlayer = Context::Globals::GetPlayer(pkUnit->GetOwner());
    const Events::EventTypes eEventType = bIsDistrict
        ? static_cast<Events::EventTypes>(0x6d7163b0u)
        : static_cast<Events::EventTypes>(0x30ae2a3du);
    const PlunderTypes eBasePlunderType = GetPlunderType(pkUnit, kLocation);

    for (int i = 0; i < static_cast<int>(PlunderTypes::NUM_PLUNDER_TYPES); ++i) {
        Localization::String szString;
        Localization::String szFloaterString;
        const PlunderTypes ePlunderType = static_cast<PlunderTypes>(i);
        int iPlunderAmount = 0;
        if (eBasePlunderType == ePlunderType) {
            if (ePlunderType == PlunderTypes::PLUNDER_HEAL)
                iPlunderAmount = GetPlunderAmount(pkUnit, pkPlot->GetLocation(), false);
            else
                iPlunderAmount = GetPlunderAmount(pkUnit, pkPlot->GetLocation(), true);
        }

        int iJointPlunderMultiplier = 0;
        auto aPlunderPartners = kPlayer.GetDiplomacy().GetJointWarPlunderPartners(
            pkPlot->GetOwner(), iJointPlunderMultiplier);
        int iAdditionalPlunderAmount;
        if (ePlunderType == PlunderTypes::PLUNDER_HEAL)
            iAdditionalPlunderAmount = GetAdditionalPlunderAmounts(pkUnit, pkPlot->GetLocation(),
                false, ePlunderType);
        else
            iAdditionalPlunderAmount = GetAdditionalPlunderAmounts(pkUnit, pkPlot->GetLocation(),
                true, ePlunderType);
        iPlunderAmount += iAdditionalPlunderAmount;
        if (iPlunderAmount <= 0) continue;

        switch (ePlunderType) {
        case PlunderTypes::PLUNDER_HEAL: {
            const int iHealingAmount = GetPlunderAmount(pkUnit, kLocation, false);
            pkUnit->ChangeDamage(-iHealingAmount);
            {
                const Localization::String szLookup =
                    Localization::Lookup("LOC_PLUNDER_UNIT_HEALED");
                szString = szLookup;
            }
            szString << Unit::CManager::GetTypeName(pkUnit);
            break;
        }
        case PlunderTypes::PLUNDER_SCIENCE:
            kPlayer.EditTechs().ChangeCurrentResearchProgress(FixedPoint(iPlunderAmount));
            for (const PlayerTypes ePartner : aPlunderPartners) {
                if (ePartner != pkUnit->GetOwner())
                    Context::Globals::EditPlayer(ePartner).EditTechs()
                        .ChangeCurrentResearchProgress(FixedPoint(
                            iPlunderAmount * iJointPlunderMultiplier / 100));
            }
            {
                const Localization::String szLookup = Localization::Lookup("LOC_PLUNDER_SCIENCE");
                szString = szLookup;
            }
            szString << iPlunderAmount;
            {
                const Localization::String szLookup = Localization::Lookup("LOC_KILL_SCIENCE");
                szFloaterString = szLookup;
            }
            szFloaterString << iPlunderAmount;
            break;
        case PlunderTypes::PLUNDER_GOLD:
            kPlayer.EditTreasury().ChangeGoldBalance(FixedPoint(iPlunderAmount));
            for (const PlayerTypes ePartner : aPlunderPartners) {
                if (ePartner != pkUnit->GetOwner())
                    Context::Globals::EditPlayer(ePartner).EditTreasury()
                        .ChangeGoldBalance(FixedPoint(
                            iPlunderAmount * iJointPlunderMultiplier / 100));
            }
            {
                const Localization::String szLookup = Localization::Lookup("LOC_PLUNDER_GOLD");
                szString = szLookup;
            }
            szString << iPlunderAmount;
            {
                const Localization::String szLookup = Localization::Lookup("LOC_KILL_GOLD");
                szFloaterString = szLookup;
            }
            szFloaterString << iPlunderAmount;
            break;
        case PlunderTypes::PLUNDER_CULTURE:
            kPlayer.EditCulture().ChangeCurrentCulturalProgress(FixedPoint(iPlunderAmount));
            for (const PlayerTypes ePartner : aPlunderPartners) {
                if (ePartner != pkUnit->GetOwner())
                    Context::Globals::EditPlayer(ePartner).EditCulture()
                        .ChangeCurrentCulturalProgress(FixedPoint(
                            iPlunderAmount * iJointPlunderMultiplier / 100));
            }
            {
                const Localization::String szLookup = Localization::Lookup("LOC_PLUNDER_CULTURE");
                szString = szLookup;
            }
            szString << iPlunderAmount;
            {
                const Localization::String szLookup = Localization::Lookup("LOC_KILL_CULTURE");
                szFloaterString = szLookup;
            }
            szFloaterString << iPlunderAmount;
            break;
        case PlunderTypes::PLUNDER_FAITH:
            kPlayer.EditReligion().ChangeFaithBalance(FixedPoint(iPlunderAmount));
            for (const PlayerTypes ePartner : aPlunderPartners) {
                if (ePartner != pkUnit->GetOwner())
                    Context::Globals::EditPlayer(ePartner).EditReligion()
                        .ChangeFaithBalance(FixedPoint(
                            iPlunderAmount * iJointPlunderMultiplier / 100));
            }
            {
                const Localization::String szLookup = Localization::Lookup("LOC_PLUNDER_FAITH");
                szString = szLookup;
            }
            szString << iPlunderAmount;
            {
                const Localization::String szLookup = Localization::Lookup("LOC_KILL_FAITH");
                szFloaterString = szLookup;
            }
            szFloaterString << iPlunderAmount;
            break;
        default:
            break;
        }

        Reporting::Status::Send(static_cast<uint>(eEventType), pkUnit->GetOwner(), szString);
        if (!szFloaterString.IsEmpty() &&
                Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation())) {
            Reporting::Event::Send(Reporting::Event::Type(0x45b517d6u),
                pkUnit->GetComponentID(), pkUnit->GetLocation(), szFloaterString);
        }

        if (bIsDistrict && pkUnit->GetReligion().GetDistrictFaithOnPlunder() != 0) {
            const int iDistrictFaithOnPlunder =
                pkUnit->GetReligion().GetDistrictFaithOnPlunder();
            kPlayer.EditReligion().ChangeFaithBalance(FixedPoint(
                pkUnit->GetReligion().GetDistrictFaithOnPlunder()));
            Localization::String szFaithString;
            Localization::String szFaithFloater;
            {
                const Localization::String szLookup = Localization::Lookup("LOC_PLUNDER_FAITH");
                szFaithString = szLookup;
            }
            szFaithString << iDistrictFaithOnPlunder;
            {
                const Localization::String szLookup = Localization::Lookup("LOC_KILL_FAITH");
                szFaithFloater = szLookup;
            }
            szFaithFloater << iDistrictFaithOnPlunder;
            Reporting::Status::Send(static_cast<uint>(eEventType), pkUnit->GetOwner(), szFaithString);
            if (!szFaithFloater.IsEmpty() &&
                Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation())) {
                Reporting::Event::Send(Reporting::Event::Type(0x45b517d6u), pkUnit->GetComponentID(),
                    pkUnit->GetLocation(), szFaithFloater);
            }
        } else {
            if (pkUnit->GetReligion().GetImprovementFaithOnPlunder() != 0 &&
                eImprovement != ImprovementTypes::NO_IMPROVEMENT) {
                const int iImprovementFaithOnPlunder =
                    pkUnit->GetReligion().GetImprovementFaithOnPlunder();
                kPlayer.EditReligion().ChangeFaithBalance(FixedPoint(iImprovementFaithOnPlunder));
                Localization::String szFaithString;
                Localization::String szFaithFloater;
                {
                    const Localization::String szLookup = Localization::Lookup("LOC_PLUNDER_FAITH");
                    szFaithString = szLookup;
                }
                szFaithString << iImprovementFaithOnPlunder;
                {
                    const Localization::String szLookup = Localization::Lookup("LOC_KILL_FAITH");
                    szFaithFloater = szLookup;
                }
                szFaithFloater << iImprovementFaithOnPlunder;
                Reporting::Status::Send(static_cast<uint>(eEventType), pkUnit->GetOwner(), szFaithString);
                if (!szFaithFloater.IsEmpty() &&
                    Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation())) {
                    Reporting::Event::Send(Reporting::Event::Type(0x45b517d6u), pkUnit->GetComponentID(),
                        pkUnit->GetLocation(), szFaithFloater);
                }
            }
        }
    }
}

// Linux XP2 RVA 0x28df210
int Manager::GetPlunderAmount(const Unit::Instance* pkUnit, const PlotCoord& kLocation,
        bool bAdjustForGameSpeedAndTechProgression) {
    const auto* plot = Context::Globals::GetMap()->GetPlot(kLocation);
    const auto district = plot->GetCityAttributes().GetDistrictType();
    const auto improvement = plot->GetImprovementType();
    bool bIsDistrict;
    int amount;
    if (district != DistrictTypes::NO_DISTRICT) {
        if (bAdjustForGameSpeedAndTechProgression)
            amount = Rules::Combat::Get().CalculatePlunder(pkUnit, district);
        else
            amount = Definitions::GetDistrictDefinitions().Find(static_cast<uint>(district))->GetPlunderAmount();
        bIsDistrict = true;
    } else if (improvement == ImprovementTypes::NO_IMPROVEMENT) {
        bIsDistrict = false;
        amount = 0;
    } else {
        if (bAdjustForGameSpeedAndTechProgression)
            amount = Rules::Combat::Get().CalculatePlunder(pkUnit, improvement);
        else
            amount = Definitions::GetImprovementDefinitions().Find(static_cast<uint>(improvement))->GetPlunderAmount();
        bIsDistrict = false;
    }
    auto& player = Context::Globals::GetPlayer(pkUnit->GetOwner());
    if (bIsDistrict) {
        if (player.GetPillageDistrictModifiers() > 0)
            amount = (100 + player.GetPillageDistrictModifiers()) * amount / 100;
    } else if (player.GetPillageImprovementModifiers() > 0) {
        amount = (100 + player.GetPillageImprovementModifiers()) * amount / 100;
    }
    return amount;
}

// Linux XP2 RVA 0x28df340
int Manager::GetAdditionalPlunderAmounts(const Unit::Instance* pkUnit, const PlotCoord& kLocation,
        bool bAdjustForGameSpeedAndTechProgression, PlunderTypes ePlunderType) {
    const auto* plot = Context::Globals::GetMap()->GetPlot(kLocation);
    const auto district = plot->GetCityAttributes().GetDistrictType();
    const auto improvement = plot->GetImprovementType();
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> amounts;
    int total = 0;
    if (pkUnit && plot && pkUnit->GetOwner() != PlayerTypes::NO_PLAYER) {
        auto& player = Context::Globals::GetPlayer(pkUnit->GetOwner());
        if (district != DistrictTypes::NO_DISTRICT)
            amounts = player.GetAdditionalPillagingAmountDistrict(district, ePlunderType);
        else
            amounts = player.GetAdditionalPillagingAmountImprovement(improvement, ePlunderType);
        for (std::size_t i = 0; i < amounts.size(); ++i) {
            if (bAdjustForGameSpeedAndTechProgression)
                total += Rules::Combat::Get().CalculateAdditionalPlunder(pkUnit, improvement, amounts[i]);
            else
                total += amounts[i];
        }
        if (player.GetPillageImprovementModifiers() > 0)
            total = (100 + player.GetPillageImprovementModifiers()) * total / 100;
    }
    return total;
}

// Linux XP2 RVA 0x28ceb00
bool Manager::IsEnemyOrZOC(PlayerTypes ePlayer, const PlotCoord& kLocation) {
    if (GetBestDefender(kLocation, PlayerTypes::NO_PLAYER, ePlayer, nullptr, MUST_BE_AT_WAR)) return true;
    const auto domain = Map::GetInstance().GetPlot(kLocation)->IsWater() ? DomainTypes::DOMAIN_SEA : DomainTypes::DOMAIN_LAND;
    return Rules::Movement::Get().IsInEnemyZOC(ePlayer, domain, ReligionTypes::NO_RELIGION,
                                              LayeredPlotCoord(kLocation, 0), nullptr, false);
}

// Linux XP2 RVA 0x28cea90
bool Manager::IsEnemyAt(const Unit::Instance* pkUnit, int iX, int iY) { return IsEnemyAt(pkUnit, PlotCoord(iX, iY)); }

// Linux XP2 RVA 0x28ceac0
bool Manager::IsEnemyAt(const Unit::Instance* pkUnit, const Map::Plot::Instance* pkPlot) {
    if (!pkPlot) return false;
    const int x = pkPlot->GetX();
    return IsEnemyAt(pkUnit, x, pkPlot->GetY());
}

// Linux XP2 RVA 0x28ce9d0
bool Manager::IsEnemyAt(const Unit::Instance* pkAttacker, const PlotCoord& kLocation) {
    const auto* defender = GetBestDefender(kLocation, PlayerTypes::NO_PLAYER, pkAttacker->GetOwner(),
                                           pkAttacker, MUST_BE_AT_WAR | CAN_SEE_PLOT);
    if (defender && (defender->GetDomain() != DomainTypes::DOMAIN_AIR ||
                     defender->GetActivityType() == UnitActivityTypes::ACTIVITY_INTERCEPT))
        return true;
    const auto* district = GetEnemyDistrict(kLocation, pkAttacker->GetOwner());
    return district && (district->IsCityCenter() ||
                        (!district->HasMaxDamage() && district->IsComplete() && !district->IsPillaged()));
}

// Linux XP2 RVA 0x28cca90
bool Manager::RangedAttackInto(District::Instance* pkDistrict, int iX, int iY) {
    return RangedAttackInto(pkDistrict, PlotCoord(iX, iY));
}

// Linux XP2 RVA 0x28ccac0
bool Manager::RangedAttackInto(District::Instance* pkDistrict, const Map::Plot::Instance* pkPlot) {
    return pkPlot && RangedAttackInto(pkDistrict, pkPlot->GetLocation());
}

// Linux XP2 RVA 0x28cd0e0
bool Manager::TestRangedAttackInto(const District::Instance* pkDistrict, int iX, int iY) {
    return TestRangedAttackInto(pkDistrict, PlotCoord(iX, iY));
}

// Linux XP2 RVA 0x28cd110
bool Manager::TestRangedAttackInto(const District::Instance* pkDistrict, const Map::Plot::Instance* pkPlot) {
    if (!pkPlot) return false;
    const int x = pkPlot->GetX();
    return TestRangedAttackInto(pkDistrict, x, pkPlot->GetY());
}

// Linux XP2 RVA 0x28cd010
bool Manager::TestRangedAttackInto(const District::Instance* pkAttacker, const PlotCoord& kLocation) {
    const auto* district = GetEnemyDistrict(kLocation, pkAttacker->GetOwner());
    if (district && district->IsDefensible()) return false;
    return GetBestDefender(kLocation, PlayerTypes::NO_PLAYER, pkAttacker, MUST_BE_AT_WAR) != nullptr;
}

// Linux XP2 RVA 0x28cc710
bool Manager::RangedAttackInto(District::Instance* pkAttacker, const PlotCoord& kLocation) {
    Results results;
    if (GetEnemyDefensibleDistrict(kLocation, pkAttacker->GetOwner())) return false;
    auto* defender = GetBestDefender(kLocation, PlayerTypes::NO_PLAYER, pkAttacker, MUST_BE_AT_WAR | CAN_BE_NON_COMBAT);
    if (!defender || !GenerateCombatResults(CombatTypes::COMBAT_RANGED, pkAttacker, defender, &results, NO_OPTIONS))
        return false;
    Unit::Operations::Manager::Edit().SetAutomateType(defender, UnitAutomateTypes::NO_AUTOMATE);
    ResolveCombat(results);
    return true;
}

// Linux XP2 RVA 0x28cc990
bool Manager::GenerateCombatResults(CombatTypes eType, District::Instance* pkAttacker,
        Unit::Instance* pkDefender, Results* pkCombatResults, uint uiOptions) {
    if (!pkAttacker || !pkDefender) return false;
    pkCombatResults->SetDistrict(MEMBER_ATTACKER, pkAttacker);
    pkCombatResults->SetUnit(MEMBER_DEFENDER, pkDefender);
    pkCombatResults->SetLocation(pkDefender->GetLocation());
    pkCombatResults->SetType(eType);
    if (!(uiOptions & NO_SUPPORT_UNITS)) AddSupportMembers(pkCombatResults, uiOptions);
    return GenerateCombatResults(pkCombatResults, false, true);
}

// Linux XP2 RVA 0x28cf160
CombatTypes Manager::GetCombatType(const District::Instance* pkAttacker, const Unit::Instance* pkDefender) {
    CombatTypes type = CombatTypes::NO_COMBAT;
    if (pkAttacker && pkAttacker->CanAttack() && pkAttacker->GetAttackRange() > 0)
        type = CombatTypes::COMBAT_RANGED;
    return type;
}

// Linux XP2 RVA 0x28ccce0
CombatTypes Manager::GetCombatType(const Unit::Instance* pkAttacker, const Unit::Instance* pkDefender) {
    if (!pkAttacker) return CombatTypes::NO_COMBAT;
    if (pkAttacker->GetDomain() == DomainTypes::DOMAIN_AIR) return CombatTypes::COMBAT_AIR;
    if (!pkDefender) return CombatTypes::NO_COMBAT;
    if (pkAttacker->GetReligion().GetReligiousStrength() > 0 && pkDefender->GetReligion().GetReligiousStrength() > 0)
        return CombatTypes::COMBAT_RELIGIOUS;
    if (pkAttacker->GetRangedCombat() > 0 && pkAttacker->GetRangedCombat() > pkAttacker->GetBombardCombat() &&
        pkAttacker->GetRangedCombat() > pkAttacker->GetCombat(false))
        return CombatTypes::COMBAT_RANGED;
    if (pkAttacker->GetBombardCombat() > 0 && pkAttacker->GetBombardCombat() > pkAttacker->GetRangedCombat() &&
        pkAttacker->GetBombardCombat() > pkAttacker->GetCombat(false))
        return CombatTypes::COMBAT_BOMBARD;
    return CombatTypes::COMBAT_MELEE;
}

// Linux XP2 RVA 0x28ccf20
CombatTypes Manager::GetCombatType(const Unit::Instance* pkAttacker, const District::Instance* pkDefender) {
    if (!pkAttacker) return CombatTypes::NO_COMBAT;
    if (pkAttacker->GetDomain() == DomainTypes::DOMAIN_AIR) return CombatTypes::COMBAT_AIR;
    if (!pkDefender) return CombatTypes::NO_COMBAT;
    if (pkAttacker->GetRangedCombat() > 0 && pkAttacker->GetRangedCombat() > pkAttacker->GetBombardCombat() &&
        pkAttacker->GetRangedCombat() > pkAttacker->GetCombat(false))
        return CombatTypes::COMBAT_RANGED;
    if (pkAttacker->GetBombardCombat() > 0 && pkAttacker->GetBombardCombat() > pkAttacker->GetRangedCombat() &&
        pkAttacker->GetBombardCombat() > pkAttacker->GetCombat(false))
        return CombatTypes::COMBAT_BOMBARD;
    if (pkAttacker->GetReligion().GetReligiousStrength() > 0) return CombatTypes::COMBAT_RELIGIOUS;
    return CombatTypes::COMBAT_MELEE;
}

// Linux XP2 RVA 0x28ceba0
uint Manager::GetDefenderCount(const PlotCoord& kLocation, PlayerTypes eDefendingPlayer, bool bIncludeReligious) {
    if (!kLocation.IsValid()) return 0;
    const auto& units = Map::GetInstance().GetUnits();
    uint count = 0;
    for (int layer = 0; layer < units.GetLayerCount(); ++layer) {
        const auto& ids = units.GetUnitsByIndex(kLocation, layer);
        for (auto it = ids.begin(); it != ids.end(); ++it) {
            const auto* unit = Unit::CManager::GetUnit(*it);
            if (unit && !unit->IsDelayedDeath() &&
                (unit->IsCombat() || (bIncludeReligious && unit->GetReligion().GetReligiousStrength() > 0)))
                ++count;
        }
    }
    return count;
}

// Linux XP2 RVA 0x28cedf0
bool Manager::HasReligiousDefender(const Map::ComponentIDFixedVector& kPlotUnits, PlayerTypes eDefendingPlayer,
        PlayerTypes eAttackingPlayer, uint uiOptions) {
    const auto* visibility = eAttackingPlayer == PlayerTypes::NO_PLAYER
        ? nullptr : &Context::Globals::GetPlayerVisibility(eAttackingPlayer);
    for (auto it = kPlotUnits.begin(); it != kPlotUnits.end(); ++it) {
        auto* unit = Unit::CManager::EditUnit(*it);
        if (!unit || unit->IsDelayedDeath() || unit->GetOwner() == eAttackingPlayer) continue;
        if (eDefendingPlayer != PlayerTypes::NO_PLAYER && unit->GetOwner() != eDefendingPlayer) continue;
        if (visibility && !visibility->IsVisible(unit)) continue;
        if ((uiOptions & MUST_BE_ABLE_TO_MOVE) && (!unit->CanMove() || unit->IsCargo())) continue;
        if (unit->GetReligion().GetReligiousStrength() <= 0) continue;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x28ceef0
Unit::Instance* Manager::GetBestReligiousDefender(const Map::ComponentIDFixedVector& kPlotUnits,
        PlayerTypes eDefendingPlayer, PlayerTypes eAttackingPlayer, const Unit::Instance* pkAttacker, uint uiOptions) {
    const auto* visibility = eAttackingPlayer == PlayerTypes::NO_PLAYER
        ? nullptr : &Context::Globals::GetPlayerVisibility(eAttackingPlayer);
    Unit::Instance* best = nullptr;
    for (auto it = kPlotUnits.begin(); it != kPlotUnits.end(); ++it) {
        auto* unit = Unit::CManager::EditUnit(*it);
        if (!unit || unit->IsDelayedDeath() || unit->GetOwner() == eAttackingPlayer) continue;
        if (eDefendingPlayer != PlayerTypes::NO_PLAYER && unit->GetOwner() != eDefendingPlayer) continue;
        if (!(uiOptions & CAN_BE_NON_COMBAT) && !unit->IsCombat()) continue;
        if (visibility && !visibility->IsVisible(unit)) continue;
        if ((uiOptions & MUST_BE_ABLE_TO_MOVE) && (!unit->CanMove() || unit->IsCargo())) continue;
        if (Rules::Combat::Get().IsBetterReligiousDefenderThan(unit, best, pkAttacker)) best = unit;
    }
    return best;
}

// Linux XP2 RVA 0x28cecc0
bool Manager::IsUnitVisible(PlayerTypes eAttackingPlayer, const Unit::Instance* pkUnit, uint uiOptions) {
    if (eAttackingPlayer != PlayerTypes::NO_PLAYER) {
        const auto& kAttackingPlayerVis = Context::Globals::GetPlayerVisibility(eAttackingPlayer);
        if (pkUnit) {
            PlotCoord kLocation = pkUnit->GetLocation();
            if (kLocation.IsValid() && ((uiOptions & CAN_SEE_PLOT) || kAttackingPlayerVis.IsVisible(kLocation))) {
                if (pkUnit->GetOwner() == eAttackingPlayer || (uiOptions & CAN_SEE_PLOT) ||
                    !pkUnit->HasHiddenVisibility() ||
                    kAttackingPlayerVis.IsLayerVisible(kLocation, kAttackingPlayerVis.GetParent()
                        .GetHiddenVisibilityLayerID(HiddenVisibilityTypes{0}))) {
                    const auto* pUnitDef = pkUnit->GetDefinition();
                    if (pUnitDef) {
                        if (pkUnit->GetDefinition()->IsTeamVisibility()) {
                            if (pkUnit->GetOwner() != eAttackingPlayer) return false;
                        }
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x28cd8b0
Unit::Instance* Manager::GetBestAntiAir(const PlotCoord& kLocation, const Unit::Instance* pkDefender,
        PlayerTypes eDefendingPlayer, PlayerTypes eAttackingPlayer, const Unit::Instance* pkAttacker,
        uint uiOptions) {
    const auto* map = Context::Globals::GetMap();
    const uint layer = pkAttacker ? pkAttacker->GetLocationLayer() : 0;
    const auto& unitContainer = map->GetUnits();
    const auto& units = unitContainer.GetUnits(kLocation, layer);
    const auto* visibility = eAttackingPlayer != PlayerTypes::NO_PLAYER && (uiOptions & USE_ATTACKER_VISIBLITY)
        ? &Context::Globals::GetPlayerVisibility(eAttackingPlayer) : nullptr;
    Unit::Instance* best = nullptr;
    for (auto it = units.begin(); it != units.end(); ++it) {
        auto* unit = Unit::CManager::EditUnit(*it);
        if (!unit || unit->IsDelayedDeath() || unit->GetOwner() == eAttackingPlayer) continue;
        if (unit->GetDefinition()->GetAntiAirCombat() <= 0) continue;
        if (unit->IsEmbarked() && !unit->GetCombatModifiers().CanFightWhileEmbarked()) continue;
        if (eDefendingPlayer != PlayerTypes::NO_PLAYER && unit->GetOwner() != eDefendingPlayer) continue;
        if (eAttackingPlayer != PlayerTypes::NO_PLAYER && (uiOptions & MUST_BE_AT_WAR) &&
            !IsEnemy(unit->GetOwner(), eAttackingPlayer)) continue;
        if (visibility && !visibility->IsVisible(unit)) continue;
        if ((uiOptions & MUST_BE_ABLE_TO_MOVE) && (!unit->CanMove() || unit->IsCargo())) continue;
        if (Rules::Combat::Get().IsBetterAntiAirThan(unit, best, pkAttacker) && unit != pkDefender)
            best = unit;
    }
    if (best) return best;
    for (int direction = 0; direction < 6; ++direction) {
        const auto adjacent = map->GetAdjacentPlotLocation(kLocation, static_cast<DirectionTypes>(direction));
        const auto& adjacentUnits = unitContainer.GetUnits(adjacent, layer);
        for (auto it = adjacentUnits.begin(); it != adjacentUnits.end(); ++it) {
            auto* unit = Unit::CManager::EditUnit(*it);
            if (!unit || unit->IsDelayedDeath() || unit->GetOwner() == eAttackingPlayer) continue;
            if (unit->GetDefinition()->GetAntiAirCombat() <= 0) continue;
            if (unit->IsEmbarked() && !unit->GetCombatModifiers().CanFightWhileEmbarked()) continue;
            if (eDefendingPlayer != PlayerTypes::NO_PLAYER && unit->GetOwner() != eDefendingPlayer) continue;
            if (eAttackingPlayer != PlayerTypes::NO_PLAYER && (uiOptions & MUST_BE_AT_WAR) &&
                !IsEnemy(unit->GetOwner(), eAttackingPlayer)) continue;
            if (visibility && !visibility->IsVisible(unit)) continue;
            if ((uiOptions & MUST_BE_ABLE_TO_MOVE) && (!unit->CanMove() || unit->IsCargo())) continue;
            if (Rules::Combat::Get().IsBetterAntiAirThan(unit, best, pkAttacker)) best = unit;
        }
    }
    return best;
}

// Linux XP2 RVA 0x28ce5f0
Unit::Instance* Manager::GetBestAntiAir(const PlotCoord& kLocation, const Unit::Instance* pkDefender,
        PlayerTypes eDefendingPlayer, PlayerTypes eAttackingPlayer, const District::Instance* pkAttacker,
        uint uiOptions) {
    const auto* map = Context::Globals::GetMap();
    const auto& unitContainer = map->GetUnits();
    const auto& units = unitContainer.GetUnits(kLocation, uint{0});
    const auto* visibility = eAttackingPlayer != PlayerTypes::NO_PLAYER && (uiOptions & USE_ATTACKER_VISIBLITY)
        ? &Context::Globals::GetPlayerVisibility(eAttackingPlayer) : nullptr;
    Unit::Instance* best = nullptr;
    for (auto it = units.begin(); it != units.end(); ++it) {
        auto* unit = Unit::CManager::EditUnit(*it);
        if (!unit || unit->IsDelayedDeath() || unit->GetOwner() == eAttackingPlayer) continue;
        if (unit->GetDefinition()->GetAntiAirCombat() <= 0) continue;
        if (eDefendingPlayer != PlayerTypes::NO_PLAYER && unit->GetOwner() != eDefendingPlayer) continue;
        if (eAttackingPlayer != PlayerTypes::NO_PLAYER && (uiOptions & MUST_BE_AT_WAR) &&
            !IsEnemy(unit->GetOwner(), eAttackingPlayer)) continue;
        if (visibility && !visibility->IsVisible(unit)) continue;
        if ((uiOptions & MUST_BE_ABLE_TO_MOVE) && (!unit->CanMove() || unit->IsCargo())) continue;
        if (Rules::Combat::Get().IsBetterAntiAirThan(unit, best, pkAttacker)) best = unit;
    }
    if (best) return best;
    for (int direction = 0; direction < 6; ++direction) {
        const auto adjacent = map->GetAdjacentPlotLocation(kLocation, static_cast<DirectionTypes>(direction));
        const auto& adjacentUnits = unitContainer.GetUnits(adjacent, uint{0});
        for (auto it = adjacentUnits.begin(); it != adjacentUnits.end(); ++it) {
            auto* unit = Unit::CManager::EditUnit(*it);
            if (!unit || unit->IsDelayedDeath() || unit->GetOwner() == eAttackingPlayer) continue;
            if (unit->GetDefinition()->GetAntiAirCombat() <= 0) continue;
            if (eDefendingPlayer != PlayerTypes::NO_PLAYER && unit->GetOwner() != eDefendingPlayer) continue;
            if (eAttackingPlayer != PlayerTypes::NO_PLAYER && (uiOptions & MUST_BE_AT_WAR) &&
                !IsEnemy(unit->GetOwner(), eAttackingPlayer)) continue;
            if (visibility && !visibility->IsVisible(unit)) continue;
            if ((uiOptions & MUST_BE_ABLE_TO_MOVE) && (!unit->CanMove() || unit->IsCargo())) continue;
            if (Rules::Combat::Get().IsBetterAntiAirThan(unit, best, pkAttacker)) best = unit;
        }
    }
    return best;
}

} // namespace GameCore::Combat
