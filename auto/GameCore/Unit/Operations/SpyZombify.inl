#pragma once
#include "GameCore/Unit/Operations/SpyZombify.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Player/Manager.hpp"
namespace GameCore::Unit::Operations {
inline void SpyZombify::Register() {
    Manager::Edit().Register(Create());
}
}
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/FormationAccess.inl"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/CityHexspace.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Definition/UnitReference.hpp"
#include "GameCore/Definition/UnitOperationReference.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Definitions/GetUnitOperationDefinitions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/ProcessingData.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Unit/Operations/Types/TypeHash.hpp"
#include "Localization/String.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/UnitOperation.inl"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/NameManager.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/PlotCoord.hpp"
#include "Localization/Functions.hpp"
#include "Platform/Memory.hpp"
#include "String/BasicT.inl"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/Vector.hpp"
#include "Types/Vector.inl"
namespace GameCore::Unit::Operations {
inline SpyZombify * SpyZombify::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyZombify.cpp",
        39, 51, 0) SpyZombify();
}
}
namespace GameCore::Unit::Operations {
inline UnitOperationTypes SpyZombify::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}
}
namespace GameCore::Unit::Operations {
inline SpyZombify::SpyZombify() {
    m_uiOperationTypeHash = GetOperationHash();
}
}
namespace GameCore::Unit::Operations {
inline bool SpyZombify::CanStart(const Unit::Instance * pkUnit, const Operation &,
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
}
namespace GameCore::Unit::Operations {
inline bool SpyZombify::TurnStartCheck(Unit::Instance * pkUnit) {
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
}
namespace GameCore::Unit::Operations {
inline void SpyZombify::Start(Unit::Instance *pkUnit, const Node &kNode, StartData &kCallerData) {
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
}
namespace GameCore::Unit::Operations {
inline bool SpyZombify::Update(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    pkUnit->FinishMoves();
    kCallerData.bDone = false;
    return false;
}
}
namespace GameCore::Unit::Operations {
inline bool SpyZombify::CheckComplete(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    kCallerData.bDone = false;
    return true;
}
}
namespace GameCore::Unit::Operations {
inline int SpyZombify::GetTimeToComplete(Unit::Instance * pkUnit) const {
    const auto type = static_cast<UnitOperationTypes>(GetHash());
    return Rules::Espionage::Get().GetTimeToComplete(type, pkUnit);
}
}
namespace GameCore::Unit::Operations {
inline bool SpyZombify::Deactivate(Unit::Instance * pkUnit, const Node & kNode) {
    if (!pkUnit->GetEspionage().IsEscapingSpy()) {
        Rules::Espionage::Get().JumpToCityCenter(pkUnit, UnitOperationTypes::NO_OPERATION);
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
        Rules::Espionage::Get().ResetSpyData(pkUnit);
    }
    return BaseHandler::Deactivate(pkUnit, kNode);
}
}
namespace GameCore::Unit::Operations {
inline Localization::String SpyZombify::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    const Localization::String text = Localization::Lookup("LOC_ESPIONAGE_PARTISAN_REWARD");
    return Rules::Espionage::Get().BuildOperationConfirmationText(static_cast<GameCore::UnitOperationTypes>(GetHash()), pkUnit, text);
}
}
namespace GameCore::Unit::Operations {
inline Localization::String SpyZombify::GetOperationDetailText(
    GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    if (Definitions::GetUnitOperationDefinitions().Find(GetHash())) {
        Localization::String text;
        text = Localization::Lookup("LOC_UNITCOMMAND_SPY_SUMMON_ZOMBIES_DESCRIPTION");
        return text;
    }
    return Localization::String("");
}
}
