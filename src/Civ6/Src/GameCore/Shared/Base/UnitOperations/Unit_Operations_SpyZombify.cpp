#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Reconstruction/inc/GameCore/Rules/Espionage/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitOperationDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyZombify.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.parts/UnitOperation.inl"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitOperationDefinitions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.parts/Type.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/GameCore/Unit/Operations/SpyZombify.cpp.h"

#include <EASTL/vector.h>

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db6aa0
void SpyZombify::ResolveOperation(Unit::Instance * pkUnit) {
    UnitOperationTypes eOperation = static_cast<UnitOperationTypes>(GetHash());
    auto * pkCounterSpy = Rules::Espionage::Get().GetCounterSpy(pkUnit->GetLocation());
    auto * pkCity = City::CManager::EditCity(
        pkUnit->GetPlot()->GetCityAttributes().GetOwningCity());
    const int iPlotIndex = pkUnit->GetPlot()->GetIndex();

    if (!pkCity) {
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
        pkUnit->EditEspionage().SetOperation(UnitOperationTypes::NO_OPERATION);
        pkUnit->EditEspionage().SetOperationEndTurn(0);
        return;
    }

    auto eResult = Rules::Espionage::Get().GetEspionageResult(
        eOperation, pkUnit, pkCounterSpy);
    if (pkUnit->GetPlot()->IsCity()) {
        const bool bMinor = Context::Globals::GetPlayer(pkUnit->GetPlot()->GetOwner()).IsMinor();
        int iAdjustedResult = 0;
        if (!bMinor) iAdjustedResult = static_cast<int>(eResult);
        if (eResult != Rules::EspionageResultTypes::ESPIONAGE_CAPTURED)
            iAdjustedResult = static_cast<int>(eResult);
        eResult = static_cast<Rules::EspionageResultTypes>(iAdjustedResult);
    }

    switch (eResult) {
    case Rules::EspionageResultTypes::ESPIONAGE_KILLED:
        Rules::Espionage::Get().AwardCounterYield(pkUnit, pkCity->GetOwner());
        Rules::Espionage::Get().KillSpy(eOperation, pkUnit, pkCounterSpy);
        if (pkCounterSpy)
            Rules::Espionage::Get().RewardCounterSpy(eOperation, eResult, pkCounterSpy);
        break;
    case Rules::EspionageResultTypes::ESPIONAGE_CAPTURED:
        Rules::Espionage::Get().AwardCounterYield(pkUnit, pkCity->GetOwner());
        Rules::Espionage::Get().CaptureSpy(eOperation, pkUnit, pkCounterSpy);
        if (pkCounterSpy)
            Rules::Espionage::Get().RewardCounterSpy(eOperation, eResult, pkCounterSpy);
        break;
    case Rules::EspionageResultTypes::ESPIONAGE_FAIL_MUST_ESCAPE:
        pkUnit->EditEspionage().SetIsEscaping(true);
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_SLEEP);
        Context::Globals::EditPlayer(pkUnit->GetOwner()).EditEspionage().CheckNotifications();
        break;
    case Rules::EspionageResultTypes::ESPIONAGE_FAIL_UNDETECTED:
        Rules::Espionage::Get().ResetFailedSpy(eOperation, pkUnit);
        break;
    case Rules::EspionageResultTypes::ESPIONAGE_SUCCESS_UNDETECTED: {
        const auto & kOperations = Definitions::GetUnitOperationDefinitions();
        const auto * pDistrict = kOperations.Find(static_cast<uint>(eOperation))->GetTargetDistrictReference();
        SpawnSomeZombies(pkUnit);
        Rules::Espionage::Get().JumpToCityCenter(pkUnit, UnitOperationTypes::NO_OPERATION);
        Rules::Espionage::Get().LevelUpSpy(pkUnit);
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
        Rules::Espionage::Get().ResetSpyData(pkUnit);

        Localization::String szSummary;
        {
            const Localization::String text = Localization::Lookup(
                "LOC_NOTIFICATION_SPY_SUMMONED_ZOMBIES_SUMMARY");
            szSummary = text;
        }
        szSummary << pkUnit->GetName();
        szSummary << pkCity->GetName();
        Localization::String szMessage;
        {
            const Localization::String text = Localization::Lookup(
                "LOC_NOTIFICATION_SPY_SUMMONED_ZOMBIES_MESSAGE");
            szMessage = text;
        }
        Reporting::Notification::Send(pkUnit->GetOwner(),
            0xeeb7c6d5u, pkUnit->GetComponentID(),
            szMessage, szSummary);

        {
            const Localization::String text = Localization::Lookup(
                "LOC_NOTIFICATION_SPY_ENEMY_SUMMONED_ZOMBIES_SUMMARY");
            szSummary = text;
        }
        szSummary << pkCity->GetName();
        {
            const Localization::String text = Localization::Lookup(
                "LOC_NOTIFICATION_SPY_ENEMY_SUMMONED_ZOMBIES_MESSAGE");
            szMessage = text;
        }
        Reporting::Notification::Send(pkCity->GetOwner(),
            0xff110dd1u, pkUnit->GetLocation(),
            szMessage, szSummary);
        break;
    }
    case Rules::EspionageResultTypes::ESPIONAGE_SUCCESS_MUST_ESCAPE: {
        const auto & kOperations = Definitions::GetUnitOperationDefinitions();
        const auto * pDistrict = kOperations.Find(static_cast<uint>(eOperation))->GetTargetDistrictReference();
        SpawnSomeZombies(pkUnit);
        Rules::Espionage::Get().LevelUpSpy(pkUnit);

        Localization::String szSummary;
        {
            const Localization::String text = Localization::Lookup(
                "LOC_NOTIFICATION_SPY_SUMMONED_ZOMBIES_SUMMARY");
            szSummary = text;
        }
        szSummary << pkUnit->GetName();
        szSummary << pkCity->GetName();
        Localization::String szMessage;
        {
            const Localization::String text = Localization::Lookup(
                "LOC_NOTIFICATION_SPY_SUMMONED_ZOMBIES_MESSAGE");
            szMessage = text;
        }
        Reporting::Notification::Send(pkUnit->GetOwner(),
            0xeeb7c6d5u, pkUnit->GetComponentID(),
            szMessage, szSummary);

        {
            const Localization::String text = Localization::Lookup(
                "LOC_NOTIFICATION_SPY_ENEMY_SUMMONED_ZOMBIES_SUMMARY");
            szSummary = text;
        }
        szSummary << pkCity->GetName();
        {
            const Localization::String text = Localization::Lookup(
                "LOC_NOTIFICATION_SPY_ENEMY_SUMMONED_ZOMBIES_MESSAGE");
            szMessage = text;
        }
        Reporting::Notification::Send(pkCity->GetOwner(),
            0xff110dd1u, pkUnit->GetLocation(),
            szMessage, szSummary);

        pkUnit->EditEspionage().SetIsEscaping(true);
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_SLEEP);
        Context::Globals::GetPlayer(pkUnit->GetOwner()).EditEspionage().CheckNotifications();
        break;
    }
    default:
        break;
    }

    if (!pkUnit->GetEspionage().IsEscapingSpy())
        pkUnit->EditEspionage().SetOperation(UnitOperationTypes::NO_OPERATION);
    pkUnit->EditEspionage().SetOperationEndTurn(0);

    const auto eOwner = pkUnit->GetOwner();
    auto & kNameManager = Context::Globals::GetPlayer(eOwner).GetNameManager();
    const int iNameIndex = kNameManager.GetIndexFromCitizenName(pkUnit->GetName());
    const int iLevel = pkUnit->GetExperience().GetLevel() +
        pkUnit->GetExperience().CanPromote();
    auto & kPlayerEspionage = Context::Globals::EditPlayer(pkUnit->GetOwner()).EditEspionage();
    kPlayerEspionage.AddSpyMission(iNameIndex, eOperation, pkCity->GetOwner(), iPlotIndex,
        pkCity->GetID(), eResult, iLevel, -1);
}

// Linux XP2 RVA 0x2db7340
void SpyZombify::SpawnSomeZombies(Unit::Instance * pkUnit) {
    if (!pkUnit) return;
    auto * pkCity = City::CManager::EditCity(
        pkUnit->GetPlot()->GetCityAttributes().GetOwningCity());
    if (!pkCity) return;

    UnitOperationTypes eOperation = static_cast<UnitOperationTypes>(GetHash());
    const auto & kOperations = Definitions::GetUnitOperationDefinitions();
    const Definition::UnitOperationReference pOperation =
        kOperations.Find(static_cast<uint>(eOperation));
    if (!pOperation) return;
    int iChance = pOperation->GetProperty(0x1e75d8adu);
    if (iChance <= 0) return;

    const Definition::UnitReference pZombieDef =
        Definitions::GetUnitDefinitions().Find("UNIT_MODE_ZOMBIE");
    if (!pZombieDef) return;
    if (Player::Manager::Edit().GetAliveBarbarians().size() == 0) return;
    Player::Instance * pBarbarianPlayer = Player::Manager::Edit().GetAliveBarbarians()[0];
    if (!pBarbarianPlayer) return;

    eastl::vector<PlotCoord> plotsToCheck;
    const int iNumPlotsAroundCity = City::CityHexspace::GetNumPlots();
    for (int iI = 0; iI < iNumPlotsAroundCity; ++iI) {
        const auto * pPlot = City::CityHexspace::GetPlotFromCityIndex(pkCity, iI);
        if (pPlot && pkCity->GetCitizens().IsPlotWorked(pPlot))
            plotsToCheck.push_back(pPlot->GetLocation());
    }

    const char * pszRandReason = "Rolling for SpyZombify operation";
    for (const PlotCoord cPlot : plotsToCheck) {
        int iDiceRoll = Context::Globals::GetGame()->GetRandNum(
            100, pszRandReason);
        if (iChance > iDiceRoll) {
            auto * pUnit = Unit::Manager::Edit().InitUnit(pBarbarianPlayer,
                static_cast<UnitTypes>(pZombieDef->GetCollectionIndex()), cPlot);
            if (pUnit) {
                PlotCoord alternateLocation;
                const auto result = Unit::Placement::IsValidLocation(pUnit->GetFormation(), cPlot,
                    0x10, &alternateLocation, 0x7fffffff, {});
                if (result == 2)
                    Unit::Placement::Set(pUnit->EditFormation(), alternateLocation, 1, 0);
            }
        }
    }
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations {

void SpyZombify::Register() {
    Manager::Edit().Register(Create());
}

} // namespace GameCore::Unit::Operations
