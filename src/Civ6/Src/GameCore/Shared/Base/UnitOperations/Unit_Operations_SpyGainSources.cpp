#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyGainSources.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitOperationDefinitions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Rules/Espionage/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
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
#include "CivTech/Libs/Types/Types_Vector.h"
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

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2daf7b0
UnitOperationTypes SpyGainSources::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2daf7e0
SpyGainSources::SpyGainSources() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2daf810
bool SpyGainSources::CanStart(const Unit::Instance * pkUnit, const Operation &,
        const Map::Plot::Instance * pkPlot, bool, ResultsType *) const {
    bool bCanStart = true;
    if (pkUnit) {
        const auto * pkUnitDefinition = Definitions::GetUnitDefinitions().At(
            static_cast<uint>(pkUnit->GetType()));
        if (pkUnitDefinition && !pkUnitDefinition->IsSpy()) goto cannot_start;
        if (!pkUnit->GetLocation().IsValid()) goto cannot_start;
        if (!pkPlot->GetLocation().IsValid()) goto cannot_start;
        if (!pkPlot->IsCity()) goto cannot_start;
        if (pkPlot->GetOwner() == pkUnit->GetOwner()) goto cannot_start;
        if (Context::Globals::GetPlayer(pkPlot->GetOwner()).GetDiplomacy().HasAllied(
                pkUnit->GetOwner())) goto cannot_start;
        auto * pkCity = City::CManager::EditCity(pkPlot->GetCityAttributes().GetOwningCity());
        if (Context::Globals::GetPlayer(pkUnit->GetOwner()).GetEspionage().GetSourceTurnsRemaining(
                pkCity) > 0) goto cannot_start;
        if (Rules::Espionage::Get().IsCityCenterContaminated(pkCity)) goto cannot_start;
    }
    return bCanStart;

cannot_start:
    bCanStart = false;
    return bCanStart;
}

// Linux XP2 RVA 0x2daf960
void SpyGainSources::Start(Unit::Instance *pkUnit, const Node &kNode, StartData &kCallerData) {
    const auto operation = static_cast<UnitOperationTypes>(GetHash());
    const int turns = Rules::Espionage::Get().GetTimeToComplete(operation, pkUnit);
    pkUnit->EditEspionage().SetOperation(operation);
    pkUnit->EditEspionage().SetOperationEndTurn(Context::Globals::GetGame()->GetCurrentGameTurn() + turns);
    Context::Globals::EditPlayer(pkUnit->GetOwner()).EditDiplomacy().RecheckVisibilityOn(pkUnit->GetPlot()->GetOwner());
    kCallerData.bAction = true;
    Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(), 0);
}

// Linux XP2 RVA 0x2dafa50
bool SpyGainSources::Update(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    pkUnit->FinishMoves();
    kCallerData.bDone = false;
    return false;
}

// Linux XP2 RVA 0x2dafa70
bool SpyGainSources::CheckComplete(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    kCallerData.bDone = false;
    return true;
}

// Linux XP2 RVA 0x2dafa80
bool SpyGainSources::TurnStartCheck(Unit::Instance * pkUnit) {
    if (!pkUnit) return false;

    const auto owningCity = pkUnit->GetPlot()->GetCityAttributes().GetOwningCity();
    const auto * pkCity = City::CManager::GetCity(owningCity);
    if (!pkCity) return false;

    if (Context::Globals::GetPlayer(pkUnit->GetOwner()).GetDiplomacy().HasAllied(pkCity->GetOwner())) {
        const auto operation = static_cast<UnitOperationTypes>(GetHash());
        Rules::Espionage::Get().AbortMission(operation, pkUnit);
    } else if (!pkUnit->GetEspionage().GetOperationEndTurn() >
            Context::Globals::GetGame()->GetCurrentGameTurn()) {
        ResolveOperation(pkUnit);
    } else {
        return false;
    }
    return true;
}

// Linux XP2 RVA 0x2dafb60
int SpyGainSources::GetTimeToComplete(Unit::Instance * pkUnit) const {
    const auto type = static_cast<UnitOperationTypes>(GetHash());
    return Rules::Espionage::Get().GetTimeToComplete(type, pkUnit);
}

// Linux XP2 RVA 0x2dafd50
void SpyGainSources::ResolveOperation(Unit::Instance * pkUnit) {
    auto * pkCity = City::CManager::EditCity(
        pkUnit->GetPlot()->GetCityAttributes().GetOwningCity());
    const auto * pkDefinition = Definitions::GetUnitOperationDefinitions().Find(GetHash());
    Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);

    if (pkCity && pkDefinition) {
        const int bonus = Context::Globals::GetParameters()->ESPIONAGE_BONUS_GAIN_SOURCES();
        const int turns = pkDefinition->GetTurns();
        const int multiplier = Context::Globals::GetParameters()->ESPIONAGE_GAIN_SOURCES_DURATION_MULTIPLIER();
        const int durationBeforeGameSpeed = turns * multiplier;
        const int duration = Rules::Economic::Get().AdjustForGameSpeed(durationBeforeGameSpeed);
        Context::Globals::EditPlayer(pkUnit->GetOwner()).EditEspionage().AddCityWithSources(
            pkCity->GetComponentID());

        Localization::String summary;
        summary = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_SPY_CITY_SOURCES_GAINED_SUMMARY"));
        summary << pkUnit->GetName();
        summary << pkCity->GetName();
        summary << bonus;
        summary << duration;

        Localization::String message;
        message = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_SPY_CITY_SOURCES_GAINED_MESSAGE"));
        Reporting::Notification::Send(pkUnit->GetOwner(),
            0xb0314391u, pkUnit->GetLocation(), message, summary);

        pkUnit->EditEspionage().SetOperation(UnitOperationTypes::NO_OPERATION);
        pkUnit->EditEspionage().SetOperationEndTurn(0);
    } else {
        pkUnit->EditEspionage().SetOperation(UnitOperationTypes::NO_OPERATION);
        pkUnit->EditEspionage().SetOperationEndTurn(0);
    }
}

// Linux XP2 RVA 0x2db0020
bool SpyGainSources::Deactivate(Unit::Instance * pkUnit, const Node & kNode) {
    const auto type = static_cast<UnitOperationTypes>(GetHash());
    Rules::Espionage::Get().JumpToCityCenter(pkUnit, type);
    Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
    Rules::Espionage::Get().ResetSpyData(pkUnit);
    return BaseHandler::Deactivate(pkUnit, kNode);
}

// Linux XP2 RVA 0x2dafb90
Localization::String SpyGainSources::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    const GameCore::UnitOperationTypes eOperation = static_cast<GameCore::UnitOperationTypes>(GetHash());
    const int iTurns = Rules::Espionage::Get().GetTimeToComplete(eOperation, pkUnit);
    if (const auto * pkDefinition = Definitions::GetUnitOperationDefinitions().Find(static_cast<uint>(eOperation))) {
        const int iBaseDuration = pkDefinition->GetTurns() * Context::Globals::GetParameters()->ESPIONAGE_GAIN_SOURCES_DURATION_MULTIPLIER();
        const int iDuration = Rules::Economic::Get().AdjustForGameSpeed(iBaseDuration);
        Localization::String text = Localization::Lookup("LOC_ESPIONAGE_GAIN_SOURCES");
        text << iTurns;
        text << iDuration;
        return text;
    }
    return Localization::String();
}

// Linux XP2 RVA 0x2dafc50
Localization::String SpyGainSources::GetOperationDetailText(
    GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    if (const auto * pkDefinition = Definitions::GetUnitOperationDefinitions().Find(GetHash())) {
        const int iBonus = Context::Globals::GetParameters()->ESPIONAGE_BONUS_GAIN_SOURCES();
        const int iBaseDuration = pkDefinition->GetTurns() * Context::Globals::GetParameters()->ESPIONAGE_GAIN_SOURCES_DURATION_MULTIPLIER();
        const int iDuration = Rules::Economic::Get().AdjustForGameSpeed(iBaseDuration);
        Localization::String text;
        text = Localization::Lookup("LOC_SPYMISSIONDETAILS_UNITOPERATION_SPY_GAIN_SOURCES");
        text << iBonus;
        text << iDuration;
        return text;
    }
    return Localization::String();
}

// Linux XP2 RVA 0x2daf710
void SpyGainSources::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2daf740
SpyGainSources * SpyGainSources::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyGainSources.cpp",
        32, 51, 0) SpyGainSources();
}

} // namespace GameCore::Unit::Operations
