#pragma once
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyZombify.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitOperationDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.parts/UnitOperation.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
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
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
namespace GameCore::Unit::Operations {
inline SpyZombify * SpyZombify::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_SpyZombify.cpp"),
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
