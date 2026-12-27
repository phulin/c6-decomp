#include "Localization/String.hpp"
#include "GameCore/Unit/Operations/SpyDisruptRocketry.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/ProcessingData.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/UnitOperation.inl"
#include "GameCore/Definitions/GetUnitOperationDefinitions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/NameManager.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Message/Signal.inl"
#include "Localization/Functions.hpp"
#include "Platform/Memory.hpp"
#include "String/BasicT.inl"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "Types/Vector.hpp"
#include "Types/Vector.inl"
#include "au/GameCore/Unit/Operations/SpyDisruptRocketry.cpp.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2dae5e0
void SpyDisruptRocketry::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dae610
SpyDisruptRocketry * SpyDisruptRocketry::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyDisruptRocketry.cpp",
        35, 51, 0) SpyDisruptRocketry();
}

// Linux XP2 RVA 0x2dae680
UnitOperationTypes SpyDisruptRocketry::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dae6b0
SpyDisruptRocketry::SpyDisruptRocketry() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dae6e0
bool SpyDisruptRocketry::CanStart(const Unit::Instance * pkUnit, const Operation &,
        const Map::Plot::Instance * pkPlot, bool, ResultsType * pkResults) const {
    if (!pkUnit) return false;

    const auto * pkUnitDefinition = Definitions::GetUnitDefinitions().At(
        static_cast<uint>(pkUnit->GetType()));
    if (pkUnitDefinition && !pkUnitDefinition->IsSpy()) return false;
    if (!pkUnit->GetLocation().IsValid()) return false;
    if (!pkPlot->GetLocation().IsValid()) return false;
    if (pkPlot->GetOwner() == pkUnit->GetOwner()) return false;
    if (!pkPlot->IsCity()) return false;
    if (Context::Globals::GetPlayer(pkPlot->GetOwner()).GetDiplomacy().HasAllied(
            pkUnit->GetOwner())) return false;

    auto * pkCity = City::CManager::GetCity(pkPlot->GetCityAttributes().GetOwningCity());
    const auto * pkOperationDefinition = Definitions::GetUnitOperationDefinitions().Find(GetHash());
    const auto * pkTargetDistrict = pkOperationDefinition->GetTargetDistrictReference();
    if (!pkTargetDistrict) return false;
    const auto districtType = static_cast<DistrictTypes>(pkTargetDistrict->GetCollectionIndex());
    if (!pkCity->GetDistricts().HasDistrict(districtType, true, true)) return false;
    if (Rules::Espionage::Get().IsRequiredDistrictContaminated(pkCity, districtType)) return false;
    if (pkCity->GetDistricts().AreAllPillaged(districtType)) return false;

    if (pkResults) {
        using DestinationFixedArray = ::Types::Vector<unsigned int,
            ::Types::LinearAlloc::DefaultInline<unsigned int, 128, 51, 0>>;
        DestinationFixedArray plotIndices;
        const auto * pkDistrict = pkCity->GetDistricts().GetDistrict(districtType, true);
        plotIndices.push_back(static_cast<unsigned int>(pkDistrict->GetPlot()->GetIndex()));
        pkResults->SetVariant(0x7341ab55u, plotIndices.begin(), plotIndices.size());
    }
    return true;
}

// Linux XP2 RVA 0x2dae930
void SpyDisruptRocketry::Start(Unit::Instance *pkUnit, const Node &kNode, StartData &kCallerData) {
    const auto &definitions = Definitions::GetUnitOperationDefinitions();
    const auto *definition = definitions.Find(GetHash());
    const auto *district = definition->GetTargetDistrictReference();
    const int turns = Rules::Espionage::Get().GetTimeToComplete(static_cast<UnitOperationTypes>(GetHash()), pkUnit);
    pkUnit->EditEspionage().SetOperation(static_cast<UnitOperationTypes>(GetHash()));
    pkUnit->EditEspionage().SetOperationEndTurn(Context::Globals::GetGame()->GetCurrentGameTurn() + turns);
    Rules::Espionage::Get().JumpToDistrict(pkUnit, static_cast<DistrictTypes>(district->GetCollectionIndex()));
    pkUnit->FinishMoves();
    auto &diplomacy = Context::Globals::EditPlayer(pkUnit->GetOwner()).EditDiplomacy();
    diplomacy.RecheckVisibilityOn(pkUnit->GetPlot()->GetOwner());
    kCallerData.bAction = true;
    Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(), 0);
}

// Linux XP2 RVA 0x2daea80
bool SpyDisruptRocketry::Update(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    pkUnit->FinishMoves();
    kCallerData.bDone = false;
    return false;
}

// Linux XP2 RVA 0x2daeaa0
bool SpyDisruptRocketry::CheckComplete(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    kCallerData.bDone = false;
    return true;
}

// Linux XP2 RVA 0x2daeab0
bool SpyDisruptRocketry::TurnStartCheck(Unit::Instance * pkUnit) {
    auto * pkCity = City::CManager::GetCity(
        pkUnit->GetPlot()->GetCityAttributes().GetOwningCity());
    if (!pkCity) {
        Rules::Espionage::Get().AbortMission(static_cast<UnitOperationTypes>(GetHash()), pkUnit);
        return true;
    }

    const auto * pkOperationDefinition = Definitions::GetUnitOperationDefinitions().Find(GetHash());
    const auto * pkTargetDistrict = pkOperationDefinition->GetTargetDistrictReference();
    if (!pkTargetDistrict) {
        Rules::Espionage::Get().AbortMission(static_cast<UnitOperationTypes>(GetHash()), pkUnit);
        return true;
    }
    const auto districtType = static_cast<DistrictTypes>(pkTargetDistrict->GetCollectionIndex());
    const bool allPillaged = pkCity->GetDistricts().AreAllPillaged(districtType);
    const bool allied = Context::Globals::GetPlayer(pkUnit->GetOwner()).GetDiplomacy().HasAllied(
        pkCity->GetOwner());
    if (allPillaged || allied) {
        Rules::Espionage::Get().AbortMission(static_cast<UnitOperationTypes>(GetHash()), pkUnit);
        return true;
    }

    if (pkUnit->GetEspionage().GetOperationEndTurn() >
            Context::Globals::GetGame()->GetCurrentGameTurn()) return false;
    ResolveOperation(pkUnit);
    return true;
}

// Linux XP2 RVA 0x2daebe0
int SpyDisruptRocketry::GetTimeToComplete(Unit::Instance * pkUnit) const {
    return Rules::Espionage::Get().GetTimeToComplete(static_cast<UnitOperationTypes>(GetHash()), pkUnit);
}

// Linux XP2 RVA 0x2daecf0
void SpyDisruptRocketry::ResolveOperation(Unit::Instance * pkUnit) {
    auto * pkCounterSpy = Rules::Espionage::Get().GetCounterSpy(pkUnit->GetLocation());
    auto * pkCity = City::CManager::EditCity(
        pkUnit->GetPlot()->GetCityAttributes().GetOwningCity());
    const int iPlotIndex = pkUnit->GetPlot()->GetIndex();
    const UnitOperationTypes eOperation = static_cast<UnitOperationTypes>(GetHash());
    if (!pkCity) {
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
        pkUnit->EditEspionage().SetOperation(UnitOperationTypes::NO_OPERATION);
        pkUnit->EditEspionage().SetOperationEndTurn(0);
        return;
    }

    const auto eResult = Rules::Espionage::Get().GetEspionageResult(
        eOperation, pkUnit, pkCounterSpy);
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
        const auto * pkOperationDefinition = Definitions::GetUnitOperationDefinitions().Find(
            static_cast<uint>(eOperation));
        const auto * pkTargetDistrict = pkOperationDefinition->GetTargetDistrictReference();
        auto * pkDistrict = City::CManager::EditDistrictAt(pkUnit->GetLocation());
        if (pkDistrict) {
            pkCity->EditDistricts().SetPillaged(
                static_cast<DistrictTypes>(pkTargetDistrict->GetCollectionIndex()),
                pkDistrict->GetLocation(), true, PlayerTypes::NO_PLAYER, CityTransferTypes::NO_TRANSFER_TYPE);
        }
        Context::Globals::GetGame()->GetSignals().OnSpyDisruptRocketry.Dispatch(
            pkUnit->GetOwner(), pkCity, false);
        Rules::Espionage::Get().JumpToCityCenter(pkUnit, UnitOperationTypes::NO_OPERATION);
        Rules::Espionage::Get().LevelUpSpy(pkUnit);
        Rules::Espionage::Get().ResetSpyData(pkUnit);
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);

        Localization::String summary;
        summary = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_SPY_DISRUPTED_ROCKETRY_SUMMARY"));
        summary << pkUnit->GetName();
        summary << pkCity->GetName();
        Localization::String message;
        message = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_SPY_DISRUPTED_ROCKETRY_MESSAGE"));
        Reporting::Notification::Send(pkUnit->GetOwner(),
            Reporting::Notification::Type(0xf133db78u), pkUnit->GetComponentID(), message, summary);

        summary = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_SPY_ENEMY_DISRUPTED_ROCKETRY_SUMMARY"));
        summary << pkCity->GetName();
        message = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_SPY_ENEMY_DISRUPTED_ROCKETRY_MESSAGE"));
        Reporting::Notification::Send(pkCity->GetOwner(),
            Reporting::Notification::Type(0xe61a977fu), pkUnit->GetLocation(), message, summary);
        break;
    }
    case Rules::EspionageResultTypes::ESPIONAGE_SUCCESS_MUST_ESCAPE: {
        const auto * pkOperationDefinition = Definitions::GetUnitOperationDefinitions().Find(
            static_cast<uint>(eOperation));
        const auto * pkTargetDistrict = pkOperationDefinition->GetTargetDistrictReference();
        auto * pkDistrict = City::CManager::EditDistrictAt(pkUnit->GetLocation());
        if (pkDistrict) {
            pkCity->EditDistricts().SetPillaged(
                static_cast<DistrictTypes>(pkTargetDistrict->GetCollectionIndex()),
                pkDistrict->GetLocation(), true, PlayerTypes::NO_PLAYER, CityTransferTypes::NO_TRANSFER_TYPE);
        }
        Context::Globals::GetGame()->GetSignals().OnSpyDisruptRocketry.Dispatch(
            pkUnit->GetOwner(), pkCity, true);
        Rules::Espionage::Get().LevelUpSpy(pkUnit);

        Localization::String summary;
        summary = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_SPY_DISRUPTED_ROCKETRY_SUMMARY"));
        summary << pkUnit->GetName();
        summary << pkCity->GetName();
        Localization::String message;
        message = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_SPY_DISRUPTED_ROCKETRY_MESSAGE"));
        Reporting::Notification::Send(pkUnit->GetOwner(),
            Reporting::Notification::Type(0xf133db78u), pkUnit->GetComponentID(), message, summary);

        summary = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_SPY_ENEMY_DISRUPTED_ROCKETRY_SUMMARY"));
        summary << pkCity->GetName();
        message = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_SPY_ENEMY_DISRUPTED_ROCKETRY_MESSAGE"));
        Reporting::Notification::Send(pkCity->GetOwner(),
            Reporting::Notification::Type(0xe61a977fu), pkUnit->GetLocation(), message, summary);

        pkUnit->EditEspionage().SetIsEscaping(true);
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_SLEEP);
        Context::Globals::EditPlayer(pkUnit->GetOwner()).EditEspionage().CheckNotifications();
        break;
    }
    default:
        break;
    }

    if (!pkUnit->GetEspionage().IsEscapingSpy())
        pkUnit->EditEspionage().SetOperation(UnitOperationTypes::NO_OPERATION);
    pkUnit->EditEspionage().SetOperationEndTurn(0);
    const int nameIndex = Context::Globals::GetPlayer(pkUnit->GetOwner()).GetNameManager().
        GetIndexFromCitizenName(pkUnit->GetName());
    const int level = pkUnit->GetExperience().GetLevel() + pkUnit->GetExperience().CanPromote();
    Context::Globals::EditPlayer(pkUnit->GetOwner()).EditEspionage().AddSpyMission(
        nameIndex, eOperation, pkCity->GetOwner(), iPlotIndex, pkCity->GetID(), eResult, level, -1);
}

// Linux XP2 RVA 0x2daf670
bool SpyDisruptRocketry::Deactivate(Unit::Instance * pkUnit, const Node & kNode) {
    if (!pkUnit->GetEspionage().IsEscapingSpy()) {
        Rules::Espionage::Get().JumpToCityCenter(pkUnit, UnitOperationTypes::NO_OPERATION);
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
        Rules::Espionage::Get().ResetSpyData(pkUnit);
    }
    return BaseHandler::Deactivate(pkUnit, kNode);
}

// Linux XP2 RVA 0x2daec10
Localization::String SpyDisruptRocketry::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    const Localization::String text = Localization::Lookup("LOC_ESPIONAGE_ROCKETRY_REWARD");
    return Rules::Espionage::Get().BuildOperationConfirmationText(static_cast<GameCore::UnitOperationTypes>(GetHash()), pkUnit, text);
}

// Linux XP2 RVA 0x2daecd0
Localization::String SpyDisruptRocketry::GetOperationDetailText(
    GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    return Localization::String("");
}

} // namespace GameCore::Unit::Operations
