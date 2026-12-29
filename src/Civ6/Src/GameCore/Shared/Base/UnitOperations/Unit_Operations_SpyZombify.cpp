#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Rules/Espionage/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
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
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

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

void SpyZombify::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2db63e0
SpyZombify * SpyZombify::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_SpyZombify.cpp"),
        39, 51, 0) SpyZombify();
}

// Linux XP2 RVA 0x2db6450
UnitOperationTypes SpyZombify::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2db6480
SpyZombify::SpyZombify() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2db64b0
bool SpyZombify::CanStart(const Unit::Instance * pkUnit, const Operation &,
        const Map::Plot::Instance * pkPlot, bool, ResultsType * pkResults) const {
    if (!pkUnit) return false;

    const auto * pkUnitInfo = Definitions::GetUnitDefinitions().At(
        static_cast<uint>(pkUnit->GetType()));
    if (pkUnitInfo && !pkUnitInfo->IsSpy()) return false;
    if (!pkUnit->GetLocation().IsValid()) return false;
    if (pkPlot->GetOwner() == pkUnit->GetOwner()) return false;
    if (!pkPlot->IsCity()) return false;
    if (Context::Globals::GetPlayer(pkPlot->GetOwner()).GetDiplomacy().HasAllied(
            pkUnit->GetOwner())) return false;
    if (!pkPlot->GetLocation().IsValid()) return false;

    const auto * pkCity = City::CManager::GetCity(pkPlot->GetCityAttributes().GetOwningCity());
    const auto & kOperations = Definitions::GetUnitOperationDefinitions();
    const auto * rOperationDef = kOperations.Find(GetHash());
    if (!rOperationDef) return false;
    const auto * pDistrict = rOperationDef->GetTargetDistrictReference();
    if (!pDistrict) return false;
    const auto eDistrict = static_cast<DistrictTypes>(pDistrict->GetCollectionIndex());

    if (pkResults) {
        using DestinationFixedArray = ::Types::Vector<unsigned int,
            ::Types::LinearAlloc::DefaultInline<unsigned int, 128, 51, 0>>;
        DestinationFixedArray kDestinations;
        const auto * pkDistrict = pkCity->GetDistricts().GetDistrict(eDistrict, true);
        kDestinations.push_back(pkDistrict->GetPlot()->GetIndex());
        pkResults->SetVariant(0x7341ab55u, kDestinations.begin(), kDestinations.size());
    }
    return true;
}

// Linux XP2 RVA 0x2db66c0
void SpyZombify::Start(Unit::Instance *pkUnit, const Node &kNode, StartData &kCallerData) {
    const auto &definitions = Definitions::GetUnitOperationDefinitions();
    const auto operation = static_cast<UnitOperationTypes>(GetHash());
    const auto *definition = definitions.Find(GetHash());
    const auto *district = definition->GetTargetDistrictReference();
    const int turns = Rules::Espionage::Get().GetTimeToComplete(operation, pkUnit);
    pkUnit->EditEspionage().SetOperation(operation);
    pkUnit->EditEspionage().SetOperationEndTurn(Context::Globals::GetGame()->GetCurrentGameTurn() + turns);
    Rules::Espionage::Get().JumpToDistrict(pkUnit, static_cast<DistrictTypes>(district->GetCollectionIndex()));
    pkUnit->FinishMoves();
    auto &diplomacy = Context::Globals::EditPlayer(pkUnit->GetOwner()).EditDiplomacy();
    diplomacy.RecheckVisibilityOn(pkUnit->GetPlot()->GetOwner());
    kCallerData.bAction = true;
    Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(), 0);
}

// Linux XP2 RVA 0x2db6800
bool SpyZombify::Update(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    pkUnit->FinishMoves();
    kCallerData.bDone = false;
    return false;
}

// Linux XP2 RVA 0x2db6820
bool SpyZombify::CheckComplete(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    kCallerData.bDone = false;
    return true;
}

// Linux XP2 RVA 0x2db6830
bool SpyZombify::TurnStartCheck(Unit::Instance * pkUnit) {
    if (!pkUnit) return false;
    const auto * pkCity = City::CManager::GetCity(
        pkUnit->GetPlot()->GetCityAttributes().GetOwningCity());
    if (!pkCity) return false;

    if (Context::Globals::GetPlayer(pkUnit->GetOwner()).GetDiplomacy().HasAllied(
            pkCity->GetOwner())) {
        UnitOperationTypes eOperation = static_cast<UnitOperationTypes>(GetHash());
        Rules::Espionage::Get().AbortMission(eOperation, pkUnit);
    }
    if (pkUnit->GetEspionage().GetOperationEndTurn() >
            Context::Globals::GetGame()->GetCurrentGameTurn()) return false;
    ResolveOperation(pkUnit);
    return true;
}

// Linux XP2 RVA 0x2db6910
int SpyZombify::GetTimeToComplete(Unit::Instance * pkUnit) const {
    const auto type = static_cast<UnitOperationTypes>(GetHash());
    return Rules::Espionage::Get().GetTimeToComplete(type, pkUnit);
}

// Linux XP2 RVA 0x2db6940
Localization::String SpyZombify::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    const Localization::String text = Localization::Lookup("LOC_ESPIONAGE_PARTISAN_REWARD");
    return Rules::Espionage::Get().BuildOperationConfirmationText(static_cast<GameCore::UnitOperationTypes>(GetHash()), pkUnit, text);
}

// Linux XP2 RVA 0x2db6a00
Localization::String SpyZombify::GetOperationDetailText(
    GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    if (Definitions::GetUnitOperationDefinitions().Find(GetHash())) {
        Localization::String text;
        text = Localization::Lookup("LOC_UNITCOMMAND_SPY_SUMMON_ZOMBIES_DESCRIPTION");
        return text;
    }
    return Localization::String("");
}

// Linux XP2 RVA 0x2db7620
bool SpyZombify::Deactivate(Unit::Instance * pkUnit, const Node & kNode) {
    if (!pkUnit->GetEspionage().IsEscapingSpy()) {
        Rules::Espionage::Get().JumpToCityCenter(pkUnit, UnitOperationTypes::NO_OPERATION);
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
        Rules::Espionage::Get().ResetSpyData(pkUnit);
    }
    return BaseHandler::Deactivate(pkUnit, kNode);
}

} // namespace GameCore::Unit::Operations
