#include <EASTL/map.h>

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Shared/Random.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/Types/Types_HashTable.h"

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.h"

#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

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

#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ILogging.h"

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

#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"

#include <climits>

#include <cstring>

#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitRetreat_XP1.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCapture.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era_XP2.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "WIP/ASL.Shared/Public/Emu/MSVC/ASL.MSVCXhash2012.h"

#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_map"

#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_set"

#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"

#include "CivTech/Libs/Types/Types_BlockAllocator.h"

#include "CivTech/Libs/Types/Types_BitField.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"

#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"

#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.h"

#include "Civ6/Src/GameCore/Shared/Base/Rules_Units_Shared.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.h"

#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Repository.h"

#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_Destroy.h"

#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"

namespace GameCore::AI {

extern AiEvent AI_EVENT_UNIT_CAPTURED;

} // namespace GameCore::AI

namespace GameCore {

extern YieldTypes YIELD_CULTURE, YIELD_FAITH, YIELD_GOLD, YIELD_SCIENCE;

} // namespace GameCore

namespace GameCore::Combat {

// Linux XP2 RVA 0x28c9640
void SendUnitDeathNotification(const Unit::Instance* pkUnit,
        const Unit::Instance* pkKillerUnit, const PlotCoord& kLocation,
        Localization::String& szDeathReportString) {
    Localization::String szSummary;
    {
        szSummary = Localization::Lookup("LOC_NOTIFICATION_UNIT_DIED");
    }
    szDeathReportString << Unit::CManager::GetTypeName(pkUnit);
    Reporting::Notification::Send(pkUnit->GetOwner(),
        0x3f11d594, kLocation,
        szSummary, szDeathReportString);
    Context::Globals::GetGame()->GetSignals().OnUnitKilledInCombat.Dispatch(pkUnit, pkKillerUnit);
}

// Linux XP2 RVA 0x28c9750
void Manager::Initialize(Game::Instance* pkGame) {
    (void)pkGame;
    Context::Globals::GetLogging()->SetLogFileName(
        COMBAT_LOGGING, L"CombatLog.csv", 0,
        "Game Turn, Attacking Civ, DefendingCiv, AttackerObjType, DefenderObjType, Attacker Type, Defender Type, AttackerID, DefenderID, AttackerStr, DefenderStr, AttackerStrMod, DefenderStrMod, AttackerDmg, DefenderDmg");
}

} // namespace GameCore::Combat

void GameCore::Combat::Manager::Uninitialize() {
}

namespace GameCore::Combat {

// Linux XP2 RVA 0x28cc2b0
bool Manager::AttackInto(Unit::Instance* pkUnit, int iX, int iY, bool* bAttackerTeleported) {
    return AttackInto(pkUnit, PlotCoord(iX, iY), bAttackerTeleported);
}

// Linux XP2 RVA 0x28cc2f0
bool Manager::AttackInto(Unit::Instance* pkUnit, const Map::Plot::Instance* pkPlot, bool* bAttackerTeleported) {
    return pkPlot && AttackInto(pkUnit, pkPlot->GetLocation(), bAttackerTeleported);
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
    uint mDefenderFlags = MUST_BE_AT_WAR | CAN_BE_NON_COMBAT;
    if (!Rules::Combat::Get().CanAttackDomain(pkAttacker, DomainTypes::DOMAIN_AIR, 0)) {
        mDefenderFlags |= MUST_NOT_BE_AIR_UNIT;
    }
    auto* defender = GetBestDefender(kLocation, PlayerTypes::NO_PLAYER, pkAttacker->GetOwner(), pkAttacker, mDefenderFlags);
    if (defender) return Rules::Combat::Get().CanAttackTarget(pkAttacker, defender, CombatTypes::COMBAT_MELEE);
    return false;
}

// Linux XP2 RVA 0x28cc560
bool Manager::TestAttackInto(const Unit::Instance* pkUnit, const Map::Plot::Instance* pkPlot) {
    if (pkPlot) {
        const int x = pkPlot->GetX();
        return TestAttackInto(pkUnit, x, pkPlot->GetY());
    }
    return false;
}

// Linux XP2 RVA 0x28cc5a0
bool Manager::RangedAttackInto(Unit::Instance* pkAttacker, const PlotCoord& kLocation) {
    bool bResult = false;
    bool bDoCombat = false;
    Results kCombatResults;
    CombatTypes eCombatType = CombatTypes::COMBAT_RANGED;
    if (pkAttacker->GetBombardCombat() > pkAttacker->GetRangedCombat()) {
        eCombatType = CombatTypes::COMBAT_BOMBARD;
    }

    auto* pkDefendingDistrict = GetEnemyDefensibleDistrict(kLocation, pkAttacker->GetOwner());
    if (pkDefendingDistrict) {
        if (GenerateCombatResults(eCombatType, pkAttacker, pkDefendingDistrict, &kCombatResults, NO_OPTIONS)) {
            bDoCombat = true;
        }
    } else {
        uint mDefenderFlags = MUST_BE_AT_WAR;
        if (!Rules::Combat::Get().CanAttackDomain(pkAttacker, DomainTypes::DOMAIN_AIR, 0)) {
            mDefenderFlags |= MUST_NOT_BE_AIR_UNIT;
        }
        auto* pkDefender = GetBestDefender(kLocation, PlayerTypes::NO_PLAYER, pkAttacker->GetOwner(), pkAttacker,
                                           mDefenderFlags);
        if (pkDefender) {
            if (GenerateCombatResults(eCombatType, pkAttacker, pkDefender, &kCombatResults, NO_OPTIONS)) {
                Unit::Operations::Manager::Edit().SetAutomateType(pkDefender, UnitAutomateTypes::NO_AUTOMATE);
                bDoCombat = true;
            }
        }
    }
    if (bDoCombat) {
        pkAttacker->SetFortifyTurns(0);
        pkAttacker->SetForfeitHiddenVisibility();
        Unit::Operations::Manager::Edit().SetAutomateType(pkAttacker, UnitAutomateTypes::NO_AUTOMATE);
        Unit::Placement::CompleteMovement(pkAttacker);
        ResolveCombat(kCombatResults);
        bResult = true;
    }
    return bResult;
}

// Linux XP2 RVA 0x28cc710
bool Manager::RangedAttackInto(District::Instance* pkAttacker, const PlotCoord& kLocation) {
    bool bResult = false;
    bool bDoCombat = false;
    Results kCombatResults;
    auto* pkDefendingDistrict = GetEnemyDefensibleDistrict(kLocation, pkAttacker->GetOwner());
    if (!pkDefendingDistrict) {
        auto* pkDefender = GetBestDefender(kLocation, PlayerTypes::NO_PLAYER, pkAttacker,
                                           MUST_BE_AT_WAR | CAN_BE_NON_COMBAT);
        if (pkDefender) {
            if (GenerateCombatResults(CombatTypes::COMBAT_RANGED, pkAttacker, pkDefender, &kCombatResults, NO_OPTIONS)) {
                Unit::Operations::Manager::Edit().SetAutomateType(pkDefender, UnitAutomateTypes::NO_AUTOMATE);
                bDoCombat = true;
            }
        }
    }
    if (bDoCombat) {
        ResolveCombat(kCombatResults);
        bResult = true;
    }
    return bResult;
}

// Linux XP2 RVA 0x28cca30
bool Manager::RangedAttackInto(Unit::Instance* pkUnit, int iX, int iY) {
    return RangedAttackInto(pkUnit, PlotCoord(iX, iY));
}

// Linux XP2 RVA 0x28cca60
bool Manager::RangedAttackInto(Unit::Instance* pkUnit, const Map::Plot::Instance* pkPlot) {
    return pkPlot && RangedAttackInto(pkUnit, pkPlot->GetLocation());
}

// Linux XP2 RVA 0x28cca90
bool Manager::RangedAttackInto(District::Instance* pkDistrict, int iX, int iY) {
    return RangedAttackInto(pkDistrict, PlotCoord(iX, iY));
}

// Linux XP2 RVA 0x28ccac0
bool Manager::RangedAttackInto(District::Instance* pkDistrict, const Map::Plot::Instance* pkPlot) {
    return pkPlot && RangedAttackInto(pkDistrict, pkPlot->GetLocation());
}

// Linux XP2 RVA 0x28ccaf0
bool Manager::PriorityTargetAttackInto(Unit::Instance* pkAttacker, const PlotCoord& kLocation) {
    bool bResult = false;
    Results kCombatResults;
    CombatTypes eCombatType = CombatTypes::COMBAT_RANGED;
    if (pkAttacker->GetBombardCombat() > pkAttacker->GetRangedCombat()) {
        eCombatType = CombatTypes::COMBAT_BOMBARD;
    }
    uint mDefenderFlags = MUST_BE_AT_WAR | CAN_BE_NON_COMBAT | BYPASS_COMBAT_UNIT;
    if (!Rules::Combat::Get().CanAttackDomain(pkAttacker, DomainTypes::DOMAIN_AIR, 0)) {
        mDefenderFlags |= 0x10;
    }
    Unit::Instance * pkDefender = GetBestDefender(kLocation, PlayerTypes::NO_PLAYER, pkAttacker->GetOwner(), pkAttacker, mDefenderFlags);
    if (pkDefender) {
        if (GenerateCombatResults(eCombatType, pkAttacker, pkDefender, &kCombatResults, NO_OPTIONS)) {
            Unit::Operations::Manager::Edit().SetAutomateType(pkDefender, UnitAutomateTypes::NO_AUTOMATE);
            pkAttacker->SetFortifyTurns(0);
            Unit::Operations::Manager::Edit().SetAutomateType(pkAttacker, UnitAutomateTypes::NO_AUTOMATE);
            Unit::Placement::CompleteMovement(pkAttacker);
            ResolveCombat(kCombatResults);
            bResult = true;
        }
    }
    return bResult;
}

// Linux XP2 RVA 0x28ccc20
bool Manager::TestPriorityTargetAttackInto(const Unit::Instance* pkAttacker, const PlotCoord& kLocation) {
    if (pkAttacker->GetAttacksRemaining() <= 0) return false;
    auto* district = GetEnemyDistrict(kLocation, pkAttacker->GetOwner());
    if (district && district->IsDefensible()) return false;
    uint uiFlags = MUST_BE_AT_WAR | CAN_BE_NON_COMBAT | BYPASS_COMBAT_UNIT;
    if (!Rules::Combat::Get().CanAttackDomain(pkAttacker, DomainTypes::DOMAIN_AIR, 0)) uiFlags |= 0x10;
    auto* defender = GetBestDefender(kLocation, PlayerTypes::NO_PLAYER, pkAttacker->GetOwner(), pkAttacker, uiFlags);
    if (!defender || defender->IsCombat()) return false;
    return Rules::Combat::Get().CanAttackTarget(pkAttacker, defender, GetCombatType(pkAttacker, defender));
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
    uint options = MUST_BE_AT_WAR;
    if (!Rules::Combat::Get().CanAttackDomain(pkAttacker, DomainTypes::DOMAIN_AIR, 0)) options |= 0x10;
    auto* defender = GetBestDefender(kLocation, PlayerTypes::NO_PLAYER, pkAttacker->GetOwner(), pkAttacker, options);
    if (defender) {
        if (type == CombatTypes::NO_COMBAT) type = GetCombatType(pkAttacker, defender);
        return Rules::Combat::Get().CanAttackTarget(pkAttacker, defender, type);
    }
    return false;
}

// Linux XP2 RVA 0x28cd010
bool Manager::TestRangedAttackInto(const District::Instance* pkAttacker, const PlotCoord& kLocation) {
    const auto* district = GetEnemyDistrict(kLocation, pkAttacker->GetOwner());
    if (district && district->IsDefensible()) return false;
    const auto* pkDefender = GetBestDefender(kLocation, PlayerTypes::NO_PLAYER, pkAttacker, MUST_BE_AT_WAR);
    if (pkDefender) return true;
    return false;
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

// Linux XP2 RVA 0x28cd150
void Manager::AddSupportMembers(Results* pkCombatResults, uint uiOptions) {
    if (pkCombatResults) {
        CombatTypes eCombatType = pkCombatResults->GetType();
        if (eCombatType == CombatTypes::NO_COMBAT) {
            eCombatType = GetCombatTypeFromMembers(*pkCombatResults);
        }

        pkCombatResults->ClearSupportMembers();

        if (eCombatType == CombatTypes::COMBAT_AIR || eCombatType == CombatTypes::COMBAT_ICBM) {
            const Unit::Instance* pkDefendingUnit = pkCombatResults->GetUnit(MEMBER_DEFENDER);
            if (pkCombatResults->GetDistrict(MEMBER_DEFENDER) || !pkDefendingUnit) {
                const Unit::Instance* pkAttacker = pkCombatResults->GetUnit(MEMBER_ATTACKER);
                if (pkAttacker) {
                    PlotCoord kLocation = pkCombatResults->GetLocation();
                    if (!kLocation.IsValid()) {
                        kLocation = pkCombatResults->GetLocation(MEMBER_DEFENDER);
                    }
                    if (kLocation.IsValid()) {
                        if (eCombatType != CombatTypes::COMBAT_ICBM) {
                            Unit::Instance* pkInterceptor = GetBestInterceptor(kLocation, nullptr, PlayerTypes::NO_PLAYER,
                                                                               pkAttacker->GetOwner(), pkAttacker, uiOptions);
                            if (pkInterceptor) {
                                Unit::Operations::Manager::Edit().SetAutomateType(pkInterceptor, UnitAutomateTypes::NO_AUTOMATE);
                                pkCombatResults->SetUnit(MEMBER_INTERCEPTOR, pkInterceptor);
                            }
                        }
                        Unit::Instance* pkAntiAir = GetBestAntiAir(kLocation, nullptr, PlayerTypes::NO_PLAYER,
                                                                   pkAttacker->GetOwner(), pkAttacker, uiOptions);
                        if (pkAntiAir) {
                            pkCombatResults->SetUnit(MEMBER_ANTI_AIR, pkAntiAir);
                        }
                    }
                }
            } else {
                const Unit::Instance* pkAttacker = pkCombatResults->GetUnit(MEMBER_ATTACKER);
                if (pkAttacker) {
                    PlotCoord kLocation = pkCombatResults->GetLocation();
                    if (!kLocation.IsValid()) {
                        kLocation = pkCombatResults->GetLocation(MEMBER_DEFENDER);
                    }
                    if (kLocation.IsValid()) {
                        Unit::Instance* pkInterceptor = GetBestInterceptor(kLocation, pkDefendingUnit, PlayerTypes::NO_PLAYER,
                                                                           pkAttacker->GetOwner(), pkAttacker, uiOptions);
                        if (pkInterceptor) {
                            pkCombatResults->SetUnit(MEMBER_INTERCEPTOR, pkInterceptor);
                        }
                        Unit::Instance* pkAntiAir = GetBestAntiAir(kLocation, pkDefendingUnit, PlayerTypes::NO_PLAYER,
                                                                   pkAttacker->GetOwner(), pkAttacker, uiOptions);
                        if (pkAntiAir) {
                            pkCombatResults->SetUnit(MEMBER_ANTI_AIR, pkAntiAir);
                        }
                    }
                }
            }
        }
    }
}

// Linux XP2 RVA 0x28cdcb0
bool Manager::AirAttackInto(Unit::Instance* pkAttacker, const PlotCoord& kLocation) {
    bool bResult = false;
    bool bDoCombat = false;
    Results kCombatResults;
    kCombatResults.SetLocation(kLocation);
    kCombatResults.SetUnit(MEMBER_ATTACKER, pkAttacker);
    kCombatResults.SetType(CombatTypes::COMBAT_AIR);
    auto* pkDistrictTarget = GetEnemyDistrict(kLocation, pkAttacker->GetOwner());
    if (pkDistrictTarget && pkDistrictTarget->IsDefensible()) {
        kCombatResults.SetDistrict(MEMBER_DEFENDER, pkDistrictTarget);
        AddSupportMembers(&kCombatResults, NO_OPTIONS);
        auto* pkInterceptor = kCombatResults.GetUnit(MEMBER_INTERCEPTOR);
        if (pkInterceptor) {
            Unit::Operations::Manager::Edit().SetAutomateType(pkInterceptor, UnitAutomateTypes::NO_AUTOMATE);
        }
    } else {
        const bool bAttackerIsBomber = pkAttacker->GetBombardCombat() > pkAttacker->GetRangedCombat();
        uint mDefenderFlags = MUST_BE_AT_WAR | CAN_BE_NON_COMBAT;
        if (!Rules::Combat::Get().CanAttackDomain(pkAttacker, DomainTypes::DOMAIN_AIR, 0)) {
            mDefenderFlags |= MUST_NOT_BE_AIR_UNIT;
        }
        auto* pkDefendingUnit = GetBestDefender(kLocation, PlayerTypes::NO_PLAYER, pkAttacker->GetOwner(),
                                                pkAttacker, mDefenderFlags);
        if (pkDefendingUnit) {
            Unit::Operations::Manager::Edit().SetAutomateType(pkDefendingUnit, UnitAutomateTypes::NO_AUTOMATE);
            kCombatResults.SetUnit(MEMBER_DEFENDER, pkDefendingUnit);
        } else if (bAttackerIsBomber) {
            if (pkDistrictTarget) {
                bDoCombat = true;
            } else {
                const auto* pkPlot = Context::Globals::GetMap()->GetPlot(kLocation);
                if (pkPlot->GetImprovementType() != ImprovementTypes::NO_IMPROVEMENT && !pkPlot->IsImprovementPillaged()) {
                    bDoCombat = true;
                }
            }
        }
        AddSupportMembers(&kCombatResults, NO_OPTIONS);
        auto* pkInterceptor = kCombatResults.GetUnit(MEMBER_INTERCEPTOR);
        if (pkInterceptor) {
            Unit::Operations::Manager::Edit().SetAutomateType(pkInterceptor, UnitAutomateTypes::NO_AUTOMATE);
        }
    }
    if (GenerateCombatResults(&kCombatResults, false, true)) {
        bDoCombat = true;
    }
    if (bDoCombat) {
        ResolveCombat(kCombatResults);
        bResult = true;
    }
    return bResult;
}

// Linux XP2 RVA 0x28ce200
bool Manager::AirAttackInto(Unit::Instance* pkUnit, int iX, int iY) {
    return AirAttackInto(pkUnit, PlotCoord(iX, iY));
}

// Linux XP2 RVA 0x28ce230
bool Manager::AirAttackInto(Unit::Instance* pkUnit, const Map::Plot::Instance* pkPlot) {
    return pkPlot && AirAttackInto(pkUnit, pkPlot->GetLocation());
}

// Linux XP2 RVA 0x28ce260
bool Manager::TestAirAttackInto(const Unit::Instance* pkAttacker, const PlotCoord& kLocation) {
    if (pkAttacker->GetAttacksRemaining() <= 0) return false;
    const auto& diplomacy = Context::Globals::GetPlayer(pkAttacker->GetOwner()).GetDiplomacy();
    auto* district = GetEnemyDefensibleDistrict(kLocation, pkAttacker->GetOwner());
    if (district != nullptr && district->IsComplete() && !diplomacy.AreTeamsFriendly(district->GetOwner())) {
        if (Rules::Combat::Get().CanAttackTarget(pkAttacker, district, GetCombatType(pkAttacker, district))) {
            return true;
        }
    }

    auto* defender = GetBestDefender(kLocation, PlayerTypes::NO_PLAYER, pkAttacker->GetOwner(), pkAttacker, CAN_BE_NON_COMBAT);
    if (defender != nullptr) {
        if (!diplomacy.AreTeamsFriendly(defender->GetOwner())) {
            return Rules::Combat::Get().CanAttackTarget(pkAttacker, defender, GetCombatType(pkAttacker, defender));
        }
        return false;
    }

    return Rules::Combat::Get().CanAirPillage(pkAttacker, 0, kLocation);
}

// Linux XP2 RVA 0x28ce3a0
bool Manager::TestAirAttackInto(const Unit::Instance* pkUnit, int iX, int iY) {
    return TestAirAttackInto(pkUnit, PlotCoord(iX, iY));
}

// Linux XP2 RVA 0x28ce3d0
bool Manager::TestAirAttackInto(const Unit::Instance* pkUnit, const Map::Plot::Instance* pkPlot) {
    return pkPlot && TestAirAttackInto(pkUnit, pkPlot->GetLocation());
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
    bool bResult = false;
    bool bDoCombat = false;
    Results kCombatResults;

    kCombatResults.SetLocation(kTargetLocation);
    kCombatResults.SetAltSourceLocation(kSourceLocation);
    kCombatResults.SetDistrict(MEMBER_ATTACKER, pkDistrict);
    kCombatResults.SetWMDType(eWMD);
    kCombatResults.SetType(CombatTypes::COMBAT_ICBM);

    Unit::Instance* pkAntiAir = GetBestAntiAir(kTargetLocation, nullptr, PlayerTypes::NO_PLAYER,
                                               pkDistrict->GetOwner(), pkDistrict, NO_OPTIONS);
    if (pkAntiAir) {
        kCombatResults.SetUnit(MEMBER_ANTI_AIR, pkAntiAir);
    }

    if (GenerateCombatResults(&kCombatResults, false, true)) {
        bDoCombat = true;
    }

    if (bDoCombat) {
        ResolveCombat(kCombatResults);
        bResult = true;
    }
    return bResult;
}

// Linux XP2 RVA 0x28ce960
bool Manager::WMDStrikeInto(Unit::Instance* pkUnit, int iX, int iY, WMDTypes eWMD) {
    return WMDStrikeInto(pkUnit, PlotCoord(iX, iY), eWMD);
}

// Linux XP2 RVA 0x28ce990
bool Manager::WMDStrikeInto(Unit::Instance* pkUnit, const Map::Plot::Instance* pkPlot, WMDTypes eWMD) {
    return pkPlot && WMDStrikeInto(pkUnit, pkPlot->GetLocation(), eWMD);
}

// Linux XP2 RVA 0x28ce9d0
bool Manager::IsEnemyAt(const Unit::Instance* pkAttacker, const PlotCoord& kLocation) {
    const auto* pkDefender = GetBestDefender(kLocation, PlayerTypes::NO_PLAYER, pkAttacker->GetOwner(),
                                             pkAttacker, MUST_BE_AT_WAR | CAN_SEE_PLOT);
    if (pkDefender) {
        if (pkDefender->GetDomain() != DomainTypes::DOMAIN_AIR ||
            pkDefender->GetActivityType() == UnitActivityTypes::ACTIVITY_INTERCEPT) {
            return true;
        }
    }

    const auto* pkDistrict = GetEnemyDistrict(kLocation, pkAttacker->GetOwner());
    if (pkDistrict) {
        return pkDistrict->IsCityCenter() ||
            (!pkDistrict->HasMaxDamage() && pkDistrict->IsComplete() && !pkDistrict->IsPillaged());
    }
    return false;
}

// Linux XP2 RVA 0x28ceac0
bool Manager::IsEnemyAt(const Unit::Instance* pkUnit, const Map::Plot::Instance* pkPlot) {
    if (!pkPlot) return false;
    const int x = pkPlot->GetX();
    return IsEnemyAt(pkUnit, x, pkPlot->GetY());
}

// Linux XP2 RVA 0x28ceb00
bool Manager::IsEnemyOrZOC(PlayerTypes ePlayer, const PlotCoord& kLocation) {
    const auto* pkDefender = GetBestDefender(kLocation, PlayerTypes::NO_PLAYER, ePlayer, nullptr, MUST_BE_AT_WAR);
    if (pkDefender) return true;

    const auto* pkPlot = Map::GetInstance().GetPlot(kLocation);
    const DomainTypes eDomain = pkPlot->IsWater() ? DomainTypes::DOMAIN_SEA : DomainTypes::DOMAIN_LAND;
    if (Rules::Movement::Get().IsInEnemyZOC(ePlayer, eDomain, ReligionTypes::NO_RELIGION,
                                            LayeredPlotCoord(kLocation, 0), nullptr, false)) {
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x28ceba0
uint Manager::GetDefenderCount(const PlotCoord& kLocation, PlayerTypes eDefendingPlayer, bool bIncludeReligious) {
    uint count = 0;
    if (kLocation.IsValid()) {
        const auto& units = Map::GetInstance().GetUnits();
        for (int layer = 0; layer < units.GetLayerCount(); ++layer) {
            const auto& ids = units.GetUnitsByIndex(kLocation, layer);
            for (auto it = ids.begin(); it != ids.end(); ++it) {
                const auto* unit = Unit::CManager::GetUnit(*it);
                if (unit && !unit->IsDelayedDeath() &&
                    (unit->IsCombat() || (bIncludeReligious && unit->GetReligion().GetReligiousStrength() > 0)))
                    ++count;
            }
        }
    }
    return count;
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
                        .GetHiddenVisibilityLayerID(static_cast<HiddenVisibilityTypes>(0)))) {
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

// Linux XP2 RVA 0x28c9e70
Unit::Instance* Manager::GetBestDefender(const PlotCoord& kLocation, PlayerTypes eDefendingPlayer,
        PlayerTypes eAttackingPlayer, const Unit::Instance* pkAttackingUnit, uint uiOptions) {
    const auto* pkMap = Context::Globals::GetMap();
    Unit::Instance* pkBestUnit = nullptr;
    bool bCanBypassCombatUnits = false;
    uint uiLayerID = 0;
    if (pkAttackingUnit) {
        bCanBypassCombatUnits = pkAttackingUnit->GetCombatModifiers().CanBypassCombatUnits();
        uiLayerID = pkAttackingUnit->GetLocationLayer();
    }
    const auto& kPlotUnits = pkMap->GetUnits().GetUnits(kLocation, uiLayerID);
    const auto* pkAttackingPlayerVis = (eAttackingPlayer != PlayerTypes::NO_PLAYER)
        ? &Context::Globals::GetPlayerVisibility(eAttackingPlayer) : nullptr;
    for (auto itr = kPlotUnits.begin(); itr != kPlotUnits.end(); ++itr) {
        auto* pkLoopUnit = Unit::CManager::EditUnit(*itr);
        if (pkLoopUnit && !pkLoopUnit->IsDelayedDeath()) {
            if (eDefendingPlayer == PlayerTypes::NO_PLAYER || pkLoopUnit->GetOwner() == eDefendingPlayer) {
                if (pkLoopUnit->GetOwner() != eAttackingPlayer) {
                    if (!(uiOptions & MUST_BE_AT_WAR) || eAttackingPlayer == PlayerTypes::NO_PLAYER ||
                        IsEnemy(pkLoopUnit->GetOwner(), eAttackingPlayer)) {
                        if (((uiOptions & CAN_BE_NON_COMBAT) || !pkLoopUnit ||
                             ((uiOptions & BYPASS_COMBAT_UNIT) && bCanBypassCombatUnits) ||
                             pkLoopUnit->IsCombat()) && pkLoopUnit != pkAttackingUnit) {
                            if (!pkAttackingPlayerVis || IsUnitVisible(eAttackingPlayer, pkLoopUnit, uiOptions)) {
                                if (!(uiOptions & MUST_BE_ABLE_TO_MOVE) || (pkLoopUnit->CanMove() && !pkLoopUnit->IsCargo())) {
                                    if (!(uiOptions & MUST_NOT_BE_AIR_UNIT) ||
                                        pkLoopUnit->GetDomain() != DomainTypes::DOMAIN_AIR) {
                                        if (pkAttackingUnit) {
                                            if (pkAttackingUnit->GetReligion().GetReligiousStrength() > 0 &&
                                                pkLoopUnit->GetReligion().GetReligiousStrength() > 0) {
                                                pkBestUnit = pkLoopUnit;
                                                break;
                                            }
                                            if ((uiOptions & BYPASS_COMBAT_UNIT) && bCanBypassCombatUnits) {
                                                if (pkLoopUnit->GetFormationClass() == FormationClassTypes::FORMATION_CLASS_SUPPORT ||
                                                    (pkLoopUnit->IsEmbarked() &&
                                                     !pkLoopUnit->GetCombatModifiers().CanFightWhileEmbarked())) {
                                                    pkBestUnit = pkLoopUnit;
                                                    break;
                                                }
                                            }
                                        }
                                        if (Rules::Combat::Get().IsBetterDefenderThan(pkLoopUnit, pkBestUnit, pkAttackingUnit)) {
                                            pkBestUnit = pkLoopUnit;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return pkBestUnit;
}

// Linux XP2 RVA 0x28cc7e0
Unit::Instance* Manager::GetBestDefender(const PlotCoord& kLocation, PlayerTypes eDefendingPlayer,
        const District::Instance* pkAttackingDistrict, uint uiOptions) {
    const auto* pkMap = Context::Globals::GetMap();
    const auto& kPlotUnits = pkMap->GetUnits().GetUnits(kLocation, uint{0});
    Unit::Instance* pkBestUnit = nullptr;
    const PlayerTypes eAttackingPlayer = pkAttackingDistrict ? pkAttackingDistrict->GetOwner() : PlayerTypes::NO_PLAYER;
    const auto* pkAttackingPlayerVis = (eAttackingPlayer != PlayerTypes::NO_PLAYER)
        ? &Context::Globals::GetPlayerVisibility(eAttackingPlayer) : nullptr;
    for (auto itr = kPlotUnits.begin(); itr != kPlotUnits.end(); ++itr) {
        auto* pkLoopUnit = Unit::CManager::EditUnit(*itr);
        if (pkLoopUnit && !pkLoopUnit->IsDelayedDeath()) {
            if (eDefendingPlayer == PlayerTypes::NO_PLAYER || pkLoopUnit->GetOwner() == eDefendingPlayer) {
                if (pkLoopUnit->GetOwner() != eAttackingPlayer) {
                    if (!(uiOptions & MUST_BE_AT_WAR) || eAttackingPlayer == PlayerTypes::NO_PLAYER ||
                        IsEnemy(pkLoopUnit->GetOwner(), eAttackingPlayer)) {
                        if ((uiOptions & CAN_BE_NON_COMBAT) || !pkLoopUnit || pkLoopUnit->IsCombat()) {
                            if (!pkAttackingPlayerVis || pkAttackingPlayerVis->IsVisible(pkLoopUnit)) {
                                if (!(uiOptions & MUST_BE_ABLE_TO_MOVE) || (pkLoopUnit->CanMove() && !pkLoopUnit->IsCargo())) {
                                    if (Rules::Combat::Get().IsBetterDefenderThan(pkLoopUnit, pkBestUnit, pkAttackingDistrict)) {
                                        pkBestUnit = pkLoopUnit;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return pkBestUnit;
}

// Linux XP2 RVA 0x28cd470
Unit::Instance* Manager::GetBestInterceptor(const PlotCoord& kLocation, const Unit::Instance* pkDefender,
        PlayerTypes eDefendingPlayer, PlayerTypes eAttackingPlayer, const Unit::Instance* pkAttacker,
        uint uiOptions) {
    const auto* map = Context::Globals::GetMap();
    const uint layer = pkAttacker ? pkAttacker->GetLocationLayer() : 0;
    const auto& units = map->GetUnits().GetUnits(kLocation, layer);
    Unit::Instance* best = nullptr;
    const auto* visibility = eAttackingPlayer != PlayerTypes::NO_PLAYER && (uiOptions & USE_ATTACKER_VISIBLITY)
        ? &Context::Globals::GetPlayerVisibility(eAttackingPlayer) : nullptr;
    for (auto it = units.begin(); it != units.end(); ++it) {
        auto* unit = Unit::CManager::EditUnit(*it);
        if (unit && !unit->IsDelayedDeath() && unit->GetOwner() != eAttackingPlayer) {
            if (unit->GetDomain() == DomainTypes::DOMAIN_AIR) {
                if (unit->GetActivityType() == UnitActivityTypes::ACTIVITY_INTERCEPT) {
                    if (eDefendingPlayer == PlayerTypes::NO_PLAYER || unit->GetOwner() == eDefendingPlayer) {
                        if (!(uiOptions & MUST_BE_AT_WAR) || eAttackingPlayer == PlayerTypes::NO_PLAYER || IsEnemy(unit->GetOwner(), eAttackingPlayer)) {
                            if (((uiOptions & CAN_BE_NON_COMBAT) || unit->IsCombat()) && unit != pkAttacker) {
                                if (!visibility || visibility->IsVisible(unit)) {
                                    if (!(uiOptions & MUST_BE_ABLE_TO_MOVE) || (unit->CanMove() && !unit->IsCargo())) {
                                        if (Rules::Combat::Get().IsBetterInterceptorThan(unit, best, pkAttacker)) {
                                            if (pkDefender != unit) best = unit;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (!best) {
        for (int i = 0; i < 6; ++i) {
            const auto& adjacentUnits = map->GetUnits().GetUnits(
                map->GetAdjacentPlotLocation(kLocation, static_cast<DirectionTypes>(i)), layer);
            for (auto it = adjacentUnits.begin(); it != adjacentUnits.end(); ++it) {
                auto* unit = Unit::CManager::EditUnit(*it);
                if (unit && !unit->IsDelayedDeath() && unit->GetOwner() != eAttackingPlayer) {
                    if (unit->GetDomain() == DomainTypes::DOMAIN_AIR) {
                        if (unit->GetActivityType() == UnitActivityTypes::ACTIVITY_INTERCEPT) {
                            if (eDefendingPlayer == PlayerTypes::NO_PLAYER || unit->GetOwner() == eDefendingPlayer) {
                                if (!(uiOptions & MUST_BE_AT_WAR) || eAttackingPlayer == PlayerTypes::NO_PLAYER || IsEnemy(unit->GetOwner(), eAttackingPlayer)) {
                                    if (((uiOptions & CAN_BE_NON_COMBAT) || unit->IsCombat()) && unit != pkAttacker) {
                                        if (!visibility || visibility->IsVisible(unit)) {
                                            if (!(uiOptions & MUST_BE_ABLE_TO_MOVE) || (unit->CanMove() && !unit->IsCargo())) {
                                                if (Rules::Combat::Get().IsBetterInterceptorThan(unit, best, pkAttacker)) {
                                                    if (pkDefender != unit) best = unit;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return best;
}

// Linux XP2 RVA 0x28cd8b0
Unit::Instance* Manager::GetBestAntiAir(const PlotCoord& kLocation, const Unit::Instance* pkDefender,
        PlayerTypes eDefendingPlayer, PlayerTypes eAttackingPlayer, const Unit::Instance* pkAttacker,
        uint uiOptions) {
    const auto* pkMap = Context::Globals::GetMap();
    const uint uiLayerID = pkAttacker ? pkAttacker->GetLocationLayer() : 0;
    const auto& kPlotUnits = pkMap->GetUnits().GetUnits(kLocation, uiLayerID);
    Unit::Instance* pkBestUnit = nullptr;
    const auto* pkAttackingPlayerVis = eAttackingPlayer != PlayerTypes::NO_PLAYER && (uiOptions & USE_ATTACKER_VISIBLITY)
        ? &Context::Globals::GetPlayerVisibility(eAttackingPlayer) : nullptr;
    for (auto itr = kPlotUnits.begin(); itr != kPlotUnits.end(); ++itr) {
        auto* pkLoopUnit = Unit::CManager::EditUnit(*itr);
        if (pkLoopUnit && !pkLoopUnit->IsDelayedDeath() && pkLoopUnit->GetOwner() != eAttackingPlayer) {
            if (pkLoopUnit->GetDefinition()->GetAntiAirCombat() > 0 &&
                (!pkLoopUnit->IsEmbarked() || pkLoopUnit->GetCombatModifiers().CanFightWhileEmbarked())) {
                if (eDefendingPlayer == PlayerTypes::NO_PLAYER || pkLoopUnit->GetOwner() == eDefendingPlayer) {
                    if (!(uiOptions & MUST_BE_AT_WAR) || eAttackingPlayer == PlayerTypes::NO_PLAYER ||
                        IsEnemy(pkLoopUnit->GetOwner(), eAttackingPlayer)) {
                        if (!pkAttackingPlayerVis || pkAttackingPlayerVis->IsVisible(pkLoopUnit)) {
                            if (!(uiOptions & MUST_BE_ABLE_TO_MOVE) || (pkLoopUnit->CanMove() && !pkLoopUnit->IsCargo())) {
                                if (Rules::Combat::Get().IsBetterAntiAirThan(pkLoopUnit, pkBestUnit, pkAttacker)) {
                                    if (pkLoopUnit != pkDefender) pkBestUnit = pkLoopUnit;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (!pkBestUnit) {
        for (int i = 0; i < 6; ++i) {
            const auto& kAdjacentUnits = pkMap->GetUnits().GetUnits(
                pkMap->GetAdjacentPlotLocation(kLocation, static_cast<DirectionTypes>(i)), uiLayerID);
            for (auto itr = kAdjacentUnits.begin(); itr != kAdjacentUnits.end(); ++itr) {
                auto* pkLoopUnit = Unit::CManager::EditUnit(*itr);
                if (pkLoopUnit && !pkLoopUnit->IsDelayedDeath() && pkLoopUnit->GetOwner() != eAttackingPlayer) {
                    if (pkLoopUnit->GetDefinition()->GetAntiAirCombat() > 0 &&
                        (!pkLoopUnit->IsEmbarked() || pkLoopUnit->GetCombatModifiers().CanFightWhileEmbarked())) {
                        if (eDefendingPlayer == PlayerTypes::NO_PLAYER || pkLoopUnit->GetOwner() == eDefendingPlayer) {
                            if (!(uiOptions & MUST_BE_AT_WAR) || eAttackingPlayer == PlayerTypes::NO_PLAYER ||
                                IsEnemy(pkLoopUnit->GetOwner(), eAttackingPlayer)) {
                                if (!pkAttackingPlayerVis || pkAttackingPlayerVis->IsVisible(pkLoopUnit)) {
                                    if (!(uiOptions & MUST_BE_ABLE_TO_MOVE) || (pkLoopUnit->CanMove() && !pkLoopUnit->IsCargo())) {
                                        if (Rules::Combat::Get().IsBetterAntiAirThan(pkLoopUnit, pkBestUnit, pkAttacker)) {
                                            if (pkLoopUnit != pkDefender) pkBestUnit = pkLoopUnit;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return pkBestUnit;
}

// Linux XP2 RVA 0x28ce5f0
Unit::Instance* Manager::GetBestAntiAir(const PlotCoord& kLocation, const Unit::Instance* pkDefender,
        PlayerTypes eDefendingPlayer, PlayerTypes eAttackingPlayer, const District::Instance* pkAttacker,
        uint uiOptions) {
    const auto* pkMap = Context::Globals::GetMap();
    const auto& kPlotUnits = pkMap->GetUnits().GetUnits(kLocation, uint{0});
    Unit::Instance* pkBestUnit = nullptr;
    const auto* pkAttackingPlayerVis = eAttackingPlayer != PlayerTypes::NO_PLAYER && (uiOptions & USE_ATTACKER_VISIBLITY)
        ? &Context::Globals::GetPlayerVisibility(eAttackingPlayer) : nullptr;
    for (auto itr = kPlotUnits.begin(); itr != kPlotUnits.end(); ++itr) {
        auto* pkLoopUnit = Unit::CManager::EditUnit(*itr);
        if (pkLoopUnit && !pkLoopUnit->IsDelayedDeath() && pkLoopUnit->GetOwner() != eAttackingPlayer) {
            if (pkLoopUnit->GetDefinition()->GetAntiAirCombat() > 0) {
                if (eDefendingPlayer == PlayerTypes::NO_PLAYER || pkLoopUnit->GetOwner() == eDefendingPlayer) {
                    if (!(uiOptions & MUST_BE_AT_WAR) || eAttackingPlayer == PlayerTypes::NO_PLAYER ||
                        IsEnemy(pkLoopUnit->GetOwner(), eAttackingPlayer)) {
                        if (!pkAttackingPlayerVis || pkAttackingPlayerVis->IsVisible(pkLoopUnit)) {
                            if (!(uiOptions & MUST_BE_ABLE_TO_MOVE) || (pkLoopUnit->CanMove() && !pkLoopUnit->IsCargo())) {
                                if (Rules::Combat::Get().IsBetterAntiAirThan(pkLoopUnit, pkBestUnit, pkAttacker)) {
                                    pkBestUnit = pkLoopUnit;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (!pkBestUnit) {
        for (int i = 0; i < 6; ++i) {
            const auto& kAdjacentUnits = pkMap->GetUnits().GetUnits(
                pkMap->GetAdjacentPlotLocation(kLocation, static_cast<DirectionTypes>(i)), uint{0});
            for (auto itr = kAdjacentUnits.begin(); itr != kAdjacentUnits.end(); ++itr) {
                auto* pkLoopUnit = Unit::CManager::EditUnit(*itr);
                if (pkLoopUnit && !pkLoopUnit->IsDelayedDeath() && pkLoopUnit->GetOwner() != eAttackingPlayer) {
                    if (pkLoopUnit->GetDefinition()->GetAntiAirCombat() > 0) {
                        if (eDefendingPlayer == PlayerTypes::NO_PLAYER || pkLoopUnit->GetOwner() == eDefendingPlayer) {
                            if (!(uiOptions & MUST_BE_AT_WAR) || eAttackingPlayer == PlayerTypes::NO_PLAYER ||
                                IsEnemy(pkLoopUnit->GetOwner(), eAttackingPlayer)) {
                                if (!pkAttackingPlayerVis || pkAttackingPlayerVis->IsVisible(pkLoopUnit)) {
                                    if (!(uiOptions & MUST_BE_ABLE_TO_MOVE) || (pkLoopUnit->CanMove() && !pkLoopUnit->IsCargo())) {
                                        if (Rules::Combat::Get().IsBetterAntiAirThan(pkLoopUnit, pkBestUnit, pkAttacker)) {
                                            pkBestUnit = pkLoopUnit;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return pkBestUnit;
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
    Unit::Instance* pkBestUnit = nullptr;
    const auto* pkAttackingPlayerVis = (eAttackingPlayer != PlayerTypes::NO_PLAYER)
        ? &Context::Globals::GetPlayerVisibility(eAttackingPlayer) : nullptr;
    for (auto itr = kPlotUnits.begin(); itr != kPlotUnits.end(); ++itr) {
        auto* pkLoopUnit = Unit::CManager::EditUnit(*itr);
        if (pkLoopUnit && !pkLoopUnit->IsDelayedDeath()) {
            if (pkLoopUnit->GetOwner() != eAttackingPlayer &&
                (eDefendingPlayer == PlayerTypes::NO_PLAYER || pkLoopUnit->GetOwner() == eDefendingPlayer)) {
                if ((uiOptions & CAN_BE_NON_COMBAT) || !pkLoopUnit || pkLoopUnit->IsCombat()) {
                    if (!pkAttackingPlayerVis || pkAttackingPlayerVis->IsVisible(pkLoopUnit)) {
                        if (!(uiOptions & MUST_BE_ABLE_TO_MOVE) || (pkLoopUnit->CanMove() && !pkLoopUnit->IsCargo())) {
                            if (Rules::Combat::Get().IsBetterReligiousDefenderThan(pkLoopUnit, pkBestUnit, pkAttacker)) {
                                pkBestUnit = pkLoopUnit;
                            }
                        }
                    }
                }
            }
        }
    }
    return pkBestUnit;
}

// Linux XP2 RVA 0x28c9d30
Unit::Instance* Manager::GetBestReligiousDefender(const PlotCoord& kLocation, PlayerTypes eDefendingPlayer,
        PlayerTypes eAttackingPlayer, const Unit::Instance* pkAttacker, uint uiOptions) {
    const uint layer = pkAttacker ? pkAttacker->GetLocationLayer() : 3;
    const auto& units = Map::GetInstance().GetUnits().GetUnits(kLocation, layer);
    return GetBestReligiousDefender(units, eDefendingPlayer, eAttackingPlayer, pkAttacker, uiOptions);
}

// Linux XP2 RVA 0x28cf040
bool Manager::IsEnemyCity(const PlotCoord& kLocation, PlayerTypes ePlayer) {
    const auto city = Context::Globals::GetMap()->GetCities().GetCity(kLocation);
    if (city.IsValid()) return IsEnemy(city.GetOwner(), ePlayer);
    return false;
}

// Linux XP2 RVA 0x28cf0a0
bool Manager::IsEnemyDefensibleDistrict(const PlotCoord& kLocation, PlayerTypes ePlayer) {
    if (!kLocation.IsValid() || ePlayer == PlayerTypes::NO_PLAYER) return false;
    const auto* district = GetEnemyDistrict(kLocation, ePlayer);
    return district && district->IsDefensible();
}

// Linux XP2 RVA 0x28cc4c0
District::Instance* Manager::GetEnemyDistrict(const PlotCoord& kLocation, PlayerTypes ePlayer) {
    if (!kLocation.IsValid()) return nullptr;
    const auto id = Context::Globals::GetMap()->GetCities().GetCityAttributes(kLocation).GetDistrict();
    if (!id.IsValid() || !IsEnemy(id.GetOwner(), ePlayer)) return nullptr;
    return City::CManager::EditDistrict(id);
}

// Linux XP2 RVA 0x28c9da0
District::Instance* Manager::GetEnemyDefensibleDistrict(const PlotCoord& kLocation, PlayerTypes ePlayer) {
    auto* district = GetEnemyDistrict(kLocation, ePlayer);
    if (district) {
        if (district->IsDefensible()) return district;
    }
    return nullptr;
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

// Linux XP2 RVA 0x28cedd0
bool Manager::IsEnemy(PlayerTypes ePlayer1, PlayerTypes ePlayer2) {
    return Context::Globals::GetPlayer(ePlayer1).IsAtWarWith(ePlayer2);
}

// Linux XP2 RVA 0x28ccce0
CombatTypes Manager::GetCombatType(const Unit::Instance* pkAttacker, const Unit::Instance* pkDefender) {
    if (pkAttacker) {
        if (pkAttacker->GetDomain() == DomainTypes::DOMAIN_AIR) return CombatTypes::COMBAT_AIR;
        if (pkDefender) {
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
    }
    return CombatTypes::NO_COMBAT;
}

// Linux XP2 RVA 0x28ccf20
CombatTypes Manager::GetCombatType(const Unit::Instance* pkAttacker, const District::Instance* pkDefender) {
    if (pkAttacker) {
        if (pkAttacker->GetDomain() == DomainTypes::DOMAIN_AIR) return CombatTypes::COMBAT_AIR;
        if (pkDefender) {
            if (pkAttacker->GetRangedCombat() > 0 && pkAttacker->GetRangedCombat() > pkAttacker->GetBombardCombat() &&
                pkAttacker->GetRangedCombat() > pkAttacker->GetCombat(false))
                return CombatTypes::COMBAT_RANGED;
            if (pkAttacker->GetBombardCombat() > 0 && pkAttacker->GetBombardCombat() > pkAttacker->GetRangedCombat() &&
                pkAttacker->GetBombardCombat() > pkAttacker->GetCombat(false))
                return CombatTypes::COMBAT_BOMBARD;
            if (pkAttacker->GetReligion().GetReligiousStrength() > 0) return CombatTypes::COMBAT_RELIGIOUS;
            return CombatTypes::COMBAT_MELEE;
        }
    }
    return CombatTypes::NO_COMBAT;
}

// Linux XP2 RVA 0x28cf160
CombatTypes Manager::GetCombatType(const District::Instance* pkAttacker, const Unit::Instance* pkDefender) {
    CombatTypes type = CombatTypes::NO_COMBAT;
    if (pkAttacker && pkAttacker->CanAttack() && pkAttacker->GetAttackRange() > 0)
        type = CombatTypes::COMBAT_RANGED;
    return type;
}

// Linux XP2 RVA 0x28cd390
CombatTypes Manager::GetCombatTypeFromMembers(Results& kCombatResults) {
    CombatTypes eType = CombatTypes::NO_COMBAT;
    const auto * pkUnitAttacker = kCombatResults.GetUnit(MEMBER_ATTACKER);
    if (pkUnitAttacker) {
        if (pkUnitAttacker->GetDomain() == DomainTypes::DOMAIN_AIR) {
            eType = CombatTypes::COMBAT_AIR;
        } else if (kCombatResults.GetWMDType() != WMDTypes::NO_WMD) {
            eType = CombatTypes::COMBAT_ICBM;
        } else {
            const auto * pkUnitDefender = kCombatResults.GetUnit(MEMBER_DEFENDER);
            if (pkUnitDefender) {
                eType = GetCombatType(pkUnitAttacker, pkUnitDefender);
            } else {
                const auto * pkDistrictDefender = kCombatResults.GetDistrict(MEMBER_DEFENDER);
                if (pkDistrictDefender) {
                    eType = GetCombatType(pkUnitAttacker, pkDistrictDefender);
                }
            }
        }
    } else {
        const auto * pkDistrictAttacker = kCombatResults.GetDistrict(MEMBER_ATTACKER);
        if (pkDistrictAttacker) {
            if (kCombatResults.GetWMDType() != WMDTypes::NO_WMD) {
                eType = CombatTypes::COMBAT_ICBM;
            } else {
                const auto * pkUnitDefender = kCombatResults.GetUnit(MEMBER_DEFENDER);
                eType = GetCombatType(pkDistrictAttacker, pkUnitDefender);
            }
        }
    }
    return eType;
}

// Linux XP2 RVA 0x28cf1a0
void Manager::SetCombatTypeFromMembers(Results* pkCombatResults) {
    if (pkCombatResults) pkCombatResults->SetType(GetCombatTypeFromMembers(*pkCombatResults));
}

} // namespace GameCore::Combat

// XP2 keeps the unwind path through FreeLinearBlock in the local
// cityPopulation vector destructor (0x28df910).

namespace GameCore::Combat {

// Linux XP2 RVA 0x28cdef0
bool Manager::GenerateCombatResults(Results* pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults) {
    if (pkCombatResults) {
        bool bReturn = false;
        if (pkCombatResults->GetType() == CombatTypes::NO_COMBAT)
            SetCombatTypeFromMembers(pkCombatResults);
        switch (pkCombatResults->GetType()) {
        case CombatTypes::COMBAT_MELEE:
            bReturn = GenerateMeleeCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
            break;
        case CombatTypes::COMBAT_RANGED:
            bReturn = GenerateRangedCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
            break;
        case CombatTypes::COMBAT_BOMBARD:
            bReturn = GenerateBombardCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
            break;
        case CombatTypes::COMBAT_AIR:
            bReturn = GenerateAirCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
            break;
        case CombatTypes::COMBAT_ICBM:
            bReturn = GenerateICBMCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
            break;
        case CombatTypes::COMBAT_RELIGIOUS:
            bReturn = GenerateReligiousCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
            break;
        default: break;
        }
        CombatMemberTypes combatTypes[] = {
            MEMBER_ATTACKER, MEMBER_DEFENDER, MEMBER_INTERCEPTOR, MEMBER_ANTI_AIR
        };
        for (CombatMemberTypes eCombatType : combatTypes) {
            Member* pMember = pkCombatResults->EditCombatMember(eCombatType);
            if (pMember && pMember->IsUnit()) {
                if (pMember->GetFinalDamageTo() >= pMember->GetMaxHitPoints()) {
                    const auto* pUnit = Unit::CManager::GetUnit(pMember->GetUnitID());
                    if (pUnit) {
                        const auto& RetreatDefinitions = Definitions::GetUnitRetreat_XP1Definitions();
                        const auto& UnitDefs = Definitions::GetUnitDefinitions();
                        const auto* pUnitDef = UnitDefs.At(static_cast<uint>(pUnit->GetType()));
                        if (pUnitDef) {
                            for (const auto* pDef : RetreatDefinitions) {
                                if (pDef->GetUnitTypeHash() == pUnitDef->GetTypeHash()) {
                                    pMember->SetFlag(Member::FLAG_WOULD_HAVE_DIED, true);
                                    if (FindRetreatWhenKilledPlot(pUnit, true).IsValid()) {
                                        int overkill = pMember->GetDamageTo() + pUnit->GetDamage() - pMember->GetMaxHitPoints();
                                        pMember->SetDamageTo(pMember->GetDamageTo() - overkill - 1);
                                        pMember->SetFinalDamageTo(pMember->GetMaxHitPoints() - 1);
                                        for (CombatMemberTypes eOtherCombatType : combatTypes) {
                                            if (eCombatType != eOtherCombatType &&
                                                pkCombatResults->EditCombatMember(eOtherCombatType)->IsValid()) {
                                                // XP2 subtracts overkill again after reading the updated damage.
                                                pkCombatResults->EditCombatMember(eOtherCombatType)->SetDamageFrom(
                                                    pMember->GetDamageTo() - overkill - 1);
                                                break;
                                            }
                                        }
                                    }
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }
        return bReturn;
    }
    return false;
}

// Linux XP2 RVA 0x28cf1c0
bool Manager::GenerateMeleeCombatResults(Results* pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults) {
    if (pkCombatResults) {
        switch (pkCombatResults->GetVersusType()) {
        case CombatVersusTypes::COMBAT_UNIT_VS_UNIT:
            return GenerateMeleeUnitVsUnitCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
        case CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT:
            return GenerateMeleeUnitVsDistrictCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
        default: break;
        }
    }
    return false;
}

// Linux XP2 RVA 0x28cf960
bool Manager::GenerateMeleeUnitVsUnitCombatResults(Results* pkCombatResults,
        bool bUseAverageDamage, bool bAbridgedResults) {
    auto* pkAttacker = pkCombatResults->GetUnit(MEMBER_ATTACKER);
    auto* pkDefender = pkCombatResults->GetUnit(MEMBER_DEFENDER);
    auto* pkPlot = Context::Globals::GetMap()->GetPlot(pkCombatResults->GetLocation());
    FixedPoint xReturnValue(0);
    bool bAmphibiousAttack = false;
    if (pkAttacker->IsEmbarked()) {
        if (pkPlot && pkPlot->IsCoastalLand(-1)) {
            bAmphibiousAttack = true;
        }
    }

    FixedPoint xAttackerStrength(pkAttacker->GetCombat(bAmphibiousAttack));
    FixedPoint xDefenderStrength(pkDefender->GetCombat(false));
    FixedPoint xAttackerStrengthModifier(0);
    FixedPoint xDefenseStrengthModifier(0);
    int iDamageToDefender = 0;
    int iDamageToAttacker = 0;
    int iTotalDamageToDefender = 0;
    int iTotalDamageToAttacker = 0;
    bool bUnitCapture = false;
    if (pkDefender->GetFormationClass() == FormationClassTypes::FORMATION_CLASS_CIVILIAN) {
        bUnitCapture = true;
    }

    if (!bUnitCapture) {
        auto* pInstance = Context::Globals::GetGame();
        auto* gameEffects = pInstance->GetGameEffects();
        auto& combatProposals = gameEffects->GetCombatProposals();
        GameEffects::ProposedCombat combat(pkAttacker, pkDefender, pkPlot,
            CombatTypes::COMBAT_MELEE);
        const auto handle = combatProposals.ProposeCombat(combat);
        if (!bAbridgedResults) {
            xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
                pkCombatResults->GetLocation(), pkDefender, CombatTypes::COMBAT_MELEE, handle,
                pkCombatResults, true);
            xDefenseStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(pkDefender,
                pkPlot, pkAttacker, CombatTypes::COMBAT_MELEE, handle, pkCombatResults,
                MEMBER_DEFENDER);
        } else {
            xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
                pkCombatResults->GetLocation(), pkDefender, CombatTypes::COMBAT_MELEE, handle,
                nullptr, true);
            xDefenseStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(pkDefender,
                pkPlot, pkAttacker, CombatTypes::COMBAT_MELEE, handle, nullptr, MEMBER_DEFENDER);
        }

        iDamageToDefender = Rules::Combat::Get().CalculateUnitVsUnitDamage(xDefenderStrength,
            xDefenseStrengthModifier, xAttackerStrength, xAttackerStrengthModifier,
            bUseAverageDamage);
        if (!pkDefender->IsEmbarked() || pkDefender->GetCombatModifiers().CanFightWhileEmbarked()) {
            iDamageToAttacker = Rules::Combat::Get().CalculateUnitVsUnitDamage(xAttackerStrength,
                xAttackerStrengthModifier, xDefenderStrength, xDefenseStrengthModifier,
                bUseAverageDamage);
        }
        if (pkDefender->GetFormationClass() == FormationClassTypes::FORMATION_CLASS_SUPPORT) {
            iDamageToDefender = Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
        }

        iTotalDamageToDefender = iDamageToDefender + pkDefender->GetDamage();
        iTotalDamageToAttacker = iDamageToAttacker + pkAttacker->GetDamage();
        if (iTotalDamageToDefender >= pkDefender->GetMaxDamage()) {
            const auto* combatReference = combatProposals.GetCombatInfo(handle);
            if (combatReference->CanCaptureCombatUnits() && pkDefender->GetDomain() == pkAttacker->GetDomain()) {
                bUnitCapture = true;
                if (!bAbridgedResults && pkCombatResults != nullptr && !pkDefender->IsBarbarian()) {
                    const int iCaptureChance = Rules::Combat::Get().GetCaptureChance(pkDefender,
                        pkAttacker);
                    auto szString = Localization::Lookup("LOC_COMBAT_PREVIEW_CAPTURE_CHANCE");
                    szString << iCaptureChance;
                    pkCombatResults->AddPreviewText(MEMBER_ATTACKER, Member::OPPONENT, szString);
                }
            }

            if (iTotalDamageToAttacker >= pkAttacker->GetMaxDamage()) {
                const int attackerExcessDamage = iTotalDamageToAttacker - pkAttacker->GetMaxDamage();
                const int defenderExcessDamage = iTotalDamageToDefender - pkDefender->GetMaxDamage();
                if (attackerExcessDamage > defenderExcessDamage) {
                    iDamageToDefender = pkDefender->GetMaxDamage() - pkDefender->GetDamage() - 1;
                    iTotalDamageToDefender = iDamageToDefender + pkDefender->GetDamage();
                } else {
                    iDamageToAttacker = pkAttacker->GetMaxDamage() - pkAttacker->GetDamage() - 1;
                    iTotalDamageToAttacker = iDamageToAttacker + pkAttacker->GetDamage();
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

    int iExperience = Rules::Combat::Get().CalculateExperienceEarned(false, pkAttacker, pkDefender,
        CombatTypes::COMBAT_MELEE, CombatVersusTypes::COMBAT_UNIT_VS_UNIT,
        iTotalDamageToDefender >= Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS(), PlayerTypes::NO_PLAYER);
    pkCombatResults->SetExperience(MEMBER_DEFENDER, iExperience);
    iExperience = Rules::Combat::Get().CalculateExperienceEarned(true, pkAttacker, pkDefender,
        CombatTypes::COMBAT_MELEE, CombatVersusTypes::COMBAT_UNIT_VS_UNIT,
        iTotalDamageToDefender >= Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS(), PlayerTypes::NO_PLAYER);
    pkCombatResults->SetExperience(MEMBER_ATTACKER, iExperience);

    const int iMaxHP = Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
    (void)iMaxHP;

    bool bAdvance = false;
    if (GetDefenderCount(pkCombatResults->GetLocation(), pkDefender->GetOwner(), false) < 2) {
        bAdvance = true;
    }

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
    if (pkAttacker->IsEmbarked()) {
        if (pkPlot && pkPlot->IsCoastalLand(-1)) {
            bAmphibiousAttack = true;
        }
    }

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
    if (!bAbridgedResults) {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, eDefenseType, CombatTypes::COMBAT_MELEE,
            handle, pkCombatResults, true);
        xDefenseStrengthModifier += Rules::Combat::Get().GetDefenseStrengthModifier(
            pkDefender, eDefenseType, pkAttacker, CombatTypes::COMBAT_MELEE, handle,
            pkCombatResults, MEMBER_DEFENDER);
    } else {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, eDefenseType, CombatTypes::COMBAT_MELEE,
            handle, nullptr, true);
        xDefenseStrengthModifier += Rules::Combat::Get().GetDefenseStrengthModifier(
            pkDefender, eDefenseType, pkAttacker, CombatTypes::COMBAT_MELEE, handle,
            nullptr, MEMBER_DEFENDER);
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
    bool bIsCaptured = false;
    if (pkDefender->IsCityCenter() && iTotalDamageToDistrict >= pkDefender->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON)) {
        bIsCaptured = true;
    }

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
            if (!Player::Manager::GetInstance().GetPlayer(pkAttacker->GetOwner()).IsMajor()) {
                bAdvance = false;
            }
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

// Linux XP2 RVA 0x28cf220
bool Manager::GenerateRangedCombatResults(Results* pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults) {
    if (pkCombatResults) {
        switch (pkCombatResults->GetVersusType()) {
        case CombatVersusTypes::COMBAT_UNIT_VS_UNIT:
            return GenerateRangedUnitVsUnitCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
        case CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT:
            return GenerateRangedUnitVsDistrictCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
        case CombatVersusTypes::COMBAT_DISTRICT_VS_UNIT:
            return GenerateRangedDistrictVsUnitCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
        case CombatVersusTypes::COMBAT_DISTRICT_VS_DISTRICT:
        case CombatVersusTypes::COMBAT_UNIT_VS_LOCATION:
        case CombatVersusTypes::COMBAT_DISTRICT_VS_LOCATION:
            return false;
        }
    }
    return false;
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
    if (!bAbridgedResults) {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, CombatTypes::COMBAT_RANGED, handle,
            pkCombatResults, true);
        xDefenseStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(pkDefender,
            pkPlot, pkAttacker, CombatTypes::COMBAT_RANGED, handle, pkCombatResults,
            MEMBER_DEFENDER);
    } else {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, CombatTypes::COMBAT_RANGED, handle,
            nullptr, true);
        xDefenseStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(pkDefender,
            pkPlot, pkAttacker, CombatTypes::COMBAT_RANGED, handle, nullptr, MEMBER_DEFENDER);
    }
    int iDamageToDefender = Rules::Combat::Get().CalculateUnitVsUnitDamage(
        xDefenderStrength, xDefenseStrengthModifier, xAttackerStrength,
        xAttackerStrengthModifier, bUseAverageDamage);
    int iTotalDamageToDefender = pkDefender->GetDamage() + iDamageToDefender;
    if (iTotalDamageToDefender >= pkDefender->GetMaxDamage()) {
        const auto* combatReference = combatProposals.GetCombatInfo(handle);
        bool bUnitCapture = combatReference->CanCaptureCombatUnits();
        if (bUnitCapture && pkDefender->GetDomain() == pkAttacker->GetDomain() &&
            !bAbridgedResults && pkCombatResults && !pkDefender->IsBarbarian()) {
            int iCaptureChance = Rules::Combat::Get().GetCaptureChance(pkDefender, pkAttacker);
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
    pkCombatResults->SetExperience(MEMBER_ATTACKER,
        Rules::Combat::Get().CalculateExperienceEarned(true, pkAttacker, pkDefender,
            CombatTypes::COMBAT_RANGED, CombatVersusTypes::COMBAT_UNIT_VS_UNIT,
            iTotalDamageToDefender >= Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS(),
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
    if (!bAbridgedResults) {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, eDefenseType, CombatTypes::COMBAT_RANGED,
            handle, pkCombatResults, true);
        xDefenseStrengthModifier += Rules::Combat::Get().GetDefenseStrengthModifier(
            pkDefender, eDefenseType, pkAttacker, CombatTypes::COMBAT_RANGED, handle,
            pkCombatResults, MEMBER_DEFENDER);
    } else {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, eDefenseType, CombatTypes::COMBAT_RANGED,
            handle, nullptr, true);
        xDefenseStrengthModifier += Rules::Combat::Get().GetDefenseStrengthModifier(
            pkDefender, eDefenseType, pkAttacker, CombatTypes::COMBAT_RANGED, handle, nullptr,
            MEMBER_DEFENDER);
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
    if (!bAbridgedResults) {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkDefender, CombatTypes::COMBAT_RANGED, handle, pkCombatResults, true);
        xDefenseStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(pkDefender,
            pkPlot, pkAttacker, CombatTypes::COMBAT_RANGED, handle, pkCombatResults,
            MEMBER_DEFENDER);
    } else {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkDefender, CombatTypes::COMBAT_RANGED, handle, nullptr, true);
        xDefenseStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(pkDefender,
            pkPlot, pkAttacker, CombatTypes::COMBAT_RANGED, handle, nullptr, MEMBER_DEFENDER);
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

// Linux XP2 RVA 0x28cf290
bool Manager::GenerateBombardCombatResults(Results* pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults) {
    if (pkCombatResults) {
        switch (pkCombatResults->GetVersusType()) {
        case CombatVersusTypes::COMBAT_UNIT_VS_UNIT:
            return GenerateBombardUnitVsUnitCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
        case CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT:
            return GenerateBombardUnitVsDistrictCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
        default: break;
        }
    }
    return false;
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
    if (!bAbridgedResults) {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, eDefenseType, CombatTypes::COMBAT_BOMBARD,
            handle, pkCombatResults, true);
        xDefenseStrengthModifier += Rules::Combat::Get().GetDefenseStrengthModifier(
            pkDefender, eDefenseType, pkAttacker, CombatTypes::COMBAT_BOMBARD, handle,
            pkCombatResults, MEMBER_DEFENDER);
    } else {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, eDefenseType, CombatTypes::COMBAT_BOMBARD,
            handle, nullptr, true);
        xDefenseStrengthModifier += Rules::Combat::Get().GetDefenseStrengthModifier(
            pkDefender, eDefenseType, pkAttacker, CombatTypes::COMBAT_BOMBARD, handle, nullptr,
            MEMBER_DEFENDER);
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

// Linux XP2 RVA 0x28cf2f0
bool Manager::GenerateAirCombatResults(Results* pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults) {
    if (pkCombatResults) {
        if (pkCombatResults->GetWMDType() != WMDTypes::NO_WMD)
            return GenerateAirUnitVsLocationCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
        switch (pkCombatResults->GetVersusType()) {
        case CombatVersusTypes::COMBAT_UNIT_VS_UNIT:
            return GenerateAirUnitVsUnitCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
        case CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT:
            return GenerateAirUnitVsDistrictCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
        case CombatVersusTypes::COMBAT_UNIT_VS_LOCATION:
            return GenerateAirUnitVsLocationCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
        default: break;
        }
    }
    return false;
}

// Linux XP2 RVA 0x28d2a40
bool Manager::GenerateAirUnitVsUnitCombatResults(Results* pkCombatResults,
        bool bUseAverageDamage, bool bAbridgedResults) {
    auto* pkAttacker = pkCombatResults->GetUnit(MEMBER_ATTACKER);
    auto* pkDefender = pkCombatResults->GetUnit(MEMBER_DEFENDER);
    auto* pkInterceptor = pkCombatResults->GetUnit(MEMBER_INTERCEPTOR);
    auto* pkAntiAir = pkCombatResults->GetUnit(MEMBER_ANTI_AIR);
    auto* pkPlot = Context::Globals::GetMap()->GetPlot(pkCombatResults->GetLocation());
    bool bDefenderCausesDamage = false;
    const auto& definition = pkDefender->GetDefinition();
    const auto* promotionClass = definition ? definition->GetPromotionClass() : nullptr;
    bool bIgnoreDefenderEmbarked = false;
    if (promotionClass && std::strcmp(promotionClass, "PROMOTION_CLASS_AIR_FIGHTER") == 0) {
        bDefenderCausesDamage = true;
        bIgnoreDefenderEmbarked = true;
    }

    FixedPoint xAttackerStrength(pkAttacker->GetCombat(true));
    FixedPoint xDefenderStrength(pkDefender->GetCombat(bIgnoreDefenderEmbarked));
    FixedPoint xAttackerStrengthModifier(0);
    FixedPoint xDefenseStrengthModifier(0);
    FixedPoint xDefenseAntiAir(pkDefender->GetAntiAirCombat());
    if (!bDefenderCausesDamage && xDefenseAntiAir > FixedPoint(0)) {
        xDefenderStrength = xDefenseAntiAir;
        bDefenderCausesDamage = true;
    }

    auto* pInstance = Context::Globals::GetGame();
    auto* gameEffects = pInstance->GetGameEffects();
    auto& combatProposals = gameEffects->GetCombatProposals();
    int iDamageToAttacker = 0;
    int iDamageToDefender = 0;
    int iDamageToInterceptor = 0;
    int iTotalDamageToInterceptor = 0;
    FixedPoint xDamagePenalty;
    FixedPoint xInterceptorDamagePenalty(0);

    if (pkInterceptor) {
        GameEffects::ProposedCombat combat(pkAttacker, pkInterceptor, pkPlot,
            CombatTypes::COMBAT_MELEE);
        const auto handle = combatProposals.ProposeCombat(combat);
        FixedPoint xInterceptorStrength(pkInterceptor->GetCombat(false));
        FixedPoint xInterceptorStrengthModifier;
        if (!bAbridgedResults) {
            xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(
                pkAttacker, pkCombatResults->GetLocation(), pkInterceptor,
                CombatTypes::COMBAT_MELEE, handle, pkCombatResults, false);
            xInterceptorStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(
                pkInterceptor, pkPlot, pkAttacker, CombatTypes::COMBAT_MELEE, handle,
                pkCombatResults, MEMBER_INTERCEPTOR);
        } else {
            xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(
                pkAttacker, pkCombatResults->GetLocation(), pkInterceptor,
                CombatTypes::COMBAT_MELEE, handle, nullptr, true);
            xInterceptorStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(
                pkInterceptor, pkPlot, pkAttacker, CombatTypes::COMBAT_MELEE, handle, nullptr,
                MEMBER_DEFENDER);
        }
        int iDamageToAttackerFromInterceptor = Rules::Combat::Get().CalculateUnitVsUnitDamage(
            xAttackerStrength, xAttackerStrengthModifier, xInterceptorStrength,
            xInterceptorStrengthModifier, bUseAverageDamage);
        iDamageToAttacker += iDamageToAttackerFromInterceptor;
        if (!bAbridgedResults) {
            int iPercentDamaged = (pkAttacker->GetDamage() + iDamageToAttacker) * 100 /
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
            xAttackerStrengthModifier,
            bUseAverageDamage);
        iTotalDamageToInterceptor = pkInterceptor->GetDamage() + iDamageToInterceptor;
        pkCombatResults->SetDamageTo(MEMBER_INTERCEPTOR, iDamageToInterceptor);
        pkCombatResults->SetDamageFrom(MEMBER_INTERCEPTOR, iDamageToAttackerFromInterceptor);
        pkCombatResults->SetFinalDamageTo(MEMBER_INTERCEPTOR, iTotalDamageToInterceptor);
        pkCombatResults->SetCombatStrength(MEMBER_INTERCEPTOR, xInterceptorStrength.AsInt());
        pkCombatResults->SetStrengthModifier(MEMBER_INTERCEPTOR,
            xInterceptorStrengthModifier.Round());
        pkCombatResults->SetMaxHitPoints(MEMBER_INTERCEPTOR, pkInterceptor->GetMaxDamage());
        const int iExperience = Rules::Combat::Get().CalculateExperienceEarned(false, pkAttacker,
            pkInterceptor, CombatTypes::COMBAT_MELEE, CombatVersusTypes::COMBAT_UNIT_VS_UNIT,
            false,
            PlayerTypes::NO_PLAYER);
        pkCombatResults->SetExperience(MEMBER_INTERCEPTOR, iExperience);
        combatProposals.ForgetCombat(handle);
    }

    if (pkAntiAir) {
        GameEffects::ProposedCombat combat(pkAttacker, pkAntiAir, pkPlot,
            CombatTypes::COMBAT_RANGED);
        const auto handle = combatProposals.ProposeCombat(combat);
        FixedPoint xAntiAirStrength(pkAntiAir->GetAntiAirCombat());
        FixedPoint xAntiAirStrengthModifier;
        if (!bAbridgedResults) {
            xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(
                pkAttacker, pkCombatResults->GetLocation(), pkAntiAir, CombatTypes::COMBAT_RANGED,
                handle, pkCombatResults, false);
            xAntiAirStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(
                pkAntiAir, pkPlot, pkAttacker, CombatTypes::COMBAT_RANGED, handle, pkCombatResults,
                MEMBER_ANTI_AIR);
        } else {
            xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(
                pkAttacker, pkCombatResults->GetLocation(), pkAntiAir, CombatTypes::COMBAT_RANGED,
                handle, nullptr, true);
            xAntiAirStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(
                pkAntiAir, pkPlot, pkAttacker, CombatTypes::COMBAT_RANGED, handle, nullptr,
                MEMBER_DEFENDER);
        }
        int iDamageToAttackerFromAA = Rules::Combat::Get().CalculateUnitVsUnitDamage(
            xAttackerStrength, xAttackerStrengthModifier, xAntiAirStrength,
            xAntiAirStrengthModifier,
            bUseAverageDamage);
        iDamageToAttacker += iDamageToAttackerFromAA;
        if (!bAbridgedResults) {
            int iPercentDamaged = (pkAttacker->GetDamage() + iDamageToAttacker) * 100 /
                Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
            FixedPoint xAntiAirDamagePenalty = Rules::Combat::Get().GetStrengthReductionForDamage(iPercentDamaged,
                pkAttacker->GetCombatModifiers().GetStrengthReductionForDamageModifier(), -1,
                nullptr);
            auto szString = Localization::Lookup("LOC_COMBAT_PREVIEW_DAMAGE_FROM_ANTI_AIR");
            szString << (xAntiAirDamagePenalty - xInterceptorDamagePenalty).Round();
            pkCombatResults->AddPreviewText(MEMBER_ATTACKER, Member::ANTI_AIR, szString);
        }
        pkCombatResults->SetDamageFrom(MEMBER_ANTI_AIR, iDamageToAttackerFromAA);
        pkCombatResults->SetCombatStrength(MEMBER_ANTI_AIR, xAntiAirStrength.AsInt());
        pkCombatResults->SetStrengthModifier(MEMBER_ANTI_AIR, xAntiAirStrengthModifier.Round());
        if (pkAntiAir->GetCombat(false) > 0) {
            const int iExperience = Rules::Combat::Get().CalculateExperienceEarned(false, pkAttacker,
                pkAntiAir, CombatTypes::COMBAT_RANGED, CombatVersusTypes::COMBAT_UNIT_VS_UNIT,
                false, PlayerTypes::NO_PLAYER);
            pkCombatResults->SetExperience(MEMBER_ANTI_AIR, iExperience);
        }
        combatProposals.ForgetCombat(handle);
    }

    CombatTypes eCombat = CombatTypes::NO_COMBAT;
    if (pkDefender->GetDomain() == DomainTypes::DOMAIN_AIR) {
        eCombat = CombatTypes::COMBAT_MELEE;
    } else {
        int iRangedStrength = pkAttacker->GetRangedCombat();
        int iBombardStrength = pkAttacker->GetBombardCombat();
        if (iRangedStrength > iBombardStrength) {
            xAttackerStrength = FixedPoint(iRangedStrength);
            eCombat = CombatTypes::COMBAT_RANGED;
        } else if (iBombardStrength > iRangedStrength) {
            xAttackerStrength = FixedPoint(iBombardStrength);
            eCombat = CombatTypes::COMBAT_BOMBARD;
        }
    }
    GameEffects::ProposedCombat combat(pkAttacker, pkDefender, pkPlot, eCombat);
    const auto handle = combatProposals.ProposeCombat(combat);
    xDamagePenalty = FixedPoint(0);
    if (!pkAttacker->GetCombatModifiers().IsNoReductionForDamage()) {
        const int iPercentDamaged = (pkAttacker->GetDamage() + iDamageToAttacker) * 100 /
            Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
        xDamagePenalty = xDamagePenalty -
            Rules::Combat::Get().GetStrengthReductionForDamage(
                iPercentDamaged,
                pkAttacker->GetCombatModifiers().GetStrengthReductionForDamageModifier(), -1,
                nullptr);
    }
    if (!bAbridgedResults) {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, eCombat, handle, pkCombatResults, true);
        xAttackerStrengthModifier += xDamagePenalty;
        xDefenseStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(pkDefender,
            pkPlot, pkAttacker, eCombat, handle, pkCombatResults, MEMBER_DEFENDER);
    } else {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, eCombat, handle, nullptr, true);
        xAttackerStrengthModifier += xDamagePenalty;
        xDefenseStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(pkDefender,
            pkPlot, pkAttacker, eCombat, handle, nullptr, MEMBER_DEFENDER);
    }
    combatProposals.ForgetCombat(handle);

    iDamageToDefender = Rules::Combat::Get().CalculateUnitVsUnitDamage(
        xDefenderStrength, xDefenseStrengthModifier, xAttackerStrength,
        xAttackerStrengthModifier, bUseAverageDamage);
    int iTotalDamageToDefender = iDamageToDefender + pkDefender->GetDamage();
    if (bDefenderCausesDamage) {
        const int iDamageToAttackerFromDefender = Rules::Combat::Get().CalculateUnitVsUnitDamage(
            xAttackerStrength, xAttackerStrengthModifier, xDefenderStrength,
            xDefenseStrengthModifier, bUseAverageDamage);
        iDamageToAttacker += iDamageToAttackerFromDefender;
        pkCombatResults->SetDamageFrom(MEMBER_DEFENDER, iDamageToAttackerFromDefender);
    }

    int iTotalDamageToAttacker = iDamageToAttacker + pkAttacker->GetDamage();

    pkCombatResults->SetType(CombatTypes::COMBAT_AIR);
    pkCombatResults->SetDamageTo(MEMBER_DEFENDER, iDamageToDefender);
    pkCombatResults->SetFinalDamageTo(MEMBER_DEFENDER, iTotalDamageToDefender);
    pkCombatResults->SetDamageTo(MEMBER_ATTACKER, iDamageToAttacker);
    pkCombatResults->SetFinalDamageTo(MEMBER_ATTACKER, iTotalDamageToAttacker);
    pkCombatResults->SetCombatStrength(MEMBER_ATTACKER, xAttackerStrength.AsInt());
    pkCombatResults->SetCombatStrength(MEMBER_DEFENDER, xDefenderStrength.AsInt());
    pkCombatResults->SetStrengthModifier(MEMBER_ATTACKER, xAttackerStrengthModifier.Round());
    pkCombatResults->SetStrengthModifier(MEMBER_DEFENDER, xDefenseStrengthModifier.Round());
    pkCombatResults->SetMaxHitPoints(MEMBER_ATTACKER, pkAttacker->GetMaxDamage());
    pkCombatResults->SetMaxHitPoints(MEMBER_DEFENDER, pkDefender->GetMaxDamage());
    int iExperience = Rules::Combat::Get().CalculateExperienceEarned(false, pkAttacker, pkDefender,
        eCombat, CombatVersusTypes::COMBAT_UNIT_VS_UNIT, false, PlayerTypes::NO_PLAYER);
    pkCombatResults->SetExperience(MEMBER_DEFENDER, iExperience);
    iExperience = Rules::Combat::Get().CalculateExperienceEarned(true, pkAttacker, pkDefender,
        eCombat, CombatVersusTypes::COMBAT_UNIT_VS_UNIT,
        iTotalDamageToDefender >= Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS(),
        PlayerTypes::NO_PLAYER);
    pkCombatResults->SetExperience(MEMBER_ATTACKER, iExperience);
    pkCombatResults->SetAttackerAdvances(false);
    pkCombatResults->SetDefenderRetaliates(eCombat == CombatTypes::COMBAT_MELEE);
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
    int iDamageToAttacker = 0;
    int iDamageToInterceptor = 0;
    int iTotalDamageToInterceptor = 0;
    FixedPoint xDamagePenalty(0);
    FixedPoint xInterceptorDamagePenalty(0);

    if (pkInterceptor) {
        FixedPoint xInterceptorStrength;
        FixedPoint xInterceptorStrengthModifier;
        GameEffects::ProposedCombat combat(pkAttacker, pkInterceptor, pkPlot,
            CombatTypes::COMBAT_MELEE);
        const auto handle = combatProposals.ProposeCombat(combat);
        xInterceptorStrength = pkInterceptor->GetCombat(false);
        if (!bAbridgedResults) {
            xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(
                pkAttacker, pkCombatResults->GetLocation(), pkInterceptor,
                CombatTypes::COMBAT_MELEE, handle, pkCombatResults, false);
            xInterceptorStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(
                pkInterceptor, pkPlot, pkAttacker, CombatTypes::COMBAT_MELEE, handle,
                pkCombatResults, MEMBER_INTERCEPTOR);
        } else {
            xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(
                pkAttacker, pkCombatResults->GetLocation(), pkInterceptor,
                CombatTypes::COMBAT_MELEE, handle, nullptr, true);
            xInterceptorStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(
                pkInterceptor, pkPlot, pkAttacker, CombatTypes::COMBAT_MELEE, handle, nullptr,
                MEMBER_DEFENDER);
        }
        int iDamageToAttackerFromInterceptor = Rules::Combat::Get().CalculateUnitVsUnitDamage(
            xAttackerStrength, xAttackerStrengthModifier, xInterceptorStrength,
            xInterceptorStrengthModifier, bUseAverageDamage);
        iDamageToAttacker += iDamageToAttackerFromInterceptor;
        if (!bAbridgedResults) {
            int iPercentDamaged = (pkAttacker->GetDamage() + iDamageToAttacker) * 100 /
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
            xAttackerStrengthModifier,
            bUseAverageDamage);
        iTotalDamageToInterceptor = pkInterceptor->GetDamage() + iDamageToInterceptor;
        pkCombatResults->SetDamageTo(MEMBER_INTERCEPTOR, iDamageToInterceptor);
        pkCombatResults->SetDamageFrom(MEMBER_INTERCEPTOR, iDamageToAttackerFromInterceptor);
        pkCombatResults->SetFinalDamageTo(MEMBER_INTERCEPTOR, iTotalDamageToInterceptor);
        pkCombatResults->SetCombatStrength(MEMBER_INTERCEPTOR, xInterceptorStrength.AsInt());
        pkCombatResults->SetStrengthModifier(MEMBER_INTERCEPTOR,
            xInterceptorStrengthModifier.Round());
        pkCombatResults->SetMaxHitPoints(MEMBER_INTERCEPTOR, pkInterceptor->GetMaxDamage());
        const int iExperience = Rules::Combat::Get().CalculateExperienceEarned(false, pkAttacker,
            pkInterceptor, CombatTypes::COMBAT_MELEE, CombatVersusTypes::COMBAT_UNIT_VS_UNIT,
            iTotalDamageToInterceptor >= Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS(),
            PlayerTypes::NO_PLAYER);
        pkCombatResults->SetExperience(MEMBER_INTERCEPTOR, iExperience);
        combatProposals.ForgetCombat(handle);
    }

    if (pkAntiAir) {
        GameEffects::ProposedCombat combat(pkAttacker, pkAntiAir, pkPlot,
            CombatTypes::COMBAT_RANGED);
        const auto handle = combatProposals.ProposeCombat(combat);
        FixedPoint xAntiAirStrength(pkAntiAir->GetAntiAirCombat());
        FixedPoint xAntiAirStrengthModifier;
        if (!bAbridgedResults) {
            xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(
                pkAttacker, pkCombatResults->GetLocation(), pkAntiAir, CombatTypes::COMBAT_RANGED,
                handle, pkCombatResults, false);
            xAntiAirStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(
                pkAntiAir, pkPlot, pkAttacker, CombatTypes::COMBAT_RANGED, handle, pkCombatResults,
                MEMBER_ANTI_AIR);
        } else {
            xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(
                pkAttacker, pkCombatResults->GetLocation(), pkAntiAir, CombatTypes::COMBAT_RANGED,
                handle, nullptr, true);
            xAntiAirStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(
                pkAntiAir, pkPlot, pkAttacker, CombatTypes::COMBAT_RANGED, handle, nullptr,
                MEMBER_DEFENDER);
        }
        int iDamageToAttackerFromAA = Rules::Combat::Get().CalculateUnitVsUnitDamage(
            xAttackerStrength, xAttackerStrengthModifier, xAntiAirStrength,
            xAntiAirStrengthModifier,
            bUseAverageDamage);
        iDamageToAttacker += iDamageToAttackerFromAA;
        if (!bAbridgedResults) {
            int iPercentDamaged = (pkAttacker->GetDamage() + iDamageToAttacker) * 100 /
                Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
            FixedPoint xAntiAirDamagePenalty = Rules::Combat::Get().GetStrengthReductionForDamage(iPercentDamaged,
                pkAttacker->GetCombatModifiers().GetStrengthReductionForDamageModifier(), -1,
                nullptr);
            auto szString = Localization::Lookup("LOC_COMBAT_PREVIEW_DAMAGE_FROM_ANTI_AIR");
            szString << (xAntiAirDamagePenalty - xInterceptorDamagePenalty).Round();
            pkCombatResults->AddPreviewText(MEMBER_ATTACKER, Member::ANTI_AIR, szString);
        }
        pkCombatResults->SetDamageFrom(MEMBER_ANTI_AIR, iDamageToAttackerFromAA);
        pkCombatResults->SetCombatStrength(MEMBER_ANTI_AIR, xAntiAirStrength.AsInt());
        pkCombatResults->SetStrengthModifier(MEMBER_ANTI_AIR, xAntiAirStrengthModifier.Round());
        if (pkAntiAir->GetCombat(false) > 0) {
            const int iExperience = Rules::Combat::Get().CalculateExperienceEarned(false, pkAttacker,
                pkAntiAir, CombatTypes::COMBAT_RANGED, CombatVersusTypes::COMBAT_UNIT_VS_UNIT,
                false, PlayerTypes::NO_PLAYER);
            pkCombatResults->SetExperience(MEMBER_ANTI_AIR, iExperience);
        }
        combatProposals.ForgetCombat(handle);
    }

    CombatTypes eCombat = CombatTypes::COMBAT_MELEE;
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
    if (!pkAttacker->GetCombatModifiers().IsNoReductionForDamage()) {
        int iPercentDamaged = (pkAttacker->GetDamage() + iDamageToAttacker) * 100 /
            Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
        xDamagePenalty = xDamagePenalty -
            Rules::Combat::Get().GetStrengthReductionForDamage(iPercentDamaged,
                pkAttacker->GetCombatModifiers().GetStrengthReductionForDamageModifier(), -1,
                nullptr);
    }
    if (!bAbridgedResults) {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, eDefenseType, eCombat, handle,
            pkCombatResults, true);
        xAttackerStrengthModifier += xDamagePenalty;
        xDefenseStrengthModifier += Rules::Combat::Get().GetDefenseStrengthModifier(pkDefender,
            eDefenseType, pkAttacker, eCombat, handle, pkCombatResults, MEMBER_DEFENDER);
    } else {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, eDefenseType, eCombat, handle, nullptr,
            true);
        xAttackerStrengthModifier += xDamagePenalty;
        xDefenseStrengthModifier += Rules::Combat::Get().GetDefenseStrengthModifier(pkDefender,
            eDefenseType, pkAttacker, eCombat, handle, nullptr, MEMBER_DEFENDER);
    }
    combatProposals.ForgetCombat(handle);

    int iTotalDamageToAttacker = iDamageToAttacker + pkAttacker->GetDamage();
    int iDamageToDistrict = Rules::Combat::Get().CalculateDamage(pkAttacker,
        xAttackerStrength + xAttackerStrengthModifier, pkDefender,
        xDefenderStrength + xDefenseStrengthModifier,
        DefenseTypes::DISTRICT_DEFENSE_GARRISON, eCombat, bUseAverageDamage);
    int iDamageToDistrictDefenses = Rules::Combat::Get().CalculateDamage(pkAttacker,
        xAttackerStrength + xAttackerStrengthModifier, pkDefender,
        xDefenderStrength + xDefenseStrengthModifier,
        DefenseTypes::DISTRICT_DEFENSE_OUTER, eCombat, bUseAverageDamage);
    int iTotalDamageToDistrict = iDamageToDistrict + pkDefender->GetDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON);
    int iTotalDamageToDistrictDefenses = iDamageToDistrictDefenses + pkDefender->GetDamage(DefenseTypes::DISTRICT_DEFENSE_OUTER);

    pkCombatResults->SetType(CombatTypes::COMBAT_AIR);
    pkCombatResults->SetDamageTo(MEMBER_DEFENDER, iDamageToDistrict);
    pkCombatResults->SetFinalDamageTo(MEMBER_DEFENDER, iTotalDamageToDistrict);
    pkCombatResults->SetDefenseDamageTo(MEMBER_DEFENDER, iDamageToDistrictDefenses);
    pkCombatResults->SetFinalDefenseDamageTo(MEMBER_DEFENDER, iTotalDamageToDistrictDefenses);
    pkCombatResults->SetDamageTo(MEMBER_ATTACKER, iDamageToAttacker);
    pkCombatResults->SetFinalDamageTo(MEMBER_ATTACKER, iTotalDamageToAttacker);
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
    if (pkDefender->GetDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON) <
            pkDefender->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON)) {
        const int iExperience = Rules::Combat::Get().CalculateExperienceEarned(true, pkAttacker,
            nullptr, eCombat, CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT,
            iTotalDamageToAttacker >= Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS(),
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
    auto* pInstance = Context::Globals::GetGame();
    auto* gameEffects = pInstance->GetGameEffects();
    auto& combatProposals = gameEffects->GetCombatProposals();
    int iDamageToAttacker = 0;
    int iDamageToInterceptor = 0;
    FixedPoint xDamagePenalty;
    FixedPoint xInterceptorDamagePenalty;

    if (pkInterceptor) {
        GameEffects::ProposedCombat combat(pkAttacker, pkInterceptor, pkPlot,
            CombatTypes::COMBAT_MELEE);
        const auto handle = combatProposals.ProposeCombat(combat);
        xInterceptorStrength = pkInterceptor->GetCombat(false);
        if (!bAbridgedResults) {
            xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(
                pkAttacker, pkCombatResults->GetLocation(), pkInterceptor, CombatTypes::COMBAT_MELEE,
                handle, pkCombatResults, true);
            xInterceptorStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(
                pkInterceptor, pkPlot, pkAttacker, CombatTypes::COMBAT_MELEE, handle,
                pkCombatResults, MEMBER_DEFENDER);
        } else {
            xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(
                pkAttacker, pkCombatResults->GetLocation(), pkInterceptor, CombatTypes::COMBAT_MELEE,
                handle, nullptr, true);
            xInterceptorStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(
                pkInterceptor, pkPlot, pkAttacker, CombatTypes::COMBAT_MELEE, handle, nullptr,
                MEMBER_DEFENDER);
        }
        int iDamageToAttackerFromInterceptor = Rules::Combat::Get().CalculateUnitVsUnitDamage(
            xAttackerStrength, xAttackerStrengthModifier, xInterceptorStrength,
            xInterceptorStrengthModifier, bUseAverageDamage);
        iDamageToAttacker += iDamageToAttackerFromInterceptor;
        iDamageToInterceptor = Rules::Combat::Get().CalculateUnitVsUnitDamage(
            xInterceptorStrength, xInterceptorStrengthModifier, xAttackerStrength,
            xAttackerStrengthModifier, bUseAverageDamage);
        pkCombatResults->SetDamageTo(MEMBER_INTERCEPTOR, iDamageToInterceptor);
        pkCombatResults->SetDamageFrom(MEMBER_INTERCEPTOR, iDamageToAttackerFromInterceptor);
        pkCombatResults->SetFinalDamageTo(MEMBER_INTERCEPTOR, pkInterceptor->GetDamage() + iDamageToInterceptor);
        pkCombatResults->SetCombatStrength(MEMBER_INTERCEPTOR, xInterceptorStrength.AsInt());
        pkCombatResults->SetStrengthModifier(MEMBER_INTERCEPTOR,
            xInterceptorStrengthModifier.Round());
        pkCombatResults->SetMaxHitPoints(MEMBER_INTERCEPTOR, pkInterceptor->GetMaxDamage());
        int iAttackerExperience = Rules::Combat::Get().CalculateExperienceEarned(true, pkAttacker, pkInterceptor,
            CombatTypes::COMBAT_MELEE, CombatVersusTypes::COMBAT_UNIT_VS_UNIT,
            pkCombatResults->GetFinalDamageTo(MEMBER_ATTACKER) >=
                Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS(), PlayerTypes::NO_PLAYER);
        pkCombatResults->SetExperience(MEMBER_ATTACKER, iAttackerExperience);
        int iInterceptorExperience = Rules::Combat::Get().CalculateExperienceEarned(false, pkAttacker, pkInterceptor,
            CombatTypes::COMBAT_MELEE, CombatVersusTypes::COMBAT_UNIT_VS_UNIT,
            pkCombatResults->GetFinalDamageTo(MEMBER_INTERCEPTOR) >=
                Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS(), PlayerTypes::NO_PLAYER);
        pkCombatResults->SetExperience(MEMBER_INTERCEPTOR, iInterceptorExperience);
        combatProposals.ForgetCombat(handle);
    }

    if (pkAntiAir) {
        GameEffects::ProposedCombat combat(pkAttacker, pkAntiAir, pkPlot,
            CombatTypes::COMBAT_RANGED);
        const auto handle = combatProposals.ProposeCombat(combat);
        FixedPoint xAntiAirStrength(pkAntiAir->GetAntiAirCombat());
        FixedPoint xAntiAirStrengthModifier;
        if (!bAbridgedResults) {
            xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(
                pkAttacker, pkCombatResults->GetLocation(), pkAntiAir, CombatTypes::COMBAT_RANGED,
                handle, pkCombatResults, true);
            xAntiAirStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(
                pkAntiAir, pkPlot, pkAttacker, CombatTypes::COMBAT_RANGED, handle,
                pkCombatResults, MEMBER_DEFENDER);
        } else {
            xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(
                pkAttacker, pkCombatResults->GetLocation(), pkAntiAir, CombatTypes::COMBAT_RANGED,
                handle, nullptr, true);
            xAntiAirStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(
                pkAntiAir, pkPlot, pkAttacker, CombatTypes::COMBAT_RANGED, handle, nullptr,
                MEMBER_DEFENDER);
        }
        int iDamageToAttackerFromAA = Rules::Combat::Get().CalculateUnitVsUnitDamage(
            xAttackerStrength, xAttackerStrengthModifier, xAntiAirStrength,
            xAntiAirStrengthModifier, bUseAverageDamage);
        iDamageToAttacker += iDamageToAttackerFromAA;
        if (!bAbridgedResults) {
            int iPercentDamaged = (pkAttacker->GetDamage() + iDamageToAttacker) * 100 /
                Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
            FixedPoint xAntiAirDamagePenalty = Rules::Combat::Get().GetStrengthReductionForDamage(
                iPercentDamaged,
                pkAttacker->GetCombatModifiers().GetStrengthReductionForDamageModifier(), -1,
                nullptr);
            auto szString = Localization::Lookup("LOC_COMBAT_PREVIEW_DAMAGE_FROM_ANTI_AIR");
            szString << (xAntiAirDamagePenalty - xInterceptorDamagePenalty).Round();
            pkCombatResults->AddPreviewText(MEMBER_ATTACKER, Member::ANTI_AIR, szString);
        }
        pkCombatResults->SetDamageFrom(MEMBER_ANTI_AIR, iDamageToAttackerFromAA);
        pkCombatResults->SetCombatStrength(MEMBER_ANTI_AIR, xAntiAirStrength.AsInt());
        pkCombatResults->SetStrengthModifier(MEMBER_ANTI_AIR, xAntiAirStrengthModifier.Round());
        if (pkAntiAir->GetCombat(false) > 0) {
            int iExperience = Rules::Combat::Get().CalculateExperienceEarned(false, pkAttacker, pkAntiAir,
                CombatTypes::COMBAT_RANGED, CombatVersusTypes::COMBAT_UNIT_VS_UNIT, false,
                PlayerTypes::NO_PLAYER);
            pkCombatResults->SetExperience(MEMBER_DEFENDER, iExperience);
        }
        combatProposals.ForgetCombat(handle);
    }

    pkCombatResults->SetDamageTo(MEMBER_ATTACKER, iDamageToAttacker);
    pkCombatResults->SetFinalDamageTo(MEMBER_ATTACKER,
        pkAttacker->GetDamage() + iDamageToAttacker);
    pkCombatResults->SetCombatStrength(MEMBER_ATTACKER, xAttackerStrength.AsInt());
    pkCombatResults->SetStrengthModifier(MEMBER_ATTACKER, xAttackerStrengthModifier.Round());
    pkCombatResults->SetMaxHitPoints(MEMBER_ATTACKER, pkAttacker->GetMaxDamage());
    if (pkCombatResults->GetWMDType() != WMDTypes::NO_WMD) {
        Rules::Combat::Get().CanDeployWMD(pkAttacker, iDamageToAttacker, pkCombatResults);
    } else {
        if (Rules::Combat::Get().CanAirPillage(pkAttacker, iDamageToAttacker, pkCombatResults->GetLocation()))
            pkCombatResults->SetLocationIsPillaged(true);
    }
    return true;
}

// Linux XP2 RVA 0x28cf370
bool Manager::GenerateICBMCombatResults(Results* pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults) {
    if (!pkCombatResults) return false;
    if (pkCombatResults->GetUnit(MEMBER_ATTACKER)) {
        return GenerateUnitICBMCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
    }
    if (pkCombatResults->GetDistrict(MEMBER_ATTACKER))
        return GenerateCityICBMCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
    return false;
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
        if (!bAbridgedResults) {
            attackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(attacker,
                pkCombatResults->GetLocation(), antiAir, CombatTypes::COMBAT_RANGED,
                antiAirHandle, pkCombatResults, true);
            antiAirStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(antiAir, plot,
                attacker, CombatTypes::COMBAT_RANGED, antiAirHandle, pkCombatResults, MEMBER_DEFENDER);
        } else {
            attackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(attacker,
                pkCombatResults->GetLocation(), antiAir, CombatTypes::COMBAT_RANGED,
                antiAirHandle, nullptr, true);
            antiAirStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(antiAir, plot,
                attacker, CombatTypes::COMBAT_RANGED, antiAirHandle, nullptr, MEMBER_DEFENDER);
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
        if (!bAbridgedResults) {
            antiAirStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(antiAir,
                targetPlot, attacker, CombatTypes::COMBAT_RANGED, antiAirHandle, pkCombatResults,
                MEMBER_DEFENDER);
        } else {
            antiAirStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(antiAir,
                targetPlot, attacker, CombatTypes::COMBAT_RANGED, antiAirHandle, nullptr,
                MEMBER_DEFENDER);
        }
        const int damageFromAntiAir = Rules::Combat::Get().CalculateUnitVsUnitDamage(attackerStrength,
            attackerStrengthModifier, antiAirStrength, antiAirStrengthModifier, bUseAverageDamage);
        damageToAttacker = damageFromAntiAir;
        pkCombatResults->SetDamageFrom(MEMBER_ANTI_AIR, damageFromAntiAir);
        combatProposals.ForgetCombat(antiAirHandle);
    }

    Rules::Combat::Get().CanDeployWMD(attacker, damageToAttacker, pkCombatResults);
    return true;
}

// Linux XP2 RVA 0x28cf3f0
bool Manager::GenerateReligiousCombatResults(Results* pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults) {
    if (pkCombatResults) {
        switch (pkCombatResults->GetVersusType()) {
        case CombatVersusTypes::COMBAT_UNIT_VS_UNIT:
            return GenerateReligiousUnitVsUnitCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
        default: break;
        }
    }
    return false;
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

    if (!bAbridgedResults) {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, CombatTypes::COMBAT_RELIGIOUS, handle,
            pkCombatResults, true);
        xDefenseStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(pkDefender,
            pkPlot, pkAttacker, CombatTypes::COMBAT_RELIGIOUS, handle, pkCombatResults,
            MEMBER_DEFENDER);
    } else {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, CombatTypes::COMBAT_RELIGIOUS, handle,
            nullptr, true);
        xDefenseStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(pkDefender,
            pkPlot, pkAttacker, CombatTypes::COMBAT_RELIGIOUS, handle, nullptr, MEMBER_DEFENDER);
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
    if (GetDefenderCount(pkCombatResults->GetLocation(), pkDefender->GetOwner(), true) > 1)
        bAdvance = false;
    pkCombatResults->SetAttackerAdvances(bAdvance);
    pkCombatResults->SetDefenderRetaliates(true);
    return true;
}

// Linux XP2 RVA 0x28cbbe0
void Manager::ResolveCombat(Results& kResults) {
    const auto& visibility = Context::Globals::GetLocalPlayerVisibility();
    auto* pkAttacker = kResults.GetUnit(MEMBER_ATTACKER);
    if (pkAttacker)
        Reporting::Event::Send(0xc1300ee7u, pkAttacker->GetComponentID(),
            static_cast<int>(visibility.GetRevealedState(pkAttacker)));
    auto* pkDefender = kResults.GetUnit(MEMBER_DEFENDER);
    if (pkDefender)
        Reporting::Event::Send(0xc1300ee7u, pkDefender->GetComponentID(),
            static_cast<int>(visibility.GetRevealedState(pkDefender)));
    auto* pkInterceptor = kResults.GetUnit(MEMBER_INTERCEPTOR);
    if (pkInterceptor)
        Reporting::Event::Send(0xc1300ee7u, pkInterceptor->GetComponentID(),
            static_cast<int>(visibility.GetRevealedState(pkInterceptor)));

    auto* pkAttackingDistrict = kResults.GetDistrict(MEMBER_ATTACKER);
    // Both district lookups in XP2 pass MEMBER_ATTACKER (0x28cbcf8 and 0x28cbd07).
    auto* pkDefendingDistrict = kResults.GetDistrict(MEMBER_ATTACKER);
    uint uiParentEventID = 0;
    bool bVisualize = false;
    if (visibility.IsVisible(kResults.GetLocation())) {
        bVisualize = true;
    } else {
        if (kResults.GetUnit(MEMBER_ATTACKER) &&
            visibility.IsVisible(kResults.GetUnit(MEMBER_ATTACKER)->GetLocation()))
            bVisualize = true;
        else if (kResults.GetUnit(MEMBER_DEFENDER) &&
                 visibility.IsVisible(kResults.GetUnit(MEMBER_DEFENDER)->GetLocation()))
            bVisualize = true;
        if (kResults.GetType() == CombatTypes::COMBAT_ICBM && !pkAttacker) {
            auto* pkDistrict = kResults.GetDistrict(MEMBER_ATTACKER);
            if (pkDistrict && visibility.IsVisible(pkDistrict->GetLocation())) {
                bVisualize = true;
            }
        }
    }
    kResults.SetVisualizeCombat(bVisualize);
    kResults.SetAttackerAdvancedVisualization(bVisualize);

    Data::TypedVariantMap report;
    kResults.Write(report);
    uiParentEventID = Reporting::Event::Send(0x8256dbe1u, report);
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
                pkAttacker->EditFormation()->FinishMoves();
            }
            pkAttacker->EditFormation()->SyncMovesRemaining();
        }
        if (pkAttacker->GetCombatModifiers().CanForceRetreat()) {
            if (pkDefender) TryForcedRetreat(pkAttacker, pkDefender, kResults, uiParentEventID);
        }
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
            const char* attackerName = nullptr;
            const char* defenderName = nullptr;
            if (pkAttacker) attackerName = pkAttacker->GetDefinition()->GetTypeName();
            if (pkDefender) defenderName = pkDefender->GetDefinition()->GetTypeName();
            if (pkAttackingDistrict) attackerName = pkAttackingDistrict->GetDefinition()->GetTypeName();
            if (pkDefendingDistrict) defenderName = pkDefendingDistrict->GetDefinition()->GetTypeName();
            Player::ComponentID attackerId = kResults.GetCombatMember(MEMBER_ATTACKER)->GetID();
            Player::ComponentID defenderId = kResults.GetCombatMember(MEMBER_DEFENDER)->GetID();
            log->Message("%d, %d, %d, %d:%d, %d:%d, %s, %s, %d, %d, %d, %d, %d, %d",
                Context::Globals::GetGame()->GetCurrentGameTurn(),
                static_cast<int>(attackerId.GetPlayer()), static_cast<int>(defenderId.GetPlayer()),
                static_cast<int>(attackerId.GetType()), static_cast<int>(defenderId.GetType()),
                static_cast<int>(attackerId.GetID()), static_cast<int>(defenderId.GetID()),
                attackerName ? attackerName : "UNKNOWN", defenderName ? defenderName : "UNKNOWN",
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

// Linux XP2 RVA 0x28d63e0
void Manager::ResolveMeleeUnitVsUnitCombat(const Results& kResults, uint uiParentEventID) {
    Unit::Instance* pkAttacker = kResults.GetUnit(MEMBER_ATTACKER);
    Unit::Instance* pkDefender = kResults.GetUnit(MEMBER_DEFENDER);
    const Map::Plot::Instance* pkTargetPlot =
        Context::Globals::GetMap()->GetPlot(kResults.GetLocation());
    if (!pkTargetPlot && pkDefender)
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

            Reporting::Event::Send(0x754cbd1bu,
                pkAttacker->GetComponentID(), pkDefender->GetComponentID());
            Localization::String szString;
            szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_ATTACKING");
            szString << Unit::CManager::GetTypeName(pkAttacker)
                << Unit::CManager::GetTypeName(pkDefender) << iDamageToAttacker;
            Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);
            SendUnitDeathNotification(pkAttacker, pkDefender, kResults.GetLocation(), szString);
            szString = Localization::Lookup("LOC_COMBAT_YOU_KILLED_ENEMY_UNIT");
            szString << Unit::CManager::GetOwnerCivilizationAdjective(pkDefender)
                << Unit::CManager::GetTypeName(pkDefender);
            szString << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
                << Unit::CManager::GetTypeName(pkAttacker);
            szString << iDamageToAttacker;
            Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);
        } else if (pkDefender->IsDead()) {
            RelicSource eRelicSource = pkDefender->GetReligion().IsRelicUponDeath();
            if (eRelicSource == RelicSource::RELIC_SOURCE_GOVERNOR)
                Context::Globals::EditPlayer(pkDefender->GetOwner()).EditReligion().CreateRelic(
                    pkDefender->GetLocation(), eRelicSource);

            Reporting::Event::Send(0x754cbd1bu,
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
            if (bCanCaptureCombatUnits && pkDefender->GetDomain() == pkAttacker->GetDomain()) {
                if (TryCaptureUnit(pkDefender, pkAttacker, pkTargetPlot->GetLocation(),
                        pkCombat->GetCaptureUnitType(), bCanCaptureCombatUnits, Player::CityID()) ==
                        CaptureResultTypes::CAPTURE_RESULT_CAPTURED) {
                    Localization::String szString;
                    szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_CAPTURED_ENEMY_UNIT");
                    szString << Unit::CManager::GetTypeName(pkAttacker)
                        << Unit::CManager::GetTypeName(pkDefender);
                    Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);
                    szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_WAS_CAPTURED_BY_ENEMY_UNIT");
                    szString << Unit::CManager::GetTypeName(pkDefender)
                        << Unit::CManager::GetTypeName(pkAttacker);
                    Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);
                    bCombatUnitCaptured = true;
                }
            }
            if (!bCombatUnitCaptured) {
                Localization::String szString;
                szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DESTROYED_ENEMY");
                szString << Unit::CManager::GetTypeName(pkAttacker) << iDamageToAttacker
                    << Unit::CManager::GetTypeName(pkDefender);
                Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);
                szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_DEFENDING");
                szString << Unit::CManager::GetOwnerCivilizationAdjective(pkDefender)
                    << Unit::CManager::GetTypeName(pkDefender);
                szString << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
                    << Unit::CManager::GetTypeName(pkAttacker);
                szString << iDamageToAttacker;
                Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);
                SendUnitDeathNotification(pkDefender, pkAttacker, kResults.GetLocation(), szString);
            }
            combatProposals.ForgetCombat(uiCombatHandle);
        } else {
            Localization::String szString;
            szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_WITHDREW");
            szString << Unit::CManager::GetTypeName(pkAttacker) << iDamageToAttacker
                << Unit::CManager::GetTypeName(pkDefender) << iDamageToDefender;
            Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);
            szString = Localization::Lookup("LOC_COMBAT_ENEMY_UNIT_WITHDREW");
            szString << Unit::CManager::GetTypeName(pkDefender) << iDamageToDefender
                << Unit::CManager::GetTypeName(pkAttacker) << iDamageToAttacker;
            Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);
            if (Context::Globals::GetConfiguration()->IsAnyMultiplayer()) {
                Localization::String szMessage = Localization::Lookup(
                    "LOC_NOTIFICATION_UNIT_ATTACKED_MESSAGE");
                Localization::String szSummary = Localization::Lookup(
                    "LOC_NOTIFICATION_UNIT_ATTACKED_SUMMARY");
                szSummary << Unit::CManager::GetTypeName(pkDefender)
                    << Context::Globals::GetPlayer(pkAttacker->GetOwner()).GetCivilizationDescription();
                Reporting::Notification::Send(pkDefender->GetOwner(),
                    0x1ed7d191u, pkDefender->GetLocation(),
                    szMessage, szSummary);
            }
        }
    }

    if (pkAttacker) Unit::Operations::Manager::Edit().Clear(pkAttacker);
    if (pkDefender) Unit::Operations::Manager::Edit().Clear(pkDefender);
    if (!pkAttacker || pkAttacker->IsDead()) return;
    if (pkAttacker->IsSuicide()) {
        Unit::Manager::Edit().Kill(pkAttacker, true, PlayerTypes::NO_PLAYER);
    } else {
        Formation::Instance* pkAttackerFormation = pkAttacker->EditFormation();
        if (pkTargetPlot) {
            const Map::Plot::Instance* pkFromPlot =
                Context::Globals::GetMap()->GetPlot(pkAttacker->GetLocation());
            FixedPoint xMovementCost = Formation::Movement::MovementCost(pkAttackerFormation,
                pkFromPlot, pkTargetPlot, pkTargetPlot,
                pkAttackerFormation->GetBaseMoves((pkTargetPlot->IsWater()
                ? DomainTypes::DOMAIN_SEA : DomainTypes::NO_DOMAIN)),
                FixedPoint(pkAttackerFormation->GetMaxMoves()), FixedPoint(0), 0);
            const Map::ComponentIDFixedVector& kPlotUnits = Context::Globals::GetMap()->GetUnits().GetUnits(
                pkTargetPlot->GetLocation(), pkAttackerFormation->GetLocationLayer());
            bool bEnemyCombatUnit = false;
            if (kResults.GetAttackerAdvances() &&
                    !(Unit::Placement::HasVisibleEnemyUnit(pkAttackerFormation, kPlotUnits,
                        &bEnemyCombatUnit) && bEnemyCombatUnit) &&
                    !IsEnemyDefensibleDistrict(pkTargetPlot->GetLocation(), pkAttacker->GetOwner())) {
                pkAttackerFormation->ChangeMovesRemaining(-xMovementCost);
                bool bCaptureCancelsAdvance = false;
                for (int i = static_cast<int>(kPlotUnits.size() - 1); i >= 0; --i) {
                    Unit::Instance* pkPlotUnit = Unit::CManager::EditUnit(kPlotUnits[i]);
                    if (!pkPlotUnit) continue;
                    if (!pkPlotUnit->IsDelayedDeath() && !pkPlotUnit->IsCombat() &&
                            Context::Globals::GetPlayer(pkAttackerFormation->GetOwner()).IsAtWarWith(
                                pkPlotUnit->GetOwner()) &&
                            TryCaptureUnit(pkPlotUnit, pkAttacker, pkPlotUnit->GetLocation(),
                                UnitTypes::NO_UNIT, false, Player::CityID()) ==
                                CaptureResultTypes::CAPTURE_RESULT_FAILED) {
                        Unit::Manager::Edit().Kill(pkPlotUnit, true, pkAttackerFormation->GetOwner());
                        Localization::String szString;
                        szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DESTROYED_ENEMY");
                        szString << Unit::CManager::GetTypeName(pkAttacker)
                            << Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS()
                            << Unit::CManager::GetTypeName(pkPlotUnit);
                        Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);
                        szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_DEFENDING");
                        szString << Unit::CManager::GetOwnerCivilizationAdjective(pkPlotUnit)
                            << Unit::CManager::GetTypeName(pkPlotUnit);
                        szString << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
                            << Unit::CManager::GetTypeName(pkAttacker) << 0;
                        SendUnitDeathNotification(pkPlotUnit, pkAttacker,
                            kResults.GetLocation(), szString);
                        if (pkPlotUnit->GetReligion().GetReligiousStrength() > 0) {
                            auto& kPlayer = Context::Globals::GetPlayer(pkAttackerFormation->GetOwner());
                            kPlayer.EditReligion().ApplyReligiousCombatImpact(ReligionTypes::NO_RELIGION,
                                pkPlotUnit->GetReligion().GetReligionType(), pkTargetPlot->GetLocation(),
                                pkAttackerFormation->GetOwner(), true);
                        }
                    }
                    if (bCombatUnitCaptured && pkPlotUnit->IsCombat()) bCaptureCancelsAdvance = true;
                }
                if (!bCaptureCancelsAdvance) {
                    if (kResults.GetAttackerAdvancedVisualization()) {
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
                } else {
                    Unit::Placement::Set(pkAttackerFormation, pkAttacker->GetLocation(), 3, 1);
                    Unit::Placement::CompleteMovement(pkAttackerFormation);
                }
            } else {
                pkAttacker->ChangeMovesRemaining(-xMovementCost);
                pkAttackerFormation->SyncMovesRemaining();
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
    if (!pkTargetPlot && pkDefender)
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
            szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_ATTACKED_ENEMY_DISTRICT_DEFENSES");
            szString << Unit::CManager::GetTypeName(pkAttacker)
                << City::CManager::GetTypeName(pkDefender) << iDamageToDistrict
                << iDamageToDistrictDefenses;
            Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);
            szString = Localization::Lookup("LOC_COMBAT_YOUR_DISTRICT_DEFENSE_WAS_ATTACKED_BY_ENEMY");
            szString << City::CManager::GetTypeName(pkDefender)
                << Unit::CManager::GetTypeName(pkAttacker) << iDamageToDistrict
                << iDamageToDistrictDefenses;
            Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);
        } else {
            City::Manager::ChangeDamage(pkDefender, iDamageToDistrict,
                DefenseTypes::DISTRICT_DEFENSE_GARRISON, pkAttacker->GetOwner());
            szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_ATTACKED_ENEMY_DISTRICT");
            szString << Unit::CManager::GetTypeName(pkAttacker)
                << City::CManager::GetTypeName(pkDefender) << iDamageToDistrict;
            Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);
            szString = Localization::Lookup("LOC_COMBAT_YOUR_DISTRICT_WAS_ATTACKED_BY_ENEMY");
            szString << City::CManager::GetTypeName(pkDefender)
                << Unit::CManager::GetTypeName(pkAttacker) << iDamageToDistrict;
            Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);
        }

        pkAttacker->EditExperience().ChangeExperience(kResults.GetExperience(MEMBER_ATTACKER));
        AwardJointWarExperience(pkDefender->GetOwner(), pkAttacker->GetOwner(),
            kResults.GetLocation(), kResults.GetExperience(MEMBER_DEFENDER));

        if (pkAttacker->IsDead()) {
            RelicSource eRelicSource = pkAttacker->GetReligion().IsRelicUponDeath();
            if (eRelicSource == RelicSource::RELIC_SOURCE_GOVERNOR)
                Context::Globals::EditPlayer(pkAttacker->GetOwner()).EditReligion().CreateRelic(
                    pkAttacker->GetLocation(), eRelicSource);

            Reporting::Event::Send(0x754cbd1bu,
                pkAttacker->GetComponentID(), pkDefender->GetComponentID());
            Localization::String szDeathString;
            szDeathString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_ATTACKING");
            szDeathString << Unit::CManager::GetTypeName(pkAttacker)
                << City::CManager::GetTypeName(pkDefender) << iDamageToAttacker;
            Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szDeathString);
            SendUnitDeathNotification(pkAttacker, nullptr, kResults.GetLocation(), szDeathString);
            szDeathString = Localization::Lookup("LOC_COMBAT_YOU_KILLED_ENEMY_UNIT_DEFENDING_CITY");
            szDeathString << City::CManager::GetOwnerCivilizationAdjective(pkDefender)
                << pkDefender->GetCity()->GetName();
            szDeathString << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
                << Unit::CManager::GetTypeName(pkAttacker);
            szDeathString << iDamageToAttacker;
            Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szDeathString);
        } else {
            Localization::String szCaptureString;
            if (pkDefender->HasMaxDamage() && pkDefender->IsCityCenter()) {
                szCaptureString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_CAPTURED_ENEMY_CITY");
                szCaptureString << Unit::CManager::GetTypeName(pkAttacker) << iDamageToAttacker
                    << pkDefender->GetCity()->GetName();
                Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szCaptureString);
                szCaptureString = Localization::Lookup("LOC_COMBAT_YOUR_CITY_WAS_CAPTURED");
                szCaptureString << pkDefender->GetCity()->GetName()
                    << Unit::CManager::GetTypeName(pkAttacker);
                Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szCaptureString);
            }
            if (pkDefender->HasMaxDamage())
                Capture(pkDefender, pkAttacker->GetOwner(), pkAttacker);
        }
    }

    if (pkAttacker) Unit::Operations::Manager::Edit().Clear(pkAttacker);
    if (pkAttacker && !pkAttacker->IsDead()) {
        if (pkAttacker->IsSuicide()) {
            Unit::Manager::Edit().Kill(pkAttacker, true, PlayerTypes::NO_PLAYER);
            return;
        }

        Formation::Instance* pkAttackerFormation = pkAttacker->EditFormation();
        if (!pkTargetPlot) return;
        const Map::Plot::Instance* pkFromPlot = Map::GetInstance().GetPlot(pkAttacker->GetLocation());
        FixedPoint xMovementCost = Formation::Movement::MovementCost(pkAttackerFormation,
            pkFromPlot, pkTargetPlot, pkTargetPlot,
            pkAttackerFormation->GetBaseMoves((pkTargetPlot->IsWater()
            ? DomainTypes::DOMAIN_SEA : DomainTypes::NO_DOMAIN)),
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

// Linux XP2 RVA 0x28d89a0
void Manager::ResolveRangedUnitVsUnitCombat(const Results& kResults, uint uiParentEventID) {
    Unit::Instance* pkAttacker = kResults.GetUnit(CombatMemberTypes::MEMBER_ATTACKER);
    Unit::Instance* pkDefender = kResults.GetUnit(CombatMemberTypes::MEMBER_DEFENDER);
    const Map::Plot::Instance* pkTargetPlot = Context::Globals::GetMap()->GetPlot(kResults.GetLocation());
    if (!pkTargetPlot && pkDefender)
        pkTargetPlot = Context::Globals::GetMap()->GetPlot(pkDefender->GetLocation());
    if (!pkAttacker || !pkDefender || !pkTargetPlot) return;

    const int iDamageToDefender = kResults.GetDamageTo(CombatMemberTypes::MEMBER_DEFENDER);
    const int iDamageToAttacker = kResults.GetDamageTo(CombatMemberTypes::MEMBER_ATTACKER);
    Unit::Manager::Edit().ChangeDamage(pkDefender, iDamageToDefender, pkAttacker->GetOwner());
    pkAttacker->EditExperience().ChangeExperience(
        kResults.GetExperience(CombatMemberTypes::MEMBER_ATTACKER));
    pkDefender->EditExperience().ChangeExperience(
        kResults.GetExperience(CombatMemberTypes::MEMBER_DEFENDER));
    AwardJointWarExperience(pkDefender->GetOwner(), pkAttacker->GetOwner(),
        kResults.GetLocation(), kResults.GetExperience(CombatMemberTypes::MEMBER_DEFENDER));
    AwardJointWarExperience(pkAttacker->GetOwner(), pkDefender->GetOwner(),
        kResults.GetLocation(), kResults.GetExperience(CombatMemberTypes::MEMBER_ATTACKER));

    if (pkDefender->IsDead()) {
        Game::Instance* pInstance = Context::Globals::GetGame();
        GameEffects::Instance* gameEffects = pInstance->GetGameEffects();
        GameEffects::CombatProposals& combatProposals = gameEffects->GetCombatProposals();
        GameEffects::ProposedCombat combat(pkAttacker, pkDefender, pkTargetPlot,
            CombatTypes::COMBAT_MELEE);
        const uint handle = combatProposals.ProposeCombat(combat);
        const GameEffects::ProposedCombat* combatReference = combatProposals.GetCombatInfo(handle);
        const bool bCanCaptureCombatUnits = combatReference->CanCaptureCombatUnits();
        bool bUnitCaptured = false;
        if (bCanCaptureCombatUnits && pkDefender->GetDomain() == pkAttacker->GetDomain()) {
            if (TryCaptureUnit(pkDefender, pkAttacker, pkTargetPlot->GetLocation(),
                    combatReference->GetCaptureUnitType(), bCanCaptureCombatUnits,
                    Player::CityID()) ==
                    CaptureResultTypes::CAPTURE_RESULT_CAPTURED) {
                bUnitCaptured = true;
                Localization::String szString;
                szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_CAPTURED_ENEMY_UNIT");
                szString << Unit::CManager::GetTypeName(pkAttacker)
                    << Unit::CManager::GetTypeName(pkDefender);
                Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);

                szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_WAS_CAPTURED_BY_ENEMY_UNIT");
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
            Reporting::Event::Send(0x754cbd1bu,
                pkDefender->GetComponentID(), pkAttacker->GetComponentID());
            Localization::String szString;
            szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DESTROYED_ENEMY");
            szString << Unit::CManager::GetTypeName(pkAttacker) << iDamageToAttacker
                << Unit::CManager::GetTypeName(pkDefender);
            Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);

            szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_DEFENDING");
            szString << Unit::CManager::GetOwnerCivilizationAdjective(pkDefender)
                << Unit::CManager::GetTypeName(pkDefender);
            szString << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
                << Unit::CManager::GetTypeName(pkAttacker);
            szString << iDamageToAttacker;
            Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);
            SendUnitDeathNotification(pkDefender, pkAttacker, kResults.GetLocation(), szString);
        }
        combatProposals.ForgetCombat(handle);
    } else {
        Localization::String szString;
        szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_BOMBARDED_ENEMY");
        szString << Unit::CManager::GetTypeName(pkAttacker)
            << Unit::CManager::GetTypeName(pkDefender) << iDamageToDefender;
        Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);

        szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_WAS_BOMBARDED_BY_ENEMY");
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
                0x1ed7d191u, pkDefender->GetLocation(),
                szMessage, szSummary);
        }
    }

    Unit::Operations::Manager::Edit().Clear(pkAttacker);
    Unit::Operations::Manager::Edit().Clear(pkDefender);
    pkAttacker->SetEligibleToHeal(pkAttacker->GetHealthModifiers().CanHealAfterAction());
}

// Linux XP2 RVA 0x28d9280
void Manager::ResolveRangedUnitVsDistrictCombat(const Results& kResults, uint uiParentEventID) {
    Unit::Instance* pkAttacker = kResults.GetUnit(CombatMemberTypes::MEMBER_ATTACKER);
    District::Instance* pkDefender = kResults.GetDistrict(CombatMemberTypes::MEMBER_DEFENDER);
    const Map::Plot::Instance* pkTargetPlot = Context::Globals::GetMap()->GetPlot(kResults.GetLocation());
    if (!pkTargetPlot && pkDefender)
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
            szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_ATTACKED_ENEMY_DISTRICT_DEFENSES");
        }
        szString << Unit::CManager::GetTypeName(pkAttacker)
            << City::CManager::GetTypeName(pkDefender)
            << iDamageToDistrict << iDamageToDistrictDefenses;
        Reporting::Status::Send(uiEventID, pkAttacker->GetOwner(), szString);

        {
            szString = Localization::Lookup("LOC_COMBAT_YOUR_DISTRICT_DEFENSE_WAS_ATTACKED_BY_ENEMY");
        }
        szString << City::CManager::GetTypeName(pkDefender)
            << Unit::CManager::GetTypeName(pkAttacker)
            << iDamageToDistrict << iDamageToDistrictDefenses;
        Reporting::Status::Send(uiEventID, pkDefender->GetOwner(), szString);
    } else {
        City::Manager::ChangeDamage(pkDefender, iDamageToDistrict,
            DefenseTypes::DISTRICT_DEFENSE_GARRISON, pkAttacker->GetOwner());

        {
            szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_ATTACKED_ENEMY_DISTRICT");
        }
        szString << Unit::CManager::GetTypeName(pkAttacker)
            << City::CManager::GetTypeName(pkDefender) << iDamageToDistrict;
        Reporting::Status::Send(uiEventID, pkAttacker->GetOwner(), szString);

        {
            szString = Localization::Lookup("LOC_COMBAT_YOUR_DISTRICT_WAS_ATTACKED_BY_ENEMY");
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
    if (!pkTargetPlot && pkDefender)
        pkTargetPlot = Context::Globals::GetMap()->GetPlot(pkDefender->GetLocation());
    if (pkAttacker && pkDefender && pkTargetPlot) {
        pkAttacker->ChangeRemainingAttackCount(-1);
        int iDamageToDefender = kResults.GetDamageTo(CombatMemberTypes::MEMBER_DEFENDER);
        int iDamageToAttacker = kResults.GetDamageTo(CombatMemberTypes::MEMBER_ATTACKER);
        Unit::Manager::Edit().ChangeDamage(pkDefender, iDamageToDefender, pkAttacker->GetOwner());
        pkDefender->EditExperience().ChangeExperience(kResults.GetExperience(CombatMemberTypes::MEMBER_DEFENDER));
        AwardJointWarExperience(pkDefender->GetOwner(), pkAttacker->GetOwner(), kResults.GetLocation(),
            kResults.GetExperience(CombatMemberTypes::MEMBER_DEFENDER));

        if (pkDefender->IsDead()) {
            const RelicSource eRelicSource = pkDefender->GetReligion().IsRelicUponDeath();
            if (eRelicSource == RelicSource::RELIC_SOURCE_GOVERNOR)
                Context::Globals::EditPlayer(pkDefender->GetOwner()).EditReligion().CreateRelic(
                    pkDefender->GetLocation(), eRelicSource);
            Reporting::Event::Send(0x754cbd1bu,
                pkDefender->GetComponentID(), pkAttacker->GetComponentID());
            Localization::String szString;
            szString = Localization::Lookup("LOC_COMBAT_YOUR_DISTRICT_DESTROYED_ENEMY");
            szString << City::CManager::GetName(pkAttacker->GetCity())
                     << Unit::CManager::GetTypeName(pkDefender) << iDamageToAttacker;
            Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);

            szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_DEFENDING");
            szString << Unit::CManager::GetOwnerCivilizationAdjective(pkDefender) << Unit::CManager::GetTypeName(pkDefender);
            szString << City::CManager::GetOwnerCivilizationAdjective(pkAttacker) << City::CManager::GetTypeName(pkAttacker);
            szString << iDamageToAttacker;
            Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);
            SendUnitDeathNotification(pkDefender, nullptr, kResults.GetLocation(), szString);
        } else {
            Localization::String szString;
            szString = Localization::Lookup("LOC_COMBAT_YOUR_DISTRICT_BOMBARDED_ENEMY");
            szString << City::CManager::GetName(pkAttacker->GetCity())
                     << Unit::CManager::GetTypeName(pkDefender) << iDamageToDefender;
            Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);

            szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_WAS_BOMBARDED_BY_ENEMY_DISTRICT");
            szString << Unit::CManager::GetTypeName(pkDefender)
                     << City::CManager::GetTypeName(pkAttacker) << iDamageToDefender;
            Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);

            if (Context::Globals::GetConfiguration()->IsAnyMultiplayer()) {
                Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_UNIT_ATTACKED_MESSAGE");
                Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_UNIT_ATTACKED_SUMMARY");
                szSummary << Unit::CManager::GetTypeName(pkDefender)
                          << Context::Globals::GetPlayer(pkAttacker->GetOwner()).GetCivilizationDescription();
                Reporting::Notification::Send(pkDefender->GetOwner(),
                    0x1ed7d191u, pkDefender->GetLocation(),
                    szMessage, szSummary);
            }
        }

        Unit::Operations::Manager::Edit().Clear(pkDefender);
        Reporting::Event::Send(Reporting::Event::Type(0x47261a7du, 0x599feed4u),
            pkAttacker->GetComponentID());
    }
}

// Linux XP2 RVA 0x28d55f0
void Manager::ResolveAirCombat(const Results& kResults, uint uiParentEventID) {
    if (kResults.GetWMDType() != WMDTypes::NO_WMD) {
        ResolveAirUnitVsLocationCombat(kResults, uiParentEventID);
    } else {
        switch (kResults.GetVersusType()) {
        case CombatVersusTypes::COMBAT_UNIT_VS_UNIT:
            ResolveAirUnitVsUnitCombat(kResults, uiParentEventID);
            break;
        case CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT:
            ResolveAirUnitVsDistrictCombat(kResults, uiParentEventID);
            break;
        case CombatVersusTypes::COMBAT_UNIT_VS_LOCATION:
            ResolveAirUnitVsLocationCombat(kResults, uiParentEventID);
            break;
        default:
            break;
        }
    }
}

// Linux XP2 RVA 0x28dc2f0
static void ResolveAttackerKilledByAntiAir(Unit::Instance* pkAttacker,
        Unit::Instance* pkAntiAir, const Results& kResults, uint uiParentEventID) {
    RelicSource eRelicSource = pkAttacker->GetReligion().IsRelicUponDeath();
    if (eRelicSource == RelicSource::RELIC_SOURCE_GOVERNOR)
        Context::Globals::EditPlayer(pkAttacker->GetOwner()).EditReligion().CreateRelic(
            pkAttacker->GetLocation(), eRelicSource);

    Reporting::Event::Send(0x754cbd1bu,
        pkAttacker->GetComponentID(), pkAntiAir->GetComponentID());
    Localization::String szStringAttacker;
    Localization::String szStringAntiAir;
    szStringAttacker = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_ATTACKING_ANTI_AIR");
    szStringAttacker << Unit::CManager::GetTypeName(pkAttacker)
        << Unit::CManager::GetTypeName(pkAntiAir);
    Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szStringAttacker);
    SendUnitDeathNotification(pkAttacker, pkAntiAir, kResults.GetLocation(), szStringAttacker);

    szStringAntiAir = Localization::Lookup("LOC_COMBAT_YOU_KILLED_ENEMY_UNIT");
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
            0x1ed7d191u, pkAntiAir->GetLocation(),
            szMessage, szSummary);
    }
}

static void ResolveInterceptorKilledByAttacker(Unit::Instance* pkAttacker,
        Unit::Instance* pkInterceptor, const Results& kResults, uint uiParentEventID) {
    const int iAttackerDamage = kResults.GetDamageFrom(MEMBER_INTERCEPTOR);
    const int iInterceptorDamage = kResults.GetDamageTo(MEMBER_INTERCEPTOR);
    Reporting::Event::Send(0x754cbd1bu,
        pkInterceptor->GetComponentID(), pkAttacker->GetComponentID());

    RelicSource eRelicSource = pkInterceptor->GetReligion().IsRelicUponDeath();
    if (eRelicSource == RelicSource::RELIC_SOURCE_GOVERNOR)
        Context::Globals::EditPlayer(pkInterceptor->GetOwner()).EditReligion().CreateRelic(
            pkInterceptor->GetLocation(), eRelicSource);

    Localization::String szString;
    szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DESTROYED_ENEMY");
    szString << Unit::CManager::GetTypeName(pkAttacker) << iAttackerDamage
        << Unit::CManager::GetTypeName(pkInterceptor);
    Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);

    szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_INTERCEPTING");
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

    Reporting::Event::Send(0x754cbd1bu,
        pkAttacker->GetComponentID(), pkInterceptor->GetComponentID());
    Localization::String szString;
    szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_ATTACKING_INTERCEPTED");
    szString << Unit::CManager::GetTypeName(pkAttacker)
        << Unit::CManager::GetTypeName(pkInterceptor) << iInterceptorDamage;
    Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);
    SendUnitDeathNotification(pkAttacker, pkInterceptor, kResults.GetLocation(), szString);

    szString = Localization::Lookup("LOC_COMBAT_YOU_KILLED_ENEMY_UNIT");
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

    szStringAttacker = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_WITHDREW_INTERCEPTED");
    szStringAttacker << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
        << Unit::CManager::GetTypeName(pkAttacker) << iAttackerDamage;
    szStringAttacker << Unit::CManager::GetOwnerCivilizationAdjective(pkInterceptor)
        << Unit::CManager::GetTypeName(pkInterceptor) << iInterceptorDamage;
    Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szStringAttacker);

    szStringInterceptor = Localization::Lookup("LOC_COMBAT_ENEMY_UNIT_WITHDREW_INTERCEPTING");
    szStringInterceptor << Unit::CManager::GetTypeName(pkInterceptor) << iAttackerDamage
        << Unit::CManager::GetTypeName(pkAttacker) << iInterceptorDamage;
    Reporting::Status::Send(uiParentEventID, pkInterceptor->GetOwner(), szStringInterceptor);

    if (Context::Globals::GetConfiguration()->IsAnyMultiplayer()) {
        Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_UNIT_ATTACKED_MESSAGE");
        Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_UNIT_ATTACKED_SUMMARY");
        szSummary << Unit::CManager::GetTypeName(pkInterceptor)
            << Context::Globals::GetPlayer(pkAttacker->GetOwner()).GetCivilizationDescription();
        Reporting::Notification::Send(pkInterceptor->GetOwner(),
            0x1ed7d191u, pkInterceptor->GetLocation(),
            szMessage, szSummary);
    }
}

static void ResolveNonFatalAttackerAntiAir(Unit::Instance* pkAttacker,
        Unit::Instance* pkAntiAir, const Results& kResults, uint uiParentEventID) {
    Localization::String szStringAttacker;
    szStringAttacker = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_WITHDREW_ANTI_AIR");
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
    szStringAntiAir = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DAMAGED_ENEMY");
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
            0x1ed7d191u, pkAntiAir->GetLocation(),
            szMessage, szSummary);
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
    if (!pkTargetPlot && pkDefender)
        pkTargetPlot = Context::Globals::GetMap()->GetPlot(pkDefender->GetLocation());
    if (!pkAttacker || !pkDefender || !pkTargetPlot) return;

    const int iDamageToDefender = kResults.GetDamageTo(MEMBER_DEFENDER);
    const int iDamageToAttacker = kResults.GetDamageTo(MEMBER_ATTACKER);
    bool bAttackerKilledByInterceptor = false;
    bool bAttackerKilledByAA = false;
    bool bAttackerKilledByDefender = false;
    {
        int iAttackerMaxDamage = pkAttacker->GetMaxDamage();
        int iStartingDamage = pkAttacker->GetDamage();
        int iDamageAfterInterceptor = iStartingDamage + kResults.GetDamageFrom(MEMBER_INTERCEPTOR);
        int iDamageAfterAA = iDamageAfterInterceptor + kResults.GetDamageFrom(MEMBER_ANTI_AIR);
        int iDamageAfterDefender = iDamageAfterAA + kResults.GetDamageFrom(MEMBER_DEFENDER);
        int iCheck = kResults.GetFinalDamageTo(MEMBER_ATTACKER);
        (void)iCheck;
        if (iDamageAfterInterceptor >= iAttackerMaxDamage)
            bAttackerKilledByInterceptor = true;
        else if (iDamageAfterAA >= iAttackerMaxDamage)
            bAttackerKilledByAA = true;
        else if (iDamageAfterDefender >= iAttackerMaxDamage)
            bAttackerKilledByDefender = true;
    }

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

    if (pkAntiAir && !bAttackerKilledByInterceptor) {
        if (bAttackerKilledByAA)
            ResolveAttackerKilledByAntiAir(pkAttacker, pkAntiAir, kResults, uiParentEventID);
        else
            ResolveNonFatalAttackerAntiAir(pkAttacker, pkAntiAir, kResults, uiParentEventID);
    }

    if (!bAttackerKilledByInterceptor && !bAttackerKilledByAA) {
        if (bAttackerKilledByDefender) {
            const RelicSource eRelicSource = pkAttacker->GetReligion().IsRelicUponDeath();
            if (eRelicSource == RelicSource::RELIC_SOURCE_GOVERNOR)
                Context::Globals::EditPlayer(pkAttacker->GetOwner()).EditReligion().CreateRelic(
                    pkAttacker->GetLocation(), eRelicSource);
            Reporting::Event::Send(0x754cbd1bu,
                pkAttacker->GetComponentID(), pkDefender->GetComponentID());
            Localization::String szString;
            szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_ATTACKING");
            szString << Unit::CManager::GetTypeName(pkAttacker)
                << Unit::CManager::GetTypeName(pkDefender) << iDamageToDefender;
            Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);
            SendUnitDeathNotification(pkAttacker, pkDefender, kResults.GetLocation(), szString);
            szString = Localization::Lookup("LOC_COMBAT_YOU_KILLED_ENEMY_UNIT");
            szString << Unit::CManager::GetOwnerCivilizationAdjective(pkDefender)
                << Unit::CManager::GetTypeName(pkDefender);
            szString << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
                << Unit::CManager::GetTypeName(pkAttacker);
            szString << kResults.GetDamageFrom(MEMBER_DEFENDER);
            Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);
        } else if (pkDefender->IsDead()) {
            const RelicSource eRelicSource = pkDefender->GetReligion().IsRelicUponDeath();
            if (eRelicSource == RelicSource::RELIC_SOURCE_GOVERNOR)
                Context::Globals::EditPlayer(pkDefender->GetOwner()).EditReligion().CreateRelic(
                    pkDefender->GetLocation(), eRelicSource);
            Reporting::Event::Send(0x754cbd1bu,
                pkDefender->GetComponentID(), pkAttacker->GetComponentID());
            Localization::String szString;
            szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DESTROYED_ENEMY");
            szString << Unit::CManager::GetTypeName(pkAttacker)
                << kResults.GetDamageFrom(MEMBER_DEFENDER)
                << Unit::CManager::GetTypeName(pkDefender);
            Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);
            szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_DEFENDING");
            szString << Unit::CManager::GetOwnerCivilizationAdjective(pkDefender)
                << Unit::CManager::GetTypeName(pkDefender);
            szString << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
                << Unit::CManager::GetTypeName(pkAttacker);
            szString << kResults.GetDamageFrom(MEMBER_DEFENDER);
            Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);
            SendUnitDeathNotification(pkDefender, pkAttacker, kResults.GetLocation(), szString);
        } else {
            Localization::String szStringAttacker;
            Localization::String szStringDefender;
            if (kResults.GetAttackIsRanged()) {
                szStringAttacker = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_STRAFED_ENEMY");
                szStringAttacker << Unit::CManager::GetTypeName(pkAttacker)
                    << Unit::CManager::GetTypeName(pkDefender) << iDamageToDefender;
                szStringDefender = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_WAS_STRAFED_BY_ENEMY");
                szStringDefender << Unit::CManager::GetTypeName(pkDefender)
                    << Unit::CManager::GetTypeName(pkAttacker) << iDamageToDefender;
            } else if (kResults.GetAttackIsBombard()) {
                szStringAttacker = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_BOMBARDED_ENEMY");
                szStringAttacker << Unit::CManager::GetTypeName(pkAttacker)
                    << Unit::CManager::GetTypeName(pkDefender) << iDamageToDefender;
                szStringDefender = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_WAS_BOMBARDED_BY_ENEMY");
                szStringDefender << Unit::CManager::GetTypeName(pkDefender)
                    << Unit::CManager::GetTypeName(pkAttacker) << iDamageToDefender;
            } else if (kResults.GetType() == CombatTypes::COMBAT_AIR) {
                if (!kResults.GetDefenderRetaliates()) {
                    if (pkAttacker->GetBombardCombat() > 0) {
                        szStringAttacker = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_BOMBARDED_ENEMY");
                        szStringAttacker << Unit::CManager::GetTypeName(pkAttacker)
                            << Unit::CManager::GetTypeName(pkDefender) << iDamageToDefender;
                        szStringDefender = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_WAS_BOMBARDED_BY_ENEMY");
                        szStringDefender << Unit::CManager::GetTypeName(pkDefender)
                            << Unit::CManager::GetTypeName(pkAttacker) << iDamageToDefender;
                    } else {
                        szStringAttacker = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_STRAFED_ENEMY");
                        szStringAttacker << Unit::CManager::GetTypeName(pkAttacker)
                            << Unit::CManager::GetTypeName(pkDefender) << iDamageToDefender;
                        szStringDefender = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_WAS_STRAFED_BY_ENEMY");
                        szStringDefender << Unit::CManager::GetTypeName(pkDefender)
                            << Unit::CManager::GetTypeName(pkAttacker) << iDamageToDefender;
                    }
                } else {
                    szStringAttacker = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_WITHDREW");
                    szStringAttacker << Unit::CManager::GetTypeName(pkAttacker)
                        << kResults.GetDamageFrom(MEMBER_DEFENDER)
                        << Unit::CManager::GetTypeName(pkDefender) << iDamageToDefender;
                    szStringDefender = Localization::Lookup("LOC_COMBAT_ENEMY_UNIT_WITHDREW");
                    szStringDefender << Unit::CManager::GetTypeName(pkDefender) << iDamageToDefender
                        << Unit::CManager::GetTypeName(pkAttacker)
                        << kResults.GetDamageFrom(MEMBER_DEFENDER);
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
                    0x1ed7d191u, pkDefender->GetLocation(),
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

// Linux XP2 RVA 0x28db470
void Manager::ResolveAirUnitVsDistrictCombat(const Results& kResults, uint uiParentEventID) {
    Unit::Instance* pkAttacker = kResults.GetUnit(MEMBER_ATTACKER);
    District::Instance* pkDefender = kResults.GetDistrict(MEMBER_DEFENDER);
    Unit::Instance* pkInterceptor = kResults.GetUnit(MEMBER_INTERCEPTOR);
    Unit::Instance* pkAntiAir = kResults.GetUnit(MEMBER_ANTI_AIR);
    const Map::Plot::Instance* pkTargetPlot =
        Context::Globals::GetMap()->GetPlot(kResults.GetLocation());
    if (!pkTargetPlot && pkDefender)
        pkTargetPlot = Context::Globals::GetMap()->GetPlot(pkDefender->GetLocation());
    if (!pkAttacker || !pkDefender || !pkTargetPlot) return;

    const int iDamageToAttacker = kResults.GetDamageTo(MEMBER_ATTACKER);
    const int iDamageToDistrict = kResults.GetDamageTo(MEMBER_DEFENDER);
    const int iDamageToDistrictDefenses = kResults.GetDefenseDamageTo(MEMBER_DEFENDER);
    bool bAttackerKilledByInterceptor = false;
    bool bAttackerKilledByAA = false;
    {
        int iAttackerMaxDamage = pkAttacker->GetMaxDamage();
        int iStartingDamage = pkAttacker->GetDamage();
        int iDamageAfterInteceptor = iStartingDamage + kResults.GetDamageFrom(MEMBER_INTERCEPTOR);
        int iDamageAfterAA = iDamageAfterInteceptor + kResults.GetDamageFrom(MEMBER_ANTI_AIR);
        int iCheck = kResults.GetFinalDamageTo(MEMBER_ATTACKER);
        (void)iCheck;
        if (iDamageAfterInteceptor >= iAttackerMaxDamage)
            bAttackerKilledByInterceptor = true;
        else if (iDamageAfterAA >= iAttackerMaxDamage)
            bAttackerKilledByAA = true;
    }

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
        szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_ATTACKED_ENEMY_DISTRICT_DEFENSES");
        szString << Unit::CManager::GetTypeName(pkAttacker)
            << City::CManager::GetTypeName(pkDefender) << iDamageToDistrict
            << iDamageToDistrictDefenses;
        Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);
        szString = Localization::Lookup("LOC_COMBAT_YOUR_DISTRICT_DEFENSE_WAS_ATTACKED_BY_ENEMY");
        szString << City::CManager::GetTypeName(pkDefender)
            << Unit::CManager::GetTypeName(pkAttacker) << iDamageToDistrict
            << iDamageToDistrictDefenses;
        Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);
    } else {
        City::Manager::ChangeDamage(pkDefender, iDamageToDistrict,
            DefenseTypes::DISTRICT_DEFENSE_GARRISON, pkAttacker->GetOwner());
        szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_ATTACKED_ENEMY_DISTRICT");
        szString << Unit::CManager::GetTypeName(pkAttacker)
            << City::CManager::GetTypeName(pkDefender) << iDamageToDistrict;
        Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);
        szString = Localization::Lookup("LOC_COMBAT_YOUR_DISTRICT_WAS_ATTACKED_BY_ENEMY");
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

// Linux XP2 RVA 0x28d9cf0
void Manager::ResolveAirUnitVsLocationCombat(const Results& kResults, uint uiParentEventID) {
    Unit::Instance* pkAttacker = kResults.GetUnit(MEMBER_ATTACKER);
    Unit::Instance* pkInterceptor = kResults.GetUnit(MEMBER_INTERCEPTOR);
    Unit::Instance* pkAntiAir = kResults.GetUnit(MEMBER_ANTI_AIR);
    const Map::Plot::Instance* pkTargetPlot =
        Context::Globals::GetMap()->GetPlot(kResults.GetLocation());
    if (!pkAttacker || !pkTargetPlot) return;

    bool bAttackerKilledByInterceptor = false;
    bool bAttackerKilledByAA = false;
    {
        int iAttackerMaxDamage = pkAttacker->GetMaxDamage();
        int iStartingDamage = pkAttacker->GetDamage();
        int iDamageAfterInteceptor = iStartingDamage + kResults.GetDamageFrom(MEMBER_INTERCEPTOR);
        int iDamageAfterAA = iDamageAfterInteceptor + kResults.GetDamageFrom(MEMBER_ANTI_AIR);
        int iCheck = kResults.GetFinalDamageTo(MEMBER_ATTACKER);
        (void)iCheck;
        if (iDamageAfterInteceptor >= iAttackerMaxDamage)
            bAttackerKilledByInterceptor = true;
        else if (iDamageAfterAA >= iAttackerMaxDamage)
            bAttackerKilledByAA = true;
    }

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
        } else if (bAttackerKilledByInterceptor) {
            ResolveAttackerKilledByInterceptor(pkAttacker, pkInterceptor,
                kResults, uiParentEventID);
        } else {
            ResolveNonFatalAttackerInterception(pkAttacker, pkInterceptor,
                kResults, uiParentEventID);
        }
    }

    if (pkAntiAir && !bAttackerKilledByInterceptor) {
        if (bAttackerKilledByAA)
            ResolveAttackerKilledByAntiAir(pkAttacker, pkAntiAir, kResults, uiParentEventID);
        else
            ResolveNonFatalAttackerAntiAir(pkAttacker, pkAntiAir, kResults, uiParentEventID);
    }

    const int iDamageToAttackerFromInterceptor = kResults.GetDamageFrom(MEMBER_INTERCEPTOR);
    const int iDamageToInterceptor = kResults.GetDamageTo(MEMBER_INTERCEPTOR);
    (void)iDamageToAttackerFromInterceptor;
    (void)iDamageToInterceptor;
    PlayerTypes eDefendingPlayer =
        Context::Globals::EditMap()->EditPlot(kResults.GetLocation())->GetOwner();
    if (kResults.GetWMDType() != WMDTypes::NO_WMD && kResults.GetWMDStatus() == WMD_OK) {
        DetonateWMD(pkAttacker->GetOwner(), kResults.GetWMDType(), kResults.GetLocation());
        Localization::String szString;
        szString = Localization::Lookup("LOC_COMBAT_YOUR_WMD_SUCCEEDED");
        szString << Unit::CManager::GetTypeName(pkAttacker);
        Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);

        szString = Localization::Lookup("LOC_COMBAT_ENEMY_WMD_SUCCEEDED");
        szString << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
                 << Unit::CManager::GetTypeName(pkAttacker);
        Reporting::Status::Send(uiParentEventID, eDefendingPlayer, szString);
    } else if (kResults.GetWMDStatus() == WMD_FAIL_ATTACKER_LOW_HEALTH) {
        Player::Instance& pkPlayer = Context::Globals::GetPlayer(pkAttacker->GetOwner());
        pkPlayer.EditWMDs().ChangeWeaponCount(kResults.GetWMDType(), -1);
        Localization::String szString;
        szString = Localization::Lookup("LOC_COMBAT_YOUR_WMD_FAILED_HIGH_DAMAGE");
        szString << Unit::CManager::GetTypeName(pkAttacker);
        Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);

        szString = Localization::Lookup("LOC_COMBAT_ENEMY_WMD_FAILED_HIGH_DAMAGE");
        szString << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
                 << Unit::CManager::GetTypeName(pkAttacker) << kResults.GetDamageTo(MEMBER_ATTACKER);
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
            Map::Improvement::Builder& kBuilder = Context::Globals::EditMap()->GetImprovementBuilder();
            kBuilder.SetImprovementPillaged(pkPlot, true, pkAttacker->GetOwner());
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
                } else if (pkDistrict->IsComplete() && !pkDistrict->IsPillaged()) {
                    const auto& kDistrictDefinitions = Definitions::GetDistrictDefinitions();
                    if (!kDistrictDefinitions.At(static_cast<uint>(pkDistrict->GetType()))->IsInternalOnly()) {
                        eDistrictToPillage = pkDistrict->GetType();
                        pkCity->EditDistricts().SetPillaged(pkDistrict->GetType(), pkDistrict->GetLocation(),
                            true, pkAttacker->GetOwner(), CityTransferTypes::NO_TRANSFER_TYPE);
                        bPillageComplete = true;
                    }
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

// Linux XP2 RVA 0x28d5660
void Manager::ResolveICBMCombat(const Results& kResults, uint uiParentEventID) {
    if (kResults.GetUnit(MEMBER_ATTACKER)) ResolveUnitICBMCombat(kResults, uiParentEventID);
    else if (kResults.GetDistrict(MEMBER_ATTACKER)) ResolveDistrictICBMCombat(kResults, uiParentEventID);
}

// Linux XP2 RVA 0x28dd7e0
void Manager::ResolveUnitICBMCombat(const Results& kResults, uint uiParentEventID) {
    (void)uiParentEventID;
    auto * pkAttacker = kResults.GetUnit(MEMBER_ATTACKER);
    const auto * pkTargetPlot = Context::Globals::GetMap()->GetPlot(kResults.GetLocation());
    if (pkAttacker && pkTargetPlot) {
        if (kResults.GetWMDStatus() == WMD_OK) {
            DetonateWMD(pkAttacker->GetOwner(), kResults.GetWMDType(), kResults.GetLocation());
        } else if (kResults.GetWMDStatus() == WMD_FAIL_ATTACKER_LOW_HEALTH) {
            Player::Instance & pkPlayer = Context::Globals::GetPlayer(pkAttacker->GetOwner());
            pkPlayer.EditWMDs().ChangeWeaponCount(kResults.GetWMDType(), -1);
            Localization::String szString = Localization::Lookup("LOC_COMBAT_ICBM_DESTROYED");
            Reporting::Event::Send(Reporting::Event::Type(0x45b517d6u), pkAttacker->GetComponentID(), pkTargetPlot->GetLocation(), szString);
        }
        pkAttacker->EditExperience().ChangeExperience(kResults.GetExperience(MEMBER_ATTACKER));
        Unit::Operations::Manager::Edit().Clear(pkAttacker);
        pkAttacker->SetEligibleToHeal(pkAttacker->GetHealthModifiers().CanHealAfterAction());
    }
}

// Linux XP2 RVA 0x28dd980
void Manager::ResolveDistrictICBMCombat(const Results& kResults, uint uiParentEventID) {
    District::Instance* pkAttacker = kResults.GetDistrict(MEMBER_ATTACKER);
    const Map::Plot::Instance* pkTargetPlot = Context::Globals::GetMap()->GetPlot(kResults.GetLocation());
    if (pkAttacker && pkTargetPlot) {
        if (kResults.GetWMDStatus() == WMD_OK) {
            DetonateWMD(pkAttacker->GetOwner(), kResults.GetWMDType(), kResults.GetLocation());
        } else {
            Player::Instance& pkPlayer = Context::Globals::GetPlayer(pkAttacker->GetOwner());
            pkPlayer.EditWMDs().ChangeWeaponCount(kResults.GetWMDType(), -1);

            Localization::String szString = Localization::Lookup("LOC_COMBAT_ICBM_DESTROYED");
            Reporting::Event::Send(Reporting::Event::Type(0x45b517d6u), pkAttacker->GetComponentID(), pkTargetPlot->GetLocation(), szString);
        }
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
    if (!pkTargetPlot && pkDefender)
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

            Reporting::Event::Send(0x754cbd1bu,
                pkAttacker->GetComponentID(), pkDefender->GetComponentID());
            Localization::String szString;
            szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_ATTACKING");
            szString << Unit::CManager::GetTypeName(pkAttacker)
                << Unit::CManager::GetTypeName(pkDefender) << iDamageToAttacker;
            Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);
            SendUnitDeathNotification(pkAttacker, pkDefender, kResults.GetLocation(), szString);

            szString = Localization::Lookup("LOC_COMBAT_YOU_KILLED_ENEMY_UNIT");
            szString << Unit::CManager::GetOwnerCivilizationAdjective(pkDefender)
                << Unit::CManager::GetTypeName(pkDefender);
            szString << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
                << Unit::CManager::GetTypeName(pkAttacker);
            szString << iDamageToAttacker;
            Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);
        } else if (pkDefender->IsDead()) {
            const RelicSource eRelicSource = pkDefender->GetReligion().IsRelicUponDeath();
            if (eRelicSource == RelicSource::RELIC_SOURCE_RELIGIOUS_UNIT)
                Context::Globals::EditPlayer(pkDefender->GetOwner()).EditReligion().CreateRelic(
                    kDefenderPosition, eRelicSource);

            Reporting::Event::Send(0x754cbd1bu,
                pkDefender->GetComponentID(), pkAttacker->GetComponentID());
            Localization::String szString;
            szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DESTROYED_ENEMY");
            szString << Unit::CManager::GetTypeName(pkAttacker) << iDamageToAttacker
                << Unit::CManager::GetTypeName(pkDefender);
            Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);

            szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_DEFENDING");
            szString << Unit::CManager::GetOwnerCivilizationAdjective(pkDefender)
                << Unit::CManager::GetTypeName(pkDefender);
            szString << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
                << Unit::CManager::GetTypeName(pkAttacker);
            szString << iDamageToAttacker;
            Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);
            SendUnitDeathNotification(pkDefender, pkAttacker, kResults.GetLocation(), szString);
        } else {
            Localization::String szString;
            szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_WITHDREW");
            szString << Unit::CManager::GetTypeName(pkAttacker) << iDamageToAttacker
                << Unit::CManager::GetTypeName(pkDefender) << iDamageToDefender;
            Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);

            szString = Localization::Lookup("LOC_COMBAT_ENEMY_UNIT_WITHDREW");
            szString << Unit::CManager::GetTypeName(pkDefender) << iDamageToDefender
                << Unit::CManager::GetTypeName(pkAttacker) << iDamageToAttacker;
            Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);

            if (Context::Globals::GetConfiguration()->IsAnyMultiplayer()) {
                Localization::String szMessage =
                    Localization::Lookup("LOC_NOTIFICATION_UNIT_ATTACKED_MESSAGE");
                Localization::String szSummary =
                    Localization::Lookup("LOC_NOTIFICATION_UNIT_ATTACKED_SUMMARY");
                szSummary << Unit::CManager::GetTypeName(pkDefender)
                    << Context::Globals::GetPlayer(pkAttacker->GetOwner()).GetCivilizationDescription();
                Reporting::Notification::Send(pkDefender->GetOwner(),
                    0x1ed7d191u, pkDefender->GetLocation(),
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
        const FixedPoint xMovementCost = Formation::Movement::MovementCost(pkAttackerFormation,
            pkFromPlot, pkTargetPlot, pkTargetPlot,
            pkAttackerFormation->GetBaseMoves((pkTargetPlot->IsWater()
            ? DomainTypes::DOMAIN_SEA : DomainTypes::NO_DOMAIN)),
            FixedPoint(pkAttackerFormation->GetMaxMoves()), FixedPoint(0), 0);
        pkAttackerFormation->ChangeMovesRemaining(-xMovementCost);

        const Map::ComponentIDFixedVector& kPlotUnits = Map::GetInstance().GetUnits().GetUnits(
            pkTargetPlot->GetLocation(), pkAttacker->GetLocationLayer());
        bool bEnemyCombatUnit = false;
        bool bAnyEnemyUnitPresent = Unit::Placement::HasVisibleEnemyUnit(
            pkAttackerFormation, kPlotUnits, &bEnemyCombatUnit);
        if (kResults.GetAttackerAdvances() && !bAnyEnemyUnitPresent &&
                !IsEnemyDefensibleDistrict(pkTargetPlot->GetLocation(), pkAttacker->GetOwner())) {
            if (kResults.GetAttackerAdvancedVisualization())
                Unit::Placement::Set(pkAttackerFormation, pkTargetPlot->GetLocation(), 1, 0);
            else {
                Unit::Placement::Set(pkAttackerFormation, pkTargetPlot->GetLocation(), 3, 1);
                Unit::Placement::CompleteMovement(pkAttackerFormation);
            }
        }
    }
    pkAttacker->SetEligibleToHeal(pkAttacker->GetHealthModifiers().CanHealAfterAction());
}

// Linux XP2 RVA 0x28de530
void Manager::AwardPlunder(Unit::Instance* pkUnit, const PlotCoord& kLocation) {
    const Map::Instance* pkMap = Context::Globals::GetMap();
    const Map::Plot::Instance* pkPlot = pkMap->GetPlot(kLocation);
    const DistrictTypes eDistrict = pkPlot->GetCityAttributes().GetDistrictType();
    const ImprovementTypes eImprovement = pkPlot->GetImprovementType();
    Player::Instance& kPlayer = Context::Globals::GetPlayer(pkUnit->GetOwner());
    const bool bIsDistrict = eDistrict != DistrictTypes::NO_DISTRICT;
    const auto eEventType = bIsDistrict
        ? static_cast<Events::EventTypes>(0x6d7163b0u)
        : static_cast<Events::EventTypes>(0x30ae2a3du);
    const PlunderTypes ePlunderType = GetPlunderType(pkUnit, kLocation);

    for (int i = 0; i < static_cast<int>(PlunderTypes::NUM_PLUNDER_TYPES); ++i) {
        Localization::String szString;
        Localization::String szFloaterString;
        int iPlunderAmount = 0;
        if (static_cast<int>(ePlunderType) == i) {
            if (ePlunderType == PlunderTypes::PLUNDER_HEAL)
                iPlunderAmount = GetPlunderAmount(pkUnit, pkPlot->GetLocation(), false);
            else
                iPlunderAmount = GetPlunderAmount(pkUnit, pkPlot->GetLocation(), true);
        }

        int iJointPlunderMultiplier = 0;
        auto aPlunderPartners = kPlayer.GetDiplomacy().GetJointWarPlunderPartners(
            pkPlot->GetOwner(), iJointPlunderMultiplier);
        if (i == static_cast<int>(PlunderTypes::PLUNDER_HEAL))
            iPlunderAmount += GetAdditionalPlunderAmounts(pkUnit, pkPlot->GetLocation(),
                false, static_cast<PlunderTypes>(i));
        else
            iPlunderAmount += GetAdditionalPlunderAmounts(pkUnit, pkPlot->GetLocation(),
                true, static_cast<PlunderTypes>(i));
        if (iPlunderAmount > 0) {
            switch (static_cast<PlunderTypes>(i)) {
            case PlunderTypes::PLUNDER_CULTURE:
                kPlayer.EditCulture().ChangeCurrentCulturalProgress(FixedPoint(iPlunderAmount));
                for (const PlayerTypes ePartner : aPlunderPartners) {
                    if (ePartner != pkUnit->GetOwner())
                        Context::Globals::EditPlayer(ePartner).EditCulture()
                            .ChangeCurrentCulturalProgress(FixedPoint(
                                iPlunderAmount * iJointPlunderMultiplier / 100));
                }
                szString = Localization::Lookup("LOC_PLUNDER_CULTURE");
                szString << iPlunderAmount;
                szFloaterString = Localization::Lookup("LOC_KILL_CULTURE");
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
                szString = Localization::Lookup("LOC_PLUNDER_FAITH");
                szString << iPlunderAmount;
                szFloaterString = Localization::Lookup("LOC_KILL_FAITH");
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
                szString = Localization::Lookup("LOC_PLUNDER_GOLD");
                szString << iPlunderAmount;
                szFloaterString = Localization::Lookup("LOC_KILL_GOLD");
                szFloaterString << iPlunderAmount;
                break;
            case PlunderTypes::PLUNDER_HEAL:
                iPlunderAmount = GetPlunderAmount(pkUnit, kLocation, false);
                pkUnit->ChangeDamage(-iPlunderAmount);
                szString = Localization::Lookup("LOC_PLUNDER_UNIT_HEALED");
                szString << Unit::CManager::GetTypeName(pkUnit);
                break;
            case PlunderTypes::PLUNDER_SCIENCE:
                kPlayer.EditTechs().ChangeCurrentResearchProgress(FixedPoint(iPlunderAmount));
                for (const PlayerTypes ePartner : aPlunderPartners) {
                    if (ePartner != pkUnit->GetOwner())
                        Context::Globals::EditPlayer(ePartner).EditTechs()
                            .ChangeCurrentResearchProgress(FixedPoint(
                                iPlunderAmount * iJointPlunderMultiplier / 100));
                }
                szString = Localization::Lookup("LOC_PLUNDER_SCIENCE");
                szString << iPlunderAmount;
                szFloaterString = Localization::Lookup("LOC_KILL_SCIENCE");
                szFloaterString << iPlunderAmount;
                break;
            default:
                break;
            }

            Reporting::Status::Send(static_cast<uint>(eEventType), pkUnit->GetOwner(), szString);
            if (!szFloaterString.IsEmpty() &&
                    Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation())) {
                Reporting::Event::Send(0x45b517d6u,
                    pkUnit->GetComponentID(), pkUnit->GetLocation(), szFloaterString);
            }

            if (pkUnit->GetReligion().GetDistrictFaithOnPlunder() != 0 && eDistrict != DistrictTypes::NO_DISTRICT) {
                Localization::String szString;
                Localization::String szFloaterString;
                const int iPlunderAmount =
                    pkUnit->GetReligion().GetDistrictFaithOnPlunder();
                kPlayer.EditReligion().ChangeFaithBalance(FixedPoint(
                    pkUnit->GetReligion().GetDistrictFaithOnPlunder()));
                szString = Localization::Lookup("LOC_PLUNDER_FAITH");
                szString << iPlunderAmount;
                szFloaterString = Localization::Lookup("LOC_KILL_FAITH");
                szFloaterString << iPlunderAmount;
                Reporting::Status::Send(static_cast<uint>(eEventType), pkUnit->GetOwner(), szString);
                if (!szFloaterString.IsEmpty() &&
                    Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation())) {
                    Reporting::Event::Send(0x45b517d6u, pkUnit->GetComponentID(),
                        pkUnit->GetLocation(), szFloaterString);
                }
            } else if (pkUnit->GetReligion().GetImprovementFaithOnPlunder() != 0 &&
                    eImprovement != ImprovementTypes::NO_IMPROVEMENT) {
                Localization::String szString;
                Localization::String szFloaterString;
                const int iPlunderAmount =
                    pkUnit->GetReligion().GetImprovementFaithOnPlunder();
                kPlayer.EditReligion().ChangeFaithBalance(FixedPoint(iPlunderAmount));
                szString = Localization::Lookup("LOC_PLUNDER_FAITH");
                szString << iPlunderAmount;
                szFloaterString = Localization::Lookup("LOC_KILL_FAITH");
                szFloaterString << iPlunderAmount;
                Reporting::Status::Send(static_cast<uint>(eEventType), pkUnit->GetOwner(), szString);
                if (!szFloaterString.IsEmpty() &&
                    Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation())) {
                    Reporting::Event::Send(0x45b517d6u, pkUnit->GetComponentID(),
                        pkUnit->GetLocation(), szFloaterString);
                }
            }
        }
    }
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

// Linux XP2 RVA 0x28df210
int Manager::GetPlunderAmount(const Unit::Instance* pkUnit, const PlotCoord& kLocation,
        bool bAdjustForGameSpeedAndTechProgression) {
    const auto* plot = Context::Globals::GetMap()->GetPlot(kLocation);
    const auto district = plot->GetCityAttributes().GetDistrictType();
    const auto improvement = plot->GetImprovementType();
    int amount = 0;
    bool bIsDistrict = false;
    if (district != DistrictTypes::NO_DISTRICT) {
        if (bAdjustForGameSpeedAndTechProgression)
            amount = Rules::Combat::Get().CalculatePlunder(pkUnit, district);
        else
            amount = Definitions::GetDistrictDefinitions().Find(static_cast<uint>(district))->GetPlunderAmount();
        bIsDistrict = true;
    } else if (improvement != ImprovementTypes::NO_IMPROVEMENT) {
        if (bAdjustForGameSpeedAndTechProgression)
            amount = Rules::Combat::Get().CalculatePlunder(pkUnit, improvement);
        else
            amount = Definitions::GetImprovementDefinitions().Find(static_cast<uint>(improvement))->GetPlunderAmount();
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
        for (uint i = 0; i < amounts.size(); ++i) {
            if (bAdjustForGameSpeedAndTechProgression)
                total += Rules::Combat::Get().CalculateAdditionalPlunder(pkUnit, improvement, amounts[i]);
            else
                total += amounts[i];
        }
        if (player.GetPillageImprovementModifiers() > 0)
            total = (total * (100 + player.GetPillageImprovementModifiers())) / 100;
        return total;
    }
    return 0;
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
        const bool bVisible = Context::Globals::GetLocalPlayerVisibility().IsVisible(kPillageLocation);
        if (bVisible) {
            Localization::String szString;
            if (iLoyaltyChange > 0) {
                szString = Localization::Lookup("LOC_POST_COMBAT_LOYALTY_PLUS");
                szString << iLoyaltyChange;
            } else {
                szString = Localization::Lookup("LOC_POST_COMBAT_LOYALTY_MINUS");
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
    const int iPostHealDamage = pkPillagingUnit->GetDamage();
    const int iDamageHealed = iPreHealDamage - iPostHealDamage;
    Context::Globals::GetGame()->GetSignals().UnitHealed.Dispatch(
        pkPillagingUnit, iHealAmount, iDamageHealed);
}

// Linux XP2 RVA 0x28dc990
bool Manager::DetonateWMD(PlayerTypes eAttackingPlayer, WMDTypes eWMD,
        const PlotCoord& kLocation) {
    if (!kLocation.IsValid()) return false;

    Player::Instance& pkPlayer = Context::Globals::GetPlayer(eAttackingPlayer);
    Player::WMDs& pkWMDs = pkPlayer.EditWMDs();
    if (eWMD != WMDTypes::NO_WMD) {
        if (pkWMDs.GetWeaponCount(eWMD) > 0) {
            const auto& weaponDefinition = Definitions::GetWMDDefinitions().At(
                static_cast<uint>(eWMD));
            if (weaponDefinition) {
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
                // Linux XP2 RVA 0x28e00b0
                auto processAffectedPlotsFcn = [&aAffectedPlotIDs](const Map::Plot::Instance* pkPlot) {
                    aAffectedPlotIDs.push_back(pkPlot->GetIndex());
                };
                AffectedCivsMap aAffectedCivIDs;
                pkMap->IterateNeighbors(kLocation, static_cast<uint>(iDestructiveRange),
                    processAffectedPlotsFcn);

                PopulationArray aAffectedPopulations;
                AffectedUnitArray aAffectedUnits;
                AffectedUnitArray aSavedUnits;
                for (uint i = 0; i < aAffectedPlotIDs.size(); ++i) {
                    Map::Plot::Instance* pkPlot = Context::Globals::EditMap()->EditPlot(
                        aAffectedPlotIDs[i]);
                    if (pkPlot->GetOwner() != PlayerTypes::NO_PLAYER) {
                        const PlayerTypes ePlotOwner = pkPlot->GetOwner();
                        aAffectedCivIDs[ePlotOwner] = true;
                    }

                    if (pkPlot->IsCity()) {
                        const PlayerTypes cityOwner = pkPlot->GetOwner();
                        if (cityOwner != eAttackingPlayer && cityOwner != PlayerTypes::NO_PLAYER) {
                            Player::Instance& pkCityPlayer = Context::Globals::GetPlayer(cityOwner);
                            const TeamTypes attackerTeam = pkPlayer.GetTeam();
                            const TeamTypes ownerTeam = pkCityPlayer.GetTeam();
                            if (attackerTeam == TeamTypes::NO_TEAM || ownerTeam != attackerTeam)
                                pkPlayer.EditStats().ChangeWMDCityHits(1);
                        }
                    }

                    if (pkMap->GetPlotDistance(kLocation, pkPlot->GetLocation()) <= iDestructiveRange) {
                        City::Instance* pkCity = City::CManager::EditCity(
                            City::CManager::GetAttributes(pkPlot).GetWorkingCity());

                        if (weaponDefinition->IsAffectPopulation() && pkCity) {
                            if (pkPlot->IsBeingWorked() && pkCity->GetCitizens().GetPlotWorkerCapacity(pkPlot) != 0) {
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
                        }

                        if (weaponDefinition->IsAffectBuildings() && pkCity) {
                            ::Types::Vector<BuildingTypes, ::Types::LinearAlloc::Default<1u, 0u>>
                                kBuildingList;
                            pkCity->GetBuildings().GetBuildingsAtLocation(pkPlot->GetIndex(), kBuildingList);
                            for (auto it : kBuildingList) {
                                const BuildingTypes eBuilding = it;
                                pkCity->EditBuildings().SetPillaged(eBuilding, true, false, eAttackingPlayer);
                                pkCity->EditBuildQueue().RemoveBuilding(eBuilding);
                            }

                            District::Instance* pkDistrict = pkCity->EditDistricts().EditDistrictAt(
                                pkPlot->GetLocation());
                            if (pkDistrict) {
                                if (pkDistrict->IsComplete()) {
                                    const auto& kDistrictDefinitions = Definitions::GetDistrictDefinitions();
                                    if (!kDistrictDefinitions.At(static_cast<uint>(pkDistrict->GetType()))->IsInternalOnly()) {
                                        pkCity->EditDistricts().SetPillaged(pkDistrict, true,
                                            eAttackingPlayer, CityTransferTypes::NO_TRANSFER_TYPE);
                                        if (pkDistrict->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON) > 0 &&
                                                pkDistrict->IsComplete()) {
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
                                                const auto* pkProjectDistrict =
                                                    (*it)->GetPrereqDistrictReference();
                                                if (pkProjectDistrict) {
                                                    if (pkProjectDistrict->GetCollectionIndex() ==
                                                            static_cast<uint>(pkDistrict->GetType()))
                                                        pkCity->EditBuildQueue().RemoveProject(
                                                            static_cast<ProjectTypes>((*it)->GetCollectionIndex()));
                                                } else if (pkDistrict->IsCityCenter()) {
                                                    pkCity->EditBuildQueue().RemoveProject(
                                                        static_cast<ProjectTypes>((*it)->GetCollectionIndex()));
                                                }
                                            }
                                        }
                                        if (pkDistrict->IsCityCenter()) pkCity->EditBuildQueue().RemoveAll();
                                    }
                                }
                                pkCity->EditBuildQueue().RemoveDistrict(pkDistrict->GetType());
                            }
                            pkCity->EditBuildQueue().CheckActiveProduction();
                        }

                        if (weaponDefinition->IsAffectImprovements()) {
                            const auto eImprovement = pkPlot->GetImprovementType();
                            if (eImprovement != ImprovementTypes::NO_IMPROVEMENT) {
                                auto& kBuilder = Context::Globals::EditMap()->GetImprovementBuilder();
                                kBuilder.SetImprovementPillaged(pkPlot, true, eAttackingPlayer);
                            }
                        }
                        if (weaponDefinition->IsAffectRoutes()) {
                            const auto eRoute = pkPlot->GetRouteType();
                            if (eRoute != RouteTypes::NO_ROUTE) {
                                auto& kBuilder = Context::Globals::EditMap()->GetRouteBuilder();
                                kBuilder.SetRoutePillaged(pkPlot, true);
                            }
                        }

                        if (weaponDefinition->IsAffectUnits()) {
                            const auto& kPlotUnits = pkMap->GetUnits().GetUnits(pkPlot->GetLocation(), 0u);
                            for (auto itr = kPlotUnits.begin(); itr != kPlotUnits.end(); ++itr)
                                aAffectedUnits.push_back(*itr);

                            const auto& kTradeUnits = pkMap->GetUnits().GetUnits(pkPlot->GetX(),
                                pkPlot->GetY(), 1u);
                            for (auto itr = kTradeUnits.begin(); itr != kTradeUnits.end(); ++itr)
                                aAffectedUnits.push_back(*itr);

                            const auto& kSpyUnits = pkMap->GetUnits().GetUnits(pkPlot->GetX(),
                                pkPlot->GetY(), 2u);
                            for (auto itr = kSpyUnits.begin(); itr != kSpyUnits.end(); ++itr) {
                                const Unit::Instance* pkLoopUnit = Unit::CManager::GetUnit(*itr);
                                if (pkLoopUnit) {
                                    Player::Instance& kSpyPlayer = Context::Globals::GetPlayer(pkLoopUnit->GetOwner());
                                    if (pkLoopUnit->GetOwner() == eAttackingPlayer ||
                                            Game::DiplomaticRelations::Get().IsAllied(kSpyPlayer.GetID(), eAttackingPlayer))
                                        aSavedUnits.push_back(*itr);
                                    else
                                        aAffectedUnits.push_back(*itr);
                                }
                            }
                            const auto& kReligiousUnits = pkMap->GetUnits().GetUnits(pkPlot->GetX(),
                                pkPlot->GetY(), 3u);
                            for (auto itr = kReligiousUnits.begin(); itr != kReligiousUnits.end(); ++itr)
                                aAffectedUnits.push_back(*itr);
                        }

                        const int iFalloutTurns = weaponDefinition->GetFalloutDuration();
                        Game::Fallout::Manager::GetInstance().AddFallout(pkPlot->GetIndex(), iFalloutTurns);
                    }
                }

                for (PopulationArray::const_iterator itr = aAffectedPopulations.begin();
                        itr != aAffectedPopulations.end(); ++itr) {
                    City::Instance* pkCity = City::CManager::EditCity(itr->kCityID);
                    if (pkCity) pkCity->ChangePopulation(-itr->iWorkers);
                }

                Unit::Manager& kUnitManager = Unit::Manager::Edit();
                for (AffectedUnitArray::const_iterator itr = aAffectedUnits.begin(); itr != aAffectedUnits.end(); ++itr) {
                    Unit::Instance* pkLoopUnit = Unit::CManager::EditUnit(*itr);
                    if (pkLoopUnit) {
                        int iDamageToUnit = Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
                        const int iBlastResistPercent = pkLoopUnit->GetCombatModifiers().GetWMDBlastResistance();
                        if (iBlastResistPercent > 0) {
                            const int iDamageReduction = (FixedPoint(iBlastResistPercent * 0.01f) *
                                FixedPoint(iDamageToUnit)).AsInt();
                            iDamageToUnit -= iDamageReduction;
                        }
                        kUnitManager.ChangeDamage(pkLoopUnit, iDamageToUnit, eAttackingPlayer);
                        if (pkLoopUnit->IsDead()) {
                            Reporting::Event::Send(0x754cbd1bu,
                                pkLoopUnit->GetComponentID());
                        }
                        if (pkLoopUnit->GetOwner() != PlayerTypes::NO_PLAYER && pkLoopUnit->IsCombat()) {
                            const PlayerTypes eCombatOwner = pkLoopUnit->GetOwner();
                            aAffectedCivIDs[eCombatOwner] = true;
                        }
                    }
                }

                for (AffectedUnitArray::const_iterator itr = aSavedUnits.begin(); itr != aSavedUnits.end(); ++itr) {
                    Unit::Instance* pkLoopUnit = Unit::CManager::EditUnit(*itr);
                    if (pkLoopUnit) {
                        Player::Instance& kSpyPlayer = Context::Globals::GetPlayer(pkLoopUnit->GetOwner());
                        if (pkLoopUnit->GetEspionage().GetOperation() != UnitOperationTypes::NO_OPERATION)
                            Rules::Espionage::Get().AbortMission(pkLoopUnit->GetEspionage().GetOperation(),
                                pkLoopUnit);
                        const int iReturnTurn = Context::Globals::GetGame()->GetCurrentGameTurn() + 1;
#ifdef _MSC_VER
                        const City::Instance* pkCapital = kSpyPlayer.GetCities().GetCapitalCity();
                        if (pkCapital)
                            kSpyPlayer.EditEspionage().MoveSpyOffMap(pkLoopUnit, iReturnTurn, pkCapital->GetLocation());
#else
                        const PlotCoord kCapitalLocation = kSpyPlayer.GetCities().GetCapitalCity()->GetLocation();
                        kSpyPlayer.EditEspionage().MoveSpyOffMap(pkLoopUnit, iReturnTurn, kCapitalLocation);
#endif
                    }
                }

                Context::Globals::GetGame()->GetSignals().OnNuclearWeaponDetonated.Dispatch(
                    &pkPlayer, kLocation, eWMD);
                Reporting::Event::Send(0x9cc603a8u, kLocation,
                    static_cast<int>(eAttackingPlayer), static_cast<int>(eWMD));

                for (AffectedCivsMap::const_iterator itr = aAffectedCivIDs.begin();
                        itr != aAffectedCivIDs.end(); itr++) {
                    if (itr->second == true) {
                        const PlayerTypes ePlayer = itr->first;
                        if (ePlayer != PlayerTypes::NO_PLAYER && ePlayer != pkPlayer.GetID() &&
                                pkPlayer.GetDiplomacy().CanDeclareWarOn(ePlayer, WarTypes::SURPRISE_WAR,
                                    false, false, -1, nullptr)) {
                            pkPlayer.EditDiplomacy().DeclareWarOn(ePlayer, WarTypes::SURPRISE_WAR,
                                false, false, false);
                        }
                    }
                }
                return true;
            }
        }
    }
    return false;
}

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
        for (const auto& cityDistrictId : pkCity->GetDistricts()) {
            auto* pkCityDistrict = pkCity->EditDistricts().EditDistrictByID(cityDistrictId);
            if (pkCityDistrict && pkCityDistrict != pkDistrict && !pkCityDistrict->IsPillaged() &&
                pkCityDistrict->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON) > 0) {
                KillCaptureGarrisonUnits(pkCityDistrict, eCapturingPlayer, pkCapturingUnit,
                    bIsCityCapture);
            }
        }

        bool bOccupiedBeforeCapture = pkCity->IsOccupied(true);
        PlayerTypes eOwnerBeforeOccupation = pkCity->GetOwnerBeforeOccupation();
        PlayerTypes eOriginalOwner = pkCity->GetOriginalOwner();
        PlayerTypes eOwnerBeforeCapture = pkCity->GetOwner();
        PlotCoord kOriginalLocation = pkCity->GetLocation();
        City::Commands::Request aiCityDispositionCommand;
        const Player::Instance& kCapturingPlayer =
            Player::Manager::GetInstance().GetPlayer(eCapturingPlayer);

        if (!kCapturingPlayer.IsMajor()) {
            City::Manager::Destroy(pkDistrict, false);
            return nullptr;
        } else {
            Context::Globals::GetGame()->GetSignals().OnPreCityConquered.Dispatch(
                eCapturingPlayer, pkCity, pkCapturingUnit);
            pkCity = City::Manager::Transfer(pkCity, eCapturingPlayer, CityTransferTypes::BY_COMBAT);
            Context::Globals::GetGame()->GetSignals().OnCityConquered.Dispatch(
                ePreviousOwner, pkCity);

            if (pkCapturingUnit &&
                kCapturingPlayer.GetUnits().IsUpgradeMilitaryFormationOnCityConquest()) {
                const MilitaryFormationTypes eMilitaryFormation = pkCapturingUnit->GetMilitaryFormation();
                if (eMilitaryFormation == MilitaryFormationTypes::STANDARD_MILITARY_FORMATION &&
                    Rules::Units::Get().CanFormMilitaryFormation(eCapturingPlayer,
                        pkCapturingUnit->GetDomain(), MilitaryFormationTypes::CORPS_MILITARY_FORMATION,
                        pkCapturingUnit)) {
                    pkCapturingUnit->SetMilitaryFormation(MilitaryFormationTypes::CORPS_MILITARY_FORMATION);
                } else if (eMilitaryFormation == MilitaryFormationTypes::CORPS_MILITARY_FORMATION &&
                    Rules::Units::Get().CanFormMilitaryFormation(eCapturingPlayer,
                        pkCapturingUnit->GetDomain(), MilitaryFormationTypes::ARMY_MILITARY_FORMATION,
                        pkCapturingUnit)) {
                    pkCapturingUnit->SetMilitaryFormation(MilitaryFormationTypes::ARMY_MILITARY_FORMATION);
                }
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
                        0xdac0133bu, pkCity->GetLocation());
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
        }

        if (pkCity && City::Commands::Manager::Edit().CanStart(pkCity, pkDistrict,
                aiCityDispositionCommand, false, nullptr)) {
            const PlotCoord kLocation = pkCity->GetLocation();
            City::Commands::Manager::Edit().Start(pkCity, pkDistrict, aiCityDispositionCommand);
            pkCity = City::CManager::EditCityAt(kLocation);
        }

        if (pkCapturingUnit && pkCity && pkCity->GetOwner() == pkCapturingUnit->GetOwner() &&
            pkCity->IsOccupied(false)) {
            if (pkCity->HasCityBuildAI()) pkCity->EditCityBuildAI().AssignDefender(pkCapturingUnit);
        }

        if (pkCity) return &pkCity->EditDistrict();
        return nullptr;
    }

    if (pkDistrict->IsDefensible()) {
        City::Instance* pkCity = pkDistrict->EditCity();
        pkCity->EditDistricts().SetPillaged(pkDistrict->GetType(), pkDistrict->GetLocation(), true,
            PlayerTypes::NO_PLAYER, CityTransferTypes::NO_TRANSFER_TYPE);
    }
    return pkDistrict;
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
    for (int i = static_cast<int>(plotUnits.size() - 1); i >= 0; --i) {
        auto* unit = Context::Globals::GetPlayer(plotUnits[i].GetOwner()).GetUnits().Find(plotUnits[i].GetID());
        if (!unit || unit->GetOwner() != eDistrictOwner) continue;
        if (TryCaptureUnit(unit, pkCapturingUnit, unit->GetLocation(), UnitTypes::NO_UNIT,
                false, kOfflimitsCity) == CaptureResultTypes::CAPTURE_RESULT_FAILED) {
            Unit::Manager::Edit().Kill(unit, true, PlayerTypes::NO_PLAYER);
            Localization::String szDeathReport;
            szDeathReport = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_DEFENDING");
            szDeathReport << Unit::CManager::GetOwnerCivilizationAdjective(unit)
                          << Unit::CManager::GetTypeName(unit);
            szDeathReport << Unit::CManager::GetOwnerCivilizationAdjective(pkCapturingUnit)
                          << Unit::CManager::GetTypeName(pkCapturingUnit) << 0;
            SendUnitDeathNotification(unit, pkCapturingUnit, unit->GetLocation(), szDeathReport);

            if (unit->GetReligion().GetReligiousStrength() > 0) {
                auto& kPlayer = Context::Globals::GetPlayer(eCapturingPlayer);
                kPlayer.EditReligion().ApplyReligiousCombatImpact(
                    ReligionTypes::NO_RELIGION, unit->GetReligion().GetReligionType(),
                    pkDistrict->GetLocation(), eCapturingPlayer, true);
            }
        }
    }
}

// Linux XP2 RVA 0x28df930
void Manager::KillCaptureGarrisonUnits(District::Instance* pkDistrict, PlayerTypes eCapturingPlayer,
        Unit::Instance* pkCapturingUnit, bool bIsCityCapture) {
    KillCaptureGarrisonUnits(pkDistrict, eCapturingPlayer, pkCapturingUnit, 0, bIsCityCapture);
    KillCaptureGarrisonUnits(pkDistrict, eCapturingPlayer, pkCapturingUnit, 3, bIsCityCapture);
    KillCaptureGarrisonUnits(pkDistrict, eCapturingPlayer, pkCapturingUnit, 1, bIsCityCapture);
}

// Linux XP2 RVA 0x28dfaa0
void Manager::DestroyBuildingsOnCapture(District::Instance* pkDistrict) {
    const auto* district = Definitions::GetDistrictDefinitions().At(static_cast<uint>(pkDistrict->GetType()));
    const auto& buildingDefinitions = Definitions::GetBuildingDefinitions();
    if (!district->IsCaptureRemovesBuildings()) return;
    auto* city = pkDistrict->EditCity();
    ::Types::Vector<BuildingTypes, ::Types::LinearAlloc::Default<1, 0>> buildingsAtLocation;
    city->GetBuildings().GetBuildingsAtLocation(pkDistrict->GetPlot()->GetIndex(), buildingsAtLocation);
    auto end = buildingsAtLocation.end();
    auto it = buildingsAtLocation.begin();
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

// Linux XP2 RVA 0x28ca910
void Manager::AwardPostCombatEffects(const Results& kResults) {
    Unit::Instance* pkVictor = nullptr;
    Unit::Instance* pkDefeated = nullptr;
    PlotCoord kVictorLocation;
    int iDefeatedStrength = -100;
    int iDefeatedReligiousStrength = -100;
    Unit::Instance* pkAttacker = nullptr;
    Unit::Instance* pkDefender = nullptr;
    switch (kResults.GetType()) {
    case CombatTypes::COMBAT_MELEE:
    case CombatTypes::COMBAT_RANGED:
        if (kResults.GetVersusType() == CombatVersusTypes::COMBAT_UNIT_VS_UNIT) {
            pkAttacker = kResults.GetUnit(MEMBER_ATTACKER);
            pkDefender = kResults.GetUnit(MEMBER_DEFENDER);
        }
        break;
    case CombatTypes::COMBAT_RELIGIOUS:
    case CombatTypes::COMBAT_AIR:
    case CombatTypes::COMBAT_BOMBARD:
        if (kResults.GetVersusType() == CombatVersusTypes::COMBAT_UNIT_VS_UNIT) {
            pkAttacker = kResults.GetUnit(MEMBER_ATTACKER);
            pkDefender = kResults.GetUnit(MEMBER_DEFENDER);
        }
        break;
    default:
        break;
    }

    if (pkAttacker != nullptr && pkDefender != nullptr) {
        if (pkAttacker->IsDead()) {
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
                const GreatPersonClassTypes eGreatPerson =
                    static_cast<GreatPersonClassTypes>((*it)->GetCollectionIndex());
                const int iAmount = kPlayer.GetGreatPeoplePoints().IsGreatPersonClassNoPoints(eGreatPerson)
                    ? 0 : pkVictor->GetBonusPointsPerKill(eGreatPerson);
                if (iAmount != 0) {
                    kPlayer.EditGreatPeoplePoints().ChangePointsTotal(
                        eGreatPerson, FixedPoint(iAmount));
                    const bool bVisible = Context::Globals::GetLocalPlayerVisibility()
                        .IsVisible(kVictorLocation);
                    if (bVisible) {
                        const char* szGreatPerson = (*it)->GetName();
                        Localization::String szString =
                            Localization::Lookup("LOC_KILL_GREATPERSON_BONUS");
                        szString << iAmount << szGreatPerson;
                        Reporting::Event::Send(0x45b517d6u,
                            pkVictor->GetComponentID(), kVictorLocation, szString);
                    }
                }

                int iPoints = pkVictor->GetBonusPointsPerKillStrength(eGreatPerson) *
                    iDefeatedStrength / 100;
                iPoints = Rules::Economic::Get().AdjustForGameSpeed(iPoints);
                if (iPoints > 0 &&
                    Game::GreatPeople::Get().CanEverEarnClass(pkVictor->GetOwner(),
                        eGreatPerson, true, nullptr) && pkVictor) {
                    if (kOtherPlayer.IsMajor() || kOtherPlayer.IsMinor()) {
                        kPlayer.EditGreatPeoplePoints().ChangePointsTotal(
                            eGreatPerson, FixedPoint(iPoints));
                        const bool bVisible = Context::Globals::GetLocalPlayerVisibility()
                            .IsVisible(kVictorLocation);
                        if (bVisible) {
                            const char* szGreatPerson = (*it)->GetName();
                            Localization::String szString =
                                Localization::Lookup("LOC_KILL_GREATPERSON_BONUS");
                            szString << iPoints << szGreatPerson;
                            Reporting::Event::Send(0x45b517d6u,
                                pkVictor->GetComponentID(), kVictorLocation, szString);
                        }
                    }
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
                    } else if (pkCity->GetOwner() == pkDefeated->GetOwner()) {
                        iLoyaltyChange = kPlayer.GetCulturalIdentity()
                            .GetPostCombatForeignLoyalty();
                    }
                    if (kOtherPlayer.GetEras().HasGoldenAge() == true && iLoyaltyChange != 0)
                        iLoyaltyChange += kPlayer.GetCulturalIdentity()
                            .GetAdditionalGoldenAgePostCombatLoyalty();
                    if (iLoyaltyChange != 0) {
                        pkCity->EditCulturalIdentity().ChangeLoyalty(
                            FixedPoint(iLoyaltyChange));
                        const bool bVisible = Context::Globals::GetLocalPlayerVisibility()
                            .IsVisible(kVictorLocation);
                        if (bVisible) {
                            Localization::String szString;
                            if (iLoyaltyChange > 0) {
                                szString = Localization::Lookup("LOC_POST_COMBAT_LOYALTY_PLUS");
                                szString << iLoyaltyChange;
                            } else {
                                szString = Localization::Lookup("LOC_POST_COMBAT_LOYALTY_MINUS");
                                szString << iLoyaltyChange;
                            }
                            Reporting::Event::Send(0x45b517d6u,
                                pkVictor->GetComponentID(), pkCity->GetLocation(), szString);
                        }
                    }
                }
            }
        } else if (pkDefender->IsDead()) {
            pkVictor = pkAttacker;
            pkDefeated = pkDefender;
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
                const GreatPersonClassTypes eGreatPerson =
                    static_cast<GreatPersonClassTypes>((*it)->GetCollectionIndex());
                Player::Instance& kPlayer = Context::Globals::GetPlayer(pkVictor->GetOwner());
                Player::Instance& kOtherPlayer = Context::Globals::GetPlayer(pkDefeated->GetOwner());
                const int iAmount = kPlayer.GetGreatPeoplePoints().IsGreatPersonClassNoPoints(eGreatPerson)
                    ? 0 : pkVictor->GetBonusPointsPerKill(eGreatPerson);
                auto* pkGame = Context::Globals::GetGame();
                if (iAmount > 0 && pkGame) {
                    if (Game::GreatPeople::Get().CanEverEarnClass(pkVictor->GetOwner(),
                            eGreatPerson, true, nullptr)) {
                        kPlayer.EditGreatPeoplePoints().ChangePointsTotal(
                            eGreatPerson, FixedPoint(iAmount));
                        const bool bVisible = Context::Globals::GetLocalPlayerVisibility()
                            .IsVisible(kVictorLocation);
                        if (bVisible) {
                            const char* szGreatPerson = (*it)->GetName();
                            Localization::String szString =
                                Localization::Lookup("LOC_KILL_GREATPERSON_BONUS");
                            szString << iAmount << szGreatPerson;
                            Reporting::Event::Send(0x45b517d6u,
                                pkVictor->GetComponentID(), kVictorLocation, szString);
                        }
                    }
                }

                int iPoints = pkVictor->GetBonusPointsPerKillStrength(eGreatPerson) *
                    iDefeatedStrength / 100;
                iPoints = Rules::Economic::Get().AdjustForGameSpeed(iPoints);
                if (iPoints > 0 &&
                    Game::GreatPeople::Get().CanEverEarnClass(pkVictor->GetOwner(),
                        eGreatPerson, true, nullptr)) {
                    if (kOtherPlayer.IsMajor() || kOtherPlayer.IsMinor()) {
                        kPlayer.EditGreatPeoplePoints().ChangePointsTotal(
                            eGreatPerson, FixedPoint(iPoints));
                        const bool bVisible = Context::Globals::GetLocalPlayerVisibility()
                            .IsVisible(kVictorLocation);
                        if (bVisible) {
                            const char* szGreatPerson = (*it)->GetName();
                            Localization::String szString =
                                Localization::Lookup("LOC_KILL_GREATPERSON_BONUS");
                            szString << iPoints << szGreatPerson;
                            // XP2 attributes this strength award to the defeated defender.
                            Reporting::Event::Send(0x45b517d6u,
                                pkDefender->GetComponentID(), kVictorLocation, szString);
                        }
                    }
                }
            }

            const int iPostCombatHealAmount =
                pkVictor->GetCombatModifiers().GetPostCombatHeal();
            if (iPostCombatHealAmount > 0)
                pkVictor->ChangeDamage(-iPostCombatHealAmount);

            const Map::Plot::Instance* pkCombatPlot = pkVictor->GetPlot();
            auto* pkCity = City::CManager::EditCity(
                pkCombatPlot->GetCityAttributes().GetOwningCity());
            if (pkCity) {
                int iLoyaltyChange = 0;
                if (pkCity->GetOwner() == pkVictor->GetOwner()) {
                    iLoyaltyChange = kPlayer.GetCulturalIdentity()
                        .GetPostCombatLocalLoyalty();
                } else if (pkCity->GetOwner() == pkDefeated->GetOwner()) {
                    iLoyaltyChange = kPlayer.GetCulturalIdentity()
                        .GetPostCombatForeignLoyalty();
                }
                if (kOtherPlayer.GetEras().HasGoldenAge() == true && iLoyaltyChange != 0)
                    iLoyaltyChange += kPlayer.GetCulturalIdentity()
                        .GetAdditionalGoldenAgePostCombatLoyalty();
                if (iLoyaltyChange != 0) {
                    pkCity->EditCulturalIdentity().ChangeLoyalty(
                        FixedPoint(iLoyaltyChange));
                    const bool bVisible = Context::Globals::GetLocalPlayerVisibility()
                        .IsVisible(kVictorLocation);
                    if (bVisible) {
                        Localization::String szString;
                        if (iLoyaltyChange > 0) {
                            szString = Localization::Lookup("LOC_POST_COMBAT_LOYALTY_PLUS");
                            szString << iLoyaltyChange;
                        } else {
                            szString = Localization::Lookup("LOC_POST_COMBAT_LOYALTY_MINUS");
                            szString << iLoyaltyChange;
                        }
                        Reporting::Event::Send(0x45b517d6u,
                            pkVictor->GetComponentID(), pkCity->GetLocation(), szString);
                    }
                }
            }
        }

        if (pkAttacker->IsDead() || pkDefender->IsDead()) {
            if (kResults.GetType() == CombatTypes::COMBAT_RELIGIOUS ||
                pkDefender->GetReligion().GetReligiousStrength() > 0 ||
                pkVictor->GetReligion().IsLandVictorySpread()) {
                Player::Instance& kPlayer = Context::Globals::GetPlayer(pkVictor->GetOwner());
                Player::Instance& kPlayerDefeated =
                    Context::Globals::GetPlayer(pkDefeated->GetOwner());
                if (kPlayerDefeated.IsMajor() || kPlayerDefeated.IsMinor()) {
                    ReligionTypes eVictorReligion = pkVictor->GetReligion().GetReligionType();
                    if (eVictorReligion == ReligionTypes::NO_RELIGION)
                        eVictorReligion = kPlayer.GetReligion().GetReligionTypeCreated();
                    if (eVictorReligion == ReligionTypes::NO_RELIGION)
                        eVictorReligion = kPlayer.GetReligion().GetReligionInMajorityOfCities();
                    kPlayer.EditReligion().ApplyReligiousCombatImpact(eVictorReligion,
                        pkDefeated->GetReligion().GetReligionType(), kVictorLocation,
                        pkVictor->GetOwner(), false);
                }
            }

            const Map::Plot::Instance* pkPlot =
                Context::Globals::GetMap()->GetPlot(kResults.GetLocation());
            auto* pInstance = Context::Globals::GetGame();
            auto* gameEffects = pInstance->GetGameEffects();
            auto& combatProposals = gameEffects->GetCombatProposals();
            GameEffects::ProposedCombat combat(pkAttacker, pkDefender, pkPlot, kResults.GetType());
            const uint handle = combatProposals.ProposeCombat(combat);
            const GameEffects::ProposedCombat* combatReference = combatProposals.GetCombatInfo(handle);
            if (combatReference) {
                const auto& kEras = Definitions::GetEraDefinitions();
                const int iVictorChronologyIndex = kEras.At(
                    static_cast<uint>(pkVictor->GetEra()))->GetChronologyIndex();
                const int iDefeatedChronologyIndex = kEras.At(
                    static_cast<uint>(pkDefeated->GetEra()))->GetChronologyIndex();
                for (const auto& postCombatYield : combatReference->GetPostCombatYields(pkVictor->GetOwner())) {
                    if (postCombatYield.m_bReligiousCombat) {
                        if (iDefeatedReligiousStrength > 0)
                            iDefeatedStrength = iDefeatedReligiousStrength;
                        else
                            iDefeatedStrength = -100;
                    }
                    if (postCombatYield.m_bOnlyWhenDefeatedEarlierEraUnit) {
                        if (iVictorChronologyIndex <= iDefeatedChronologyIndex)
                            continue;
                    }
                    const YieldTypes eYield = postCombatYield.m_eYield;
                    const int iPercentOfStrength = postCombatYield.m_iPercentDefeatedStrength;
                    int iAmount = iPercentOfStrength * iDefeatedStrength / 100;
                    iAmount = Rules::Economic::Get().AdjustForGameSpeed(iAmount);
                    if (iAmount > 0) {
                        Player::Instance& kPlayer =
                            Context::Globals::GetPlayer(pkVictor->GetOwner());
                        Localization::String szString;
                        if (eYield == YIELD_CULTURE) {
                            kPlayer.EditCulture().ChangeCurrentCulturalProgress(FixedPoint(iAmount));
                            szString = Localization::Lookup("LOC_KILL_CULTURE");
                            szString << iAmount;
                        } else if (eYield == YIELD_FAITH) {
                            kPlayer.EditReligion().ChangeFaithBalance(FixedPoint(iAmount));
                            szString = Localization::Lookup("LOC_KILL_FAITH");
                            szString << iAmount;
                        } else if (eYield == YIELD_GOLD) {
                            kPlayer.EditTreasury().ChangeGoldBalance(FixedPoint(iAmount));
                            szString = Localization::Lookup("LOC_KILL_GOLD");
                            szString << iAmount;
                        } else if (eYield == YIELD_SCIENCE) {
                            kPlayer.EditTechs().ChangeCurrentResearchProgress(FixedPoint(iAmount));
                            szString = Localization::Lookup("LOC_KILL_SCIENCE");
                            szString << iAmount;
                        }
                        const bool bVisible = Context::Globals::GetLocalPlayerVisibility()
                            .IsVisible(kVictorLocation);
                        if (bVisible)
                            Reporting::Event::Send(Reporting::Event::Type(0x45b517d6u,
                                    static_cast<uint>(eYield)),
                                pkVictor->GetComponentID(), kVictorLocation, szString);
                    }
                }
            }
            combatProposals.ForgetCombat(handle);
        }
    }

    CombatMemberTypes combatTypes[] = {
        MEMBER_ATTACKER, MEMBER_DEFENDER, MEMBER_INTERCEPTOR, MEMBER_ANTI_AIR
    };
    for (const CombatMemberTypes eCombatType : combatTypes) {
        const Combat::Member* pMember = kResults.GetCombatMember(eCombatType);
        if (pMember && pMember->IsUnit() && pMember->GetFlag(Member::FLAG_WOULD_HAVE_DIED)) {
            Unit::Instance* pUnit = Unit::CManager::EditUnit(pMember->GetUnitID());
            if (pUnit) {
                const PlotCoord iRetreatPlot = FindRetreatWhenKilledPlot(pUnit, false);
                if (iRetreatPlot.IsValid()) Unit::Placement::Set(pUnit, iRetreatPlot, 0, 0);
            }
        }
    }
}

// Linux XP2 RVA 0x28d5eb0
void Manager::ApplyWarWeariness(const Results& kResults) {
    Unit::Instance* pkAttacker = nullptr;
    Unit::Instance* pkDefender = nullptr;
    PlayerTypes eAttackingPlayer = PlayerTypes::NO_PLAYER;
    PlayerTypes eDefendingPlayer = PlayerTypes::NO_PLAYER;
    PlotCoord kCombatLocation = kResults.GetLocation();

    switch (kResults.GetType()) {
    case CombatTypes::COMBAT_MELEE:
        switch (kResults.GetVersusType()) {
        case CombatVersusTypes::COMBAT_UNIT_VS_UNIT:
            pkAttacker = kResults.GetUnit(MEMBER_ATTACKER);
            pkDefender = kResults.GetUnit(MEMBER_DEFENDER);
            eAttackingPlayer = pkAttacker->GetOwner();
            eDefendingPlayer = pkDefender->GetOwner();
            break;
        case CombatVersusTypes::COMBAT_DISTRICT_VS_UNIT:
            pkDefender = kResults.GetUnit(MEMBER_DEFENDER);
            eAttackingPlayer = kResults.GetDistrict(MEMBER_ATTACKER)->GetOwner();
            eDefendingPlayer = pkDefender->GetOwner();
            break;
        case CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT:
            pkAttacker = kResults.GetUnit(MEMBER_ATTACKER);
            eAttackingPlayer = pkAttacker->GetOwner();
            eDefendingPlayer = kResults.GetCombatMember(MEMBER_DEFENDER)->GetPlayer();
            break;
        default: return;
        }
        break;
    case CombatTypes::COMBAT_AIR:
    case CombatTypes::COMBAT_RANGED:
    case CombatTypes::COMBAT_BOMBARD:
    case CombatTypes::COMBAT_ICBM:
        switch (kResults.GetVersusType()) {
        case CombatVersusTypes::COMBAT_UNIT_VS_UNIT:
            pkAttacker = kResults.GetUnit(MEMBER_ATTACKER);
            pkDefender = kResults.GetUnit(MEMBER_DEFENDER);
            eAttackingPlayer = pkAttacker->GetOwner();
            eDefendingPlayer = pkDefender->GetOwner();
            break;
        case CombatVersusTypes::COMBAT_DISTRICT_VS_UNIT:
            pkDefender = kResults.GetUnit(MEMBER_DEFENDER);
            eAttackingPlayer = kResults.GetDistrict(MEMBER_ATTACKER)->GetOwner();
            eDefendingPlayer = pkDefender->GetOwner();
            break;
        case CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT:
            pkAttacker = kResults.GetUnit(MEMBER_ATTACKER);
            eAttackingPlayer = pkAttacker->GetOwner();
            eDefendingPlayer = kResults.GetDistrict(MEMBER_DEFENDER)->GetOwner();
            break;
        case CombatVersusTypes::COMBAT_UNIT_VS_LOCATION:
            pkAttacker = kResults.GetUnit(MEMBER_ATTACKER);
            eAttackingPlayer = pkAttacker->GetOwner();
            eDefendingPlayer = Context::Globals::GetMap()->GetPlot(kCombatLocation)->GetOwner();
            break;
        case CombatVersusTypes::COMBAT_DISTRICT_VS_LOCATION:
            eAttackingPlayer = kResults.GetDistrict(MEMBER_ATTACKER)->GetOwner();
            eDefendingPlayer = Context::Globals::GetMap()->GetPlot(kCombatLocation)->GetOwner();
            break;
        default: return;
        }
        break;
    default: return;
    }
    if (eAttackingPlayer == PlayerTypes::NO_PLAYER ||
        !Context::Globals::GetPlayer(eAttackingPlayer).IsMajor() ||
        eDefendingPlayer == PlayerTypes::NO_PLAYER ||
        !Context::Globals::GetPlayer(eDefendingPlayer).IsMajor())
        return;

    {
        bool bDomestic = false;
        int iAttackerWeariness;
        if (pkAttacker && IsInAlliedLand(kCombatLocation, pkAttacker)) {
            iAttackerWeariness = Context::Globals::GetParameters()->
                WAR_WEARINESS_PER_COMBAT_IN_ALLIED_LANDS();
            bDomestic = true;
        } else {
            iAttackerWeariness = Context::Globals::GetParameters()->
                WAR_WEARINESS_PER_COMBAT_IN_FOREIGN_LANDS();
        }
        if (pkAttacker && pkAttacker->IsDead())
            iAttackerWeariness += Context::Globals::GetParameters()->WAR_WEARINESS_PER_UNIT_KILLED();
        if (kResults.GetWMDType() != WMDTypes::NO_WMD)
            iAttackerWeariness += Context::Globals::GetParameters()->WAR_WEARINESS_PER_WMD_LAUNCHED();

        auto& kDiplomacy = Context::Globals::EditPlayer(eAttackingPlayer).EditDiplomacy();
        const auto& kOpponentDiplomacy = Context::Globals::GetPlayer(eDefendingPlayer).GetDiplomacy();
        const auto warType = Game::DiplomaticRelations::Get().GetWarType(eAttackingPlayer,
            eDefendingPlayer);
        int iMultiplierFromWar = kDiplomacy.ComputeDOWWarmongerPoints(eDefendingPlayer, warType);
        auto eEra = Game::Eras::Get().GetCurrentEra();
        const Definition::EraReference kEraRef = Definitions::GetEraDefinitions().At(
            static_cast<uint>(eEra));
        int iEraWarmongerPoints = kEraRef->GetWarmongerPoints();
        iMultiplierFromWar *= iEraWarmongerPoints;
        iMultiplierFromWar /= 100;
        iMultiplierFromWar += Context::Globals::GetParameters()->WAR_WEARINESS_WARMONGER_BASE();
        iAttackerWeariness *= iMultiplierFromWar;
        int iModifiers = kDiplomacy.GetOverallWarWearinessMultiplier() +
            kOpponentDiplomacy.GetEnemyWarWearinessMultiplier();
        if (bDomestic) iModifiers += kDiplomacy.GetDomesticWarWearinessMultiplier();
        if (iModifiers > -100) {
            iAttackerWeariness = iAttackerWeariness * (100 + iModifiers) / 100;
            if (iAttackerWeariness > 0)
                kDiplomacy.ChangeWarWearinessFrom(eDefendingPlayer, iAttackerWeariness, "Attacking");
        }
    }

    {
        bool bDomestic = false;
        int iDefenderWeariness;
        if (pkDefender && IsInAlliedLand(kCombatLocation, pkDefender)) {
            iDefenderWeariness = Context::Globals::GetParameters()->
                WAR_WEARINESS_PER_COMBAT_IN_ALLIED_LANDS();
            bDomestic = true;
        } else {
            iDefenderWeariness = Context::Globals::GetParameters()->
                WAR_WEARINESS_PER_COMBAT_IN_FOREIGN_LANDS();
        }
        if (pkDefender && pkDefender->IsDead())
            iDefenderWeariness += Context::Globals::GetParameters()->WAR_WEARINESS_PER_UNIT_KILLED();

        auto& kDefenderDiplomacy = Context::Globals::EditPlayer(eDefendingPlayer).EditDiplomacy();
        const auto& kAttackerDiplomacy = Context::Globals::GetPlayer(eAttackingPlayer).GetDiplomacy();
        const auto defenderWarType = Game::DiplomaticRelations::Get().GetWarType(eDefendingPlayer,
            eAttackingPlayer);
        const int iDefenderWarMultiplier = kDefenderDiplomacy.ComputeDOWWarmongerPoints(
            eAttackingPlayer, defenderWarType);
        iDefenderWeariness *= Context::Globals::GetParameters()->WAR_WEARINESS_WARMONGER_BASE() -
            iDefenderWarMultiplier;
        int iDefenderMultiplier = kDefenderDiplomacy.GetOverallWarWearinessMultiplier() +
            kAttackerDiplomacy.GetEnemyWarWearinessMultiplier();
        if (bDomestic)
            iDefenderMultiplier += kDefenderDiplomacy.GetDomesticWarWearinessMultiplier();
        if (iDefenderMultiplier > -100) {
            iDefenderWeariness = iDefenderWeariness * (100 + iDefenderMultiplier) / 100;
            if (iDefenderWeariness > 0)
                kDefenderDiplomacy.ChangeWarWearinessFrom(eAttackingPlayer, iDefenderWeariness,
                    "Getting Attacked");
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

// Linux XP2 RVA 0x28d8050
void Manager::AwardJointWarExperience(PlayerTypes eCombatant, PlayerTypes eOpponent,
        PlotCoord kLocation, int iExperience) {
    const auto* map = Context::Globals::GetMap();
    int iJointExperienceRange = 0;
    auto aPlunderPartners = Context::Globals::GetPlayer(eCombatant).GetDiplomacy().GetJointWarExperiencePartners(
        eOpponent, iJointExperienceRange);
    Unit::Instance* pkClosestUnit = nullptr;
    int iClosestUnitDistance = iJointExperienceRange + 1;
    for (PlayerTypes ePartner : aPlunderPartners) {
        if (ePartner == eCombatant) continue;
        auto& kPartner = Context::Globals::EditPlayer(ePartner);
        for (auto iterator = kPartner.EditUnits().Begin();
             iterator != kPartner.EditUnits().End(); ++iterator) {
            if (!iterator->IsCombat()) continue;
            if (iterator->GetExperience().CanPromote()) continue;
            int iDistance = map->GetPlotDistance(iterator->GetLocation(), kLocation);
            if (iDistance >= iClosestUnitDistance) continue;
            pkClosestUnit = &*iterator;
            iClosestUnitDistance = iDistance;
        }
    }
    if (!pkClosestUnit) return;
    pkClosestUnit->EditExperience().ChangeExperience(iExperience);
    if (!Context::Globals::ObserverCanSeePlayer(eCombatant)) return;
    Localization::String szMessage;
    if (pkClosestUnit->GetExperience().CanPromote()) {
        szMessage = Localization::Lookup("LOC_WORLD_UNIT_EXPERIENCE_INCREASE_LEVEL_FLOATER");
        szMessage << iExperience;
    } else {
        szMessage = Localization::Lookup("LOC_WORLD_UNIT_EXPERIENCE_INCREASE_FLOATER");
        szMessage << iExperience;
    }
    Reporting::Event::Send(Reporting::Event::Type(0x45b517d6u,
        static_cast<uint>(iExperience)), pkClosestUnit->GetComponentID(),
        pkClosestUnit->GetLocation(), szMessage);
}

// Linux XP2 RVA 0x28d56d0
bool Manager::TryForcedRetreat(Unit::Instance* pkAttacker, Unit::Instance* pkDefender,
        const Results& kResults, uint uiParentEventID) {
    bool bCanRetreat = false;
    if (!pkAttacker || !pkDefender) return false;

    const auto* pkMap = Context::Globals::GetMap();
    if (pkMap) {
        if (pkDefender->IsCombat()) {
            if (kResults.GetDamageTo(MEMBER_DEFENDER) > kResults.GetDamageTo(MEMBER_ATTACKER)) {
                const PlotCoord kOriginalDefenderLoc(pkDefender->GetLocation());
                DirectionTypes eAttackerDirection = pkMap->GetDirectionToPlot(pkDefender->GetLocation(), pkAttacker->GetLocation());
                DirectionTypes eRetreatDirection = Map::Hexspace::Direction::TurnAround(static_cast<int>(eAttackerDirection));
                const Map::Plot::Instance* pkRetreatPlot = pkMap->GetAdjacentPlot(pkDefender->GetLocation(), eRetreatDirection);
                PlotCoord pDestinationLoc;
                if (pkRetreatPlot) {
                    Formation::Instance* pkDefenderFormation = pkDefender->EditFormation();
                    if (!pkDefenderFormation) return false;

                    if (Formation::Movement::TestMoveTo(pkDefenderFormation, pkRetreatPlot, NO_OPTIONS) > 0) {
                        pDestinationLoc = pkRetreatPlot->GetLocation();
                    } else {
                        DirectionTypes eRightRetreat = Map::Hexspace::Direction::TurnRight(static_cast<int>(eRetreatDirection));
                        DirectionTypes eLeftRetreat = Map::Hexspace::Direction::TurnLeft(static_cast<int>(eRetreatDirection));
                        const Map::Plot::Instance* pAltPlot = pkMap->GetAdjacentPlot(pkDefender->GetLocation(), eRightRetreat);
                        if (pAltPlot) {
                            if (Formation::Movement::TestMoveTo(pkDefenderFormation, pAltPlot, NO_OPTIONS) > 0) {
                                pDestinationLoc = pAltPlot->GetLocation();
                            }
                        }
                        if (!pDestinationLoc.IsValid()) {
                            pAltPlot = pkMap->GetAdjacentPlot(pkDefender->GetLocation(), eLeftRetreat);
                            if (pAltPlot) {
                                if (Formation::Movement::TestMoveTo(pkDefenderFormation, pAltPlot, NO_OPTIONS) > 0) {
                                    pDestinationLoc = pAltPlot->GetLocation();
                                }
                            }
                        }
                    }

                    if (pDestinationLoc.IsValid()) {
                        bCanRetreat = true;
                        Unit::Placement::Set(pkDefenderFormation, pDestinationLoc, 1, 0);
                        Unit::Placement::CompleteMovement(pkDefenderFormation);

                        Formation::Instance* pkFormation = pkAttacker->EditFormation();
                        Unit::Placement::Set(pkFormation, kOriginalDefenderLoc, 1, 0);
                        if (pkFormation->CanCapture()) {
                            const auto& plotUnits = pkMap->GetUnits().GetUnits(kOriginalDefenderLoc, pkFormation->GetLocationLayer());
                            for (int i = static_cast<int>(plotUnits.size() - 1); i >= 0; --i) {
                                Unit::Instance* plotUnit = Unit::CManager::EditUnit(plotUnits[i]);
                                if (plotUnit) {
                                    if (!plotUnit->IsDelayedDeath() && !plotUnit->IsCombat() && !plotUnit->GetDefinition()->IsSpy() &&
                                            Context::Globals::GetPlayer(pkFormation->GetOwner()).IsAtWarWith(plotUnit->GetOwner())) {
                                        Unit::Instance* capturingUnit = pkFormation->EditCombatUnit();
                                        if (capturingUnit) {
                                            if (TryCaptureUnit(plotUnit, capturingUnit, plotUnit->GetLocation(), UnitTypes::NO_UNIT,
                                                    false, Player::CityID()) == CaptureResultTypes::CAPTURE_RESULT_FAILED) {
                                                Unit::Manager::Edit().Kill(plotUnit, true, pkFormation->GetOwner());
                                                Localization::String szString;
                                                szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DESTROYED_ENEMY");
                                                szString << Unit::CManager::GetTypeName(pkAttacker)
                                                    << Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS()
                                                    << Unit::CManager::GetTypeName(plotUnit);
                                                Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);

                                                Localization::String szMessage;
                                                szMessage = Localization::Lookup("LOC_NOTIFICATION_UNIT_DIED");
                                                szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_DEFENDING");
                                                szString << Unit::CManager::GetOwnerCivilizationAdjective(plotUnit)
                                                    << Unit::CManager::GetTypeName(plotUnit);
                                                szString << Unit::CManager::GetOwnerCivilizationAdjective(capturingUnit)
                                                    << Unit::CManager::GetTypeName(capturingUnit) << 0;
                                                Reporting::Notification::Send(plotUnit->GetOwner(),
                                                    0x3f11d594u, kOriginalDefenderLoc,
                                                    szMessage, szString);
                                                if (plotUnit->GetReligion().GetReligiousStrength() > 0) {
                                                    auto& kPlayer = Context::Globals::EditPlayer(
                                                        pkFormation->GetOwner());
                                                    kPlayer.EditReligion().ApplyReligiousCombatImpact(
                                                        ReligionTypes::NO_RELIGION, plotUnit->GetReligion().GetReligionType(),
                                                        pkFormation->GetLocation(), pkFormation->GetOwner(), true);
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        Unit::Placement::CompleteMovement(pkAttacker->EditFormation());
                    } else {
                        const int pushbackStrMod = Context::Globals::GetParameters()->
                            COMBAT_PUSHBACK_STRENGTH_MODIFIER();
                        const FixedPoint xAttackerStr(kResults.GetCombatStrength(MEMBER_ATTACKER));
                        const FixedPoint xAttackerStrMod = FixedPoint(pushbackStrMod) +
                            FixedPoint(kResults.GetStrengthModifier(MEMBER_ATTACKER));
                        const FixedPoint xDefenderStr(kResults.GetCombatStrength(MEMBER_DEFENDER));
                        const FixedPoint xDefenderStrMod(kResults.GetStrengthModifier(MEMBER_DEFENDER));
                        const FixedPoint xModifiedDamage(Rules::Combat::Get().CalculateUnitVsUnitDamage(
                            xDefenderStr, xDefenderStrMod, xAttackerStr, xAttackerStrMod, false));
                        const FixedPoint xAdditionalDamage = xModifiedDamage - FixedPoint(kResults.GetDamageTo(MEMBER_DEFENDER));
                        Unit::Manager::Edit().ChangeDamage(pkDefender, xAdditionalDamage.Round(), pkAttacker->GetOwner());
                    }
                }
            }
        }
    }
    return bCanRetreat;
}

// Linux XP2 RVA 0x28cf430
PlotCoord Manager::FindRetreatWhenKilledPlot(const Unit::Instance* pkUnit, bool bExclusionTest) {
    const auto* pMap = Context::Globals::GetMap();
    if (!pkUnit || !pMap || !pkUnit->GetPlot()) return PlotCoord();

    const auto* pPlayer = Player::Manager::Get().GetValidPlayer(pkUnit->GetOwner());

    const auto& RetreatDefinitions = Definitions::GetUnitRetreat_XP1Definitions();
    const auto& BuildingDefinitions = Definitions::GetBuildingDefinitions();
    const auto& ImprovementDefinitions = Definitions::GetImprovementDefinitions();
    const auto& UnitDefs = Definitions::GetUnitDefinitions();

    const auto* pUnitDef = UnitDefs.At(static_cast<uint>(pkUnit->GetType()));
    if (!pUnitDef || !pPlayer) return PlotCoord();

    PlotCoord iCurrentPlot = pkUnit->GetPlot()->GetLocation();

    int iBestDistance = INT_MAX;
    PlotCoord iClosestPlot;

    for (const auto* pDef : RetreatDefinitions) {
        if (pDef->GetUnitTypeHash() == pUnitDef->GetTypeHash()) {
            if (pDef->GetBuildingType()) {
                const auto eBuildingType = static_cast<BuildingTypes>(
                    BuildingDefinitions.FindIndex(pDef->GetBuildingTypeHash()));
                if (eBuildingType != BuildingTypes::NO_BUILDING) {
                    for (const auto& rCity : pPlayer->GetCities()) {
                        if (rCity.GetBuildings().HasBuilding(eBuildingType)) {
                            const auto* pBuildingPlot = pMap->GetPlot(rCity.GetBuildings().GetBuildingLocation(eBuildingType));
                            if (pBuildingPlot->GetLocation() != iCurrentPlot) {
                                if (Unit::Placement::IsValidLocation(pkUnit, pBuildingPlot->GetLocation(), 8, nullptr, INT_MAX, {}) == 1) {
                                    if (bExclusionTest) return pBuildingPlot->GetLocation();
                                    int iNewDistance = pMap->GetPlotDistance(pBuildingPlot->GetLocation(), iCurrentPlot);
                                    if (iNewDistance < iBestDistance) {
                                        iBestDistance = iNewDistance;
                                        iClosestPlot = pBuildingPlot->GetLocation();
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (pDef->GetImprovementType()) {
                const auto eImprovementType = static_cast<ImprovementTypes>(
                    ImprovementDefinitions.FindIndex(pDef->GetImprovementTypeHash()));
                if (eImprovementType != ImprovementTypes::NO_IMPROVEMENT) {
                    for (const int& rImprovement : pPlayer->GetImprovements().GetImprovementPlots()) {
                        const auto* pImprovementPlot = pMap->GetPlot(rImprovement);
                        if (pImprovementPlot && pImprovementPlot->GetLocation() != iCurrentPlot &&
                            pImprovementPlot->GetImprovementType() == eImprovementType && !pImprovementPlot->IsImprovementPillaged()) {
                            if (Unit::Placement::IsValidLocation(pkUnit, pImprovementPlot->GetLocation(), 8, nullptr, INT_MAX, {}) == 1) {
                                if (bExclusionTest) return pImprovementPlot->GetLocation();
                                int iNewDistance = pMap->GetPlotDistance(pImprovementPlot->GetLocation(), iCurrentPlot);
                                if (iNewDistance < iBestDistance) {
                                    iBestDistance = iNewDistance;
                                    iClosestPlot = pImprovementPlot->GetLocation();
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    if (iClosestPlot.IsValid()) return iClosestPlot;
    return PlotCoord();
}

// Linux XP2 RVA 0x28ca1d0
CaptureResultTypes Manager::TryCaptureUnit(Unit::Instance* pkUnit,
        Unit::Instance* pkCapturingUnit, PlotCoord kTargetLocation,
        UnitTypes eCaptureUnitType, bool bCombatCapture, Player::CityID kOfflimitsCity) {
    if (!pkUnit || !pkCapturingUnit || !kTargetLocation.IsValid())
        return CaptureResultTypes::CAPTURE_RESULT_FAILED;

    if (pkUnit->GetDefinition()->IsSpy())
        return CaptureResultTypes::CAPTURE_RESULT_FAILED;

    if (pkUnit->GetDefinition()->IsCanRetreatWhenCaptured()) {
        const PlotCoord kBestRetreatLocation = Rules::Movement::Get().GetBestRetreatLocation(
            pkUnit, kOfflimitsCity);
        if (!kBestRetreatLocation.IsValid()) return CaptureResultTypes::CAPTURE_RESULT_FAILED;
        const auto eResult = Unit::Placement::Set(pkUnit, kBestRetreatLocation, 0, 0);
        if (eResult != 1)
            return CaptureResultTypes::CAPTURE_RESULT_FAILED;
        pkUnit->FinishMoves();
        Unit::Operations::Manager::Edit().Clear(pkUnit);
        auto* pkGame = Context::Globals::GetGame();
        if (pkGame) {
            auto& kSignals = pkGame->GetSignals();
            kSignals.OnUnitRetreated.Dispatch(pkUnit);
        }
        return CaptureResultTypes::CAPTURE_RESULT_RETREATED;
    }

    if (pkCapturingUnit->GetFormationUnitCount() > 1) {
        if (!pkCapturingUnit->GetFormation()->CanAddUnit(pkUnit))
            return CaptureResultTypes::CAPTURE_RESULT_FAILED;
    }

    const Player::ComponentID originalUnitId(pkUnit->GetComponentID());
    UnitTypes eNewUnit = UnitTypes::NO_UNIT;
    const auto& captureTypes = Definitions::GetUnitDefinitions().At(
        static_cast<uint>(pkUnit->GetType()))->GetCaptureCollection();
    for (const auto& captureType : captureTypes) {
        const auto potentialCapture = static_cast<UnitTypes>(
            captureType->GetBecomeUnitReference()->GetCollectionIndex());
        eNewUnit = potentialCapture;
        break;
    }

    if (pkUnit->IsCombat() && pkUnit->GetDomain() == pkCapturingUnit->GetDomain()) {
        if (!pkCapturingUnit->GetCombatModifiers().CanCaptureCombatUnits() && !bCombatCapture)
            return CaptureResultTypes::CAPTURE_RESULT_FAILED;
        if (pkUnit->IsBarbarian()) return CaptureResultTypes::CAPTURE_RESULT_FAILED;
        const int iCaptureChance = Rules::Combat::Get().GetCaptureChance(pkUnit, pkCapturingUnit);
        const int iDiceRoll = Context::Globals::GetGame()->GetRandNum(100, "Unit Capture Chance");
        if (iDiceRoll > iCaptureChance) return CaptureResultTypes::CAPTURE_RESULT_FAILED;
        if (eCaptureUnitType == UnitTypes::NO_UNIT) {
            eNewUnit = pkUnit->GetType();
        } else {
            eNewUnit = eCaptureUnitType;
        }

        int newDamage = 0;
        if (Definitions::GetUnitDefinitions().At(static_cast<uint>(eNewUnit))->GetCombat() > 0) {
            newDamage = static_cast<int>(static_cast<float>(
                Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS()) * 0.75f);
        }
        pkUnit->SetDamage(newDamage);
    }
    if (eNewUnit == UnitTypes::NO_UNIT) return CaptureResultTypes::CAPTURE_RESULT_FAILED;

    const PlayerTypes originalOwner = pkUnit->GetOriginalOwner();
    (void)originalOwner;
    const PlayerTypes ePreCaptureOwner = pkUnit->GetOwner();
    const int iBuildCharges = pkUnit->GetBuildCharges();
    const int iDamage = pkUnit->GetDamage();
    const bool bEmbarked = pkUnit->IsEmbarked();
    Game::Instance::Edit().EditGlobalAi().GetMayhemTracker().LogCapture(pkCapturingUnit, pkUnit);
    Unit::Manager::Edit().Kill(pkUnit, true, PlayerTypes::NO_PLAYER);
    const PlayerTypes capturingPlayer = pkCapturingUnit->GetOwner();
    auto& player = Context::Globals::GetPlayer(capturingPlayer);
    auto* capturedUnit = Unit::Manager::Edit().InitUnit(&player, eNewUnit, PlotCoord());
    if (capturedUnit) {
        capturedUnit->SetOriginalOwner(ePreCaptureOwner);
        if (pkCapturingUnit->IsBarbarian())
            capturedUnit->SetBarbarianTribeIndex(pkCapturingUnit->GetBarbarianTribeIndex());
        if (Unit::Placement::IsValidLocation(capturedUnit, kTargetLocation, 0, nullptr,
                INT_MAX, {})) {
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
            Reporting::Event::Send(0x664a37b6u, originalUnitId,
                static_cast<int>(ePreCaptureOwner), static_cast<int>(capturingPlayer));

            Localization::String szMessage;
            Localization::String szSummary;
            szMessage = Localization::Lookup("LOC_NOTIFICATION_UNIT_CAPTURED_MESSAGE");
            szSummary = Localization::Lookup("LOC_NOTIFICATION_UNIT_CAPTURED_SUMMARY");
            szSummary << Unit::CManager::GetTypeName(capturedUnit)
                << Unit::CManager::GetTypeName(pkCapturingUnit)
                << Context::Globals::GetPlayer(capturingPlayer).GetCivilizationDescription();
            Reporting::Notification::Send(ePreCaptureOwner,
                0x3c00afddu, kTargetLocation, szMessage, szSummary);
        } else {
            Unit::Manager::Edit().Kill(capturedUnit, true, PlayerTypes::NO_PLAYER);
        }
    }
    return CaptureResultTypes::CAPTURE_RESULT_CAPTURED;
}

bool Manager::AttackInto(Unit::Instance* pkAttacker, const PlotCoord& kLocation,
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

bool Manager::TestAttackInto(const Unit::Instance* pkUnit, int iX, int iY) {
    return TestAttackInto(pkUnit, PlotCoord(iX, iY));
}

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

bool Manager::IsEnemyAt(const Unit::Instance* pkUnit, int iX, int iY) { return IsEnemyAt(pkUnit, PlotCoord(iX, iY)); }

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

} // namespace GameCore::Combat
