#pragma once
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/PlotCoordXY.inl"
#include "String/BasicT.inl"
#include "GameCore/Definition/Era.inl"
#include "GameCore/Player/CultureAccess.inl"
#include "GameCore/Definition/GreatPersonClassName.inl"
#include "GameCore/Map/Plot/RouteType.inl"
#include "GameCore/Definition/ProjectDistrict.inl"
#include "GameCore/Player/ComponentIDEquality.inl"
#include "GameCore/Player/ComponentIDAssignment.inl"
#include "GameCore/Definition/District.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "GameCore/Unit/WMDBlastResistance.inl"
#include "GameCore/Definition/WMDEffects.inl"
#include "GameCore/Unit/PlunderFaith.inl"
#include "GameCore/Unit/DamageReduction.inl"
#include "GameCore/Combat/AttackType.inl"
#include "GameEffects/CaptureCombat.inl"
#include "GameCore/Unit/ForceRetreat.inl"
#include "GameCore/Context/Logging.inl"
#include "GameCore/Game/Signals.inl"
#include "GameCore/Game/CombatParameters.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/InstanceEditDiplomacy.inl"
#include "GameCore/Player/InstanceEditEspionage.inl"
#include "GameCore/Player/InstanceEditTreasury.inl"
#include "GameCore/Player/InstanceEditReligion.inl"
#include "GameCore/Unit/Religion.inl"
#include "RecycledIDContainer.inl"
#include "GameCore/Combat/Results.inl"
#include "GameCore/Combat/ResultsFinalDamage.inl"
#include "GameCore/Combat/ResultsDamage.inl"
#include "GameCore/Combat/MemberDamage.inl"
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
#include "GameCore/Unit/EspionageOperation.inl"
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
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Combat/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Context/Parameters.inl"
#include "GameCore/Game/GlobalParameters.inl"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/CombatProposals.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameCore/Map/ComponentIDFixedVector.hpp"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/IInstance.inl"
#include "GameCore/Unit/IInstanceID.inl"
#include "GameCore/Unit/IInstanceComponentID.inl"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/FormationAccess.inl"
#include "GameCore/UnitActivityTypes.hpp"
#include "GameCore/Game/Stats.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/City/Commands/Destroy.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Commands/Request.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/Rules/Players/Instance.hpp"
#include "GameCore/Rules/Units/Functions.hpp"
#include "GameCore/Rules/Units/Instance.hpp"
namespace GameCore::Combat {
inline bool Manager::IsEnemyDefensibleDistrict(const PlotCoord& kLocation, PlayerTypes ePlayer) {
    if (!kLocation.IsValid() || ePlayer == PlayerTypes::NO_PLAYER) return false;
    const auto* district = GetEnemyDistrict(kLocation, ePlayer);
    return district && district->IsDefensible();
}
}
namespace GameCore::Combat {
inline bool Manager::AttackInto(Unit::Instance* pkAttacker, const PlotCoord& kLocation,
        bool* bAttackerTeleported) {
    bool bResult = false;
    bool bDoCombat = false;
    Results kCombatResults;
    CombatTypes eCombatType = CombatTypes::COMBAT_MELEE;
    Unit::Instance* pkDefender = nullptr;

    if (pkAttacker->GetReligion().GetReligiousStrength() > 0) {
        pkDefender = GetBestReligiousDefender(kLocation, PlayerTypes::NO_PLAYER,
            pkAttacker->GetOwner(), pkAttacker, CAN_BE_NON_COMBAT);
        eCombatType = CombatTypes::COMBAT_RELIGIOUS;
    } else {
        auto* pkDistrict = GetEnemyDefensibleDistrict(kLocation, pkAttacker->GetOwner());
        if (pkDistrict) {
            bDoCombat = GenerateCombatResults(eCombatType, pkAttacker, pkDistrict, &kCombatResults, 0);
        } else {
            uint uiOptions = MUST_BE_AT_WAR | CAN_BE_NON_COMBAT;
            if (!Rules::Combat::Get().CanAttackDomain(pkAttacker, DomainTypes::DOMAIN_AIR, 0))
                uiOptions |= MUST_NOT_BE_AIR_UNIT;
            pkDefender = GetBestDefender(kLocation, PlayerTypes::NO_PLAYER, pkAttacker->GetOwner(),
                pkAttacker, uiOptions);
        }
    }

    if (pkDefender) {
        Unit::Operations::Manager::Edit().SetAutomateType(pkDefender, UnitAutomateTypes::NO_AUTOMATE);
        if (GenerateCombatResults(eCombatType, pkAttacker, pkDefender, &kCombatResults, 0)) {
            if (!pkDefender->IsCombat() && eCombatType != CombatTypes::COMBAT_RELIGIOUS) {
                pkAttacker->SetFortifyTurns(0);
                Unit::Operations::Manager::Edit().SetAutomateType(pkAttacker, UnitAutomateTypes::NO_AUTOMATE);
                if (TryCaptureUnit(pkDefender, pkAttacker, kLocation, UnitTypes::NO_UNIT,
                        false, Player::CityID()) == CaptureResultTypes::CAPTURE_RESULT_FAILED) {
                    const RelicSource eRelicSource = pkDefender->GetReligion().IsRelicUponDeath();
                    if (eRelicSource == RelicSource::RELIC_SOURCE_GOVERNOR)
                        Context::Globals::EditPlayer(pkDefender->GetOwner()).EditReligion().CreateRelic(
                            pkDefender->GetLocation(), eRelicSource);
                    Unit::Manager::Edit().ChangeDamage(pkDefender,
                        Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS(), pkAttacker->GetOwner());
                    const uint uiEventID = Reporting::Event::Send(0x754cbd1bu,
                        pkDefender->GetComponentID(), pkAttacker->GetComponentID());
                    Localization::String szMessage;
                    szMessage = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DESTROYED_ENEMY");
                    szMessage << Unit::CManager::GetTypeName(pkAttacker) << 0 << Unit::CManager::GetTypeName(pkDefender);
                    Reporting::Status::Send(uiEventID, pkAttacker->GetOwner(), szMessage);
                    szMessage = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_DEFENDING");
                    szMessage << Unit::CManager::GetOwnerCivilizationAdjective(pkDefender)
                              << Unit::CManager::GetTypeName(pkDefender);
                    szMessage << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
                              << Unit::CManager::GetTypeName(pkAttacker);
                    szMessage << 0;
                    Reporting::Status::Send(uiEventID, pkDefender->GetOwner(), szMessage);
                    SendUnitDeathNotification(pkDefender, pkAttacker, kCombatResults.GetLocation(), szMessage);
                    AwardPostCombatEffects(kCombatResults);
                }
                const bool bAdvance = Unit::Placement::IsValidLocation(pkAttacker->GetFormation(), kLocation,
                    1, nullptr, INT_MAX, {}) == 1;
                (void)bAdvance;
                if (!Unit::Placement::HasVisibleEnemyUnit(pkAttacker->GetFormation(),
                        Context::Globals::GetMap()->GetUnits().GetUnits(kLocation, pkAttacker->GetLocationLayer())))
                    Formation::Movement::MoveTo(pkAttacker->EditFormation(), kLocation, 0);
                bResult = true;
            } else {
                bDoCombat = true;
            }
        }
    }

    if (bDoCombat) {
        pkAttacker->SetFortifyTurns(0);
        Unit::Operations::Manager::Edit().SetAutomateType(pkAttacker, UnitAutomateTypes::NO_AUTOMATE);
        Unit::Placement::CompleteMovement(pkAttacker);
        ResolveCombat(kCombatResults);
        const auto* attackerMember = kCombatResults.GetCombatMember(MEMBER_ATTACKER);
        if (bAttackerTeleported && attackerMember &&
            attackerMember->GetFlag(Member::FLAG_WOULD_HAVE_DIED))
            *bAttackerTeleported = true;
        bResult = true;
    }
    return bResult;
}
}
namespace GameCore::Combat {
inline bool Manager::AttackInto(Unit::Instance* pkUnit, int iX, int iY, bool* bAttackerTeleported) {
    return AttackInto(pkUnit, PlotCoord(iX, iY), bAttackerTeleported);
}
}
namespace GameCore::Combat {
inline bool Manager::AttackInto(Unit::Instance* pkUnit, const Map::Plot::Instance* pkPlot, bool* bAttackerTeleported) {
    return pkPlot && AttackInto(pkUnit, pkPlot->GetLocation(), bAttackerTeleported);
}
}
namespace GameCore::Combat {
inline void Manager::ResolveReligiousCombat(const Results& kResults, uint uiParentEventID) {
    switch (kResults.GetVersusType()) {
    case CombatVersusTypes::COMBAT_UNIT_VS_UNIT:
        ResolveReligiousUnitVsUnitCombat(kResults, uiParentEventID);
        return;
    default: return;
    }
}
}
namespace GameCore::Combat {
inline District::Instance* Manager::GetEnemyDefensibleDistrict(const PlotCoord& kLocation, PlayerTypes ePlayer) {
    auto* district = GetEnemyDistrict(kLocation, ePlayer);
    if (district) {
        if (district->IsDefensible()) return district;
    }
    return nullptr;
}
}
namespace GameCore::Combat {
inline bool Manager::HasReligiousDefender(const Map::ComponentIDFixedVector& kPlotUnits, PlayerTypes eDefendingPlayer,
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
}
namespace GameCore::Combat {
inline bool Manager::TestAttackInto(const Unit::Instance* pkUnit, int iX, int iY) {
    return TestAttackInto(pkUnit, PlotCoord(iX, iY));
}
}
namespace GameCore::Combat {
inline bool Manager::RangedAttackInto(Unit::Instance* pkUnit, int iX, int iY) {
    return RangedAttackInto(pkUnit, PlotCoord(iX, iY));
}
}
namespace GameCore::Combat {
inline bool Manager::RangedAttackInto(Unit::Instance* pkUnit, const Map::Plot::Instance* pkPlot) {
    return pkPlot && RangedAttackInto(pkUnit, pkPlot->GetLocation());
}
}
namespace GameCore::Combat {
inline bool Manager::TestRangedAttackInto(const Unit::Instance* pkUnit, int iX, int iY) {
    return TestRangedAttackInto(pkUnit, PlotCoord(iX, iY));
}
}
namespace GameCore::Combat {
inline bool Manager::TestRangedAttackInto(const Unit::Instance* pkUnit, const Map::Plot::Instance* pkPlot) {
    if (!pkPlot) return false;
    const int x = pkPlot->GetX();
    return TestRangedAttackInto(pkUnit, x, pkPlot->GetY());
}
}
namespace GameCore::Combat {
inline bool Manager::AirAttackInto(Unit::Instance* pkUnit, int iX, int iY) {
    return AirAttackInto(pkUnit, PlotCoord(iX, iY));
}
}
namespace GameCore::Combat {
inline bool Manager::AirAttackInto(Unit::Instance* pkUnit, const Map::Plot::Instance* pkPlot) {
    return pkPlot && AirAttackInto(pkUnit, pkPlot->GetLocation());
}
}
namespace GameCore::Combat {
inline bool Manager::WMDStrikeInto(Unit::Instance* pkUnit, int iX, int iY, WMDTypes eWMD) {
    return WMDStrikeInto(pkUnit, PlotCoord(iX, iY), eWMD);
}
}
namespace GameCore::Combat {
inline bool Manager::WMDStrikeInto(Unit::Instance* pkUnit, const Map::Plot::Instance* pkPlot, WMDTypes eWMD) {
    return pkPlot && WMDStrikeInto(pkUnit, pkPlot->GetLocation(), eWMD);
}
}
namespace GameCore::Combat {
inline bool Manager::TestAirAttackInto(const Unit::Instance* pkUnit, int iX, int iY) {
    return TestAirAttackInto(pkUnit, PlotCoord(iX, iY));
}
}
namespace GameCore::Combat {
inline bool Manager::TestAirAttackInto(const Unit::Instance* pkUnit, const Map::Plot::Instance* pkPlot) {
    return pkPlot && TestAirAttackInto(pkUnit, pkPlot->GetLocation());
}
}
namespace GameCore::Combat {
inline bool Manager::GenerateCombatResults(CombatTypes eType, Unit::Instance* pkAttacker, Unit::Instance* pkDefender,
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
}
namespace GameCore::Combat {
inline bool Manager::GenerateCombatResults(CombatTypes eType, Unit::Instance* pkAttacker,
        District::Instance* pkDefender, Results* pkCombatResults, uint uiOptions) {
    if (!pkAttacker || !pkDefender) return false;
    pkCombatResults->SetUnit(MEMBER_ATTACKER, pkAttacker);
    pkCombatResults->SetDistrict(MEMBER_DEFENDER, pkDefender);
    pkCombatResults->SetLocation(pkDefender->GetLocation());
    pkCombatResults->SetType(eType);
    if (!(uiOptions & NO_SUPPORT_UNITS)) AddSupportMembers(pkCombatResults, uiOptions);
    return GenerateCombatResults(pkCombatResults, false, true);
}
}
namespace GameCore::Combat {
inline bool Manager::IsEnemyAt(const Unit::Instance* pkUnit, int iX, int iY) { return IsEnemyAt(pkUnit, PlotCoord(iX, iY)); }
}
namespace GameCore::Combat {
inline bool Manager::IsEnemyAt(const Unit::Instance* pkUnit, const Map::Plot::Instance* pkPlot) {
    if (!pkPlot) return false;
    const int x = pkPlot->GetX();
    return IsEnemyAt(pkUnit, x, pkPlot->GetY());
}
}
namespace GameCore::Combat {
inline bool Manager::RangedAttackInto(District::Instance* pkDistrict, int iX, int iY) {
    return RangedAttackInto(pkDistrict, PlotCoord(iX, iY));
}
}
namespace GameCore::Combat {
inline bool Manager::RangedAttackInto(District::Instance* pkDistrict, const Map::Plot::Instance* pkPlot) {
    return pkPlot && RangedAttackInto(pkDistrict, pkPlot->GetLocation());
}
}
namespace GameCore::Combat {
inline bool Manager::TestRangedAttackInto(const District::Instance* pkDistrict, int iX, int iY) {
    return TestRangedAttackInto(pkDistrict, PlotCoord(iX, iY));
}
}
namespace GameCore::Combat {
inline bool Manager::TestRangedAttackInto(const District::Instance* pkDistrict, const Map::Plot::Instance* pkPlot) {
    if (!pkPlot) return false;
    const int x = pkPlot->GetX();
    return TestRangedAttackInto(pkDistrict, x, pkPlot->GetY());
}
}
namespace GameCore::Combat {
inline bool Manager::GenerateCombatResults(CombatTypes eType, District::Instance* pkAttacker,
        Unit::Instance* pkDefender, Results* pkCombatResults, uint uiOptions) {
    if (!pkAttacker || !pkDefender) return false;
    pkCombatResults->SetDistrict(MEMBER_ATTACKER, pkAttacker);
    pkCombatResults->SetUnit(MEMBER_DEFENDER, pkDefender);
    pkCombatResults->SetLocation(pkDefender->GetLocation());
    pkCombatResults->SetType(eType);
    if (!(uiOptions & NO_SUPPORT_UNITS)) AddSupportMembers(pkCombatResults, uiOptions);
    return GenerateCombatResults(pkCombatResults, false, true);
}
}
