#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassName.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectDistrict.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/WMDBlastResistance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.parts/WMDEffects.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/PlunderFaith.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/DamageReduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/AttackType.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.parts/CaptureCombat.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/ForceRetreat.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CombatParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditEspionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditTreasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditReligion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Results.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/ResultsFinalDamage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/ResultsDamage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/MemberDamage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Member.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Rules/Movement/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Status/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"
#include "Reconstruction/inc/GameCore/Rules/Espionage/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Combat/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitRetreat_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageOperation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/InitializationParameters.hpp"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCapture.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Reconstruction/inc/GameCore/Combat/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_Destroy.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Reconstruction/inc/GameCore/Rules/Players/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.h"
#include "Reconstruction/inc/GameCore/Rules/Units/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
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
