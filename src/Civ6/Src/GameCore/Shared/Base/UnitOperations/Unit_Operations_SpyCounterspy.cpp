#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyCounterspy.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Reconstruction/inc/GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitOperationDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Espionage/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/GameCore/Unit/Operations/SpyCounterspy.cpp.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2dadbd0
UnitOperationTypes SpyCounterspy::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dadc00
SpyCounterspy::SpyCounterspy() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dadc30
bool SpyCounterspy::CanStart(const Unit::Instance * pkUnit, const Operation & kRequest,
        const Map::Plot::Instance * pkPlot, bool bIsExclusionTest, ResultsType * pkResults) const {
    if (pkUnit) {
        const auto * pkUnitInfo = Definitions::GetUnitDefinitions().At(
            static_cast<uint>(pkUnit->GetType()));
        if (pkUnitInfo) {
            if (!pkUnitInfo->IsSpy()) return false;
        }
        if (!pkPlot->GetLocation().IsValid()) return false;
        if (!pkPlot->IsCity()) return false;
        if (pkPlot->GetOwner() != pkUnit->GetOwner()) return false;
        if (!pkUnit->GetPlot()) return false;
        if (!pkUnit->GetPlot()->IsCity()) return false;
        if (bIsExclusionTest) return true;

        auto kTargetLocation = kRequest.pkParameters
            ? GetParameters(kRequest.pkParameters.get())->AsLocation() : PlotCoord();
        if (!kTargetLocation.IsValid()) {
            if (pkResults) {
                using DestinationFixedArray = ::Types::Vector<unsigned int,
                    ::Types::LinearAlloc::DefaultInline<unsigned int, 128, 51, 0>>;
                DestinationFixedArray kDestinations;
                const auto * pkCity = City::CManager::GetCityAt(pkPlot->GetLocation());
                for (const auto & districtId : pkCity->GetDistricts()) {
                    auto * const district = pkCity->GetDistricts().Find(districtId);
                    if (district && district->GetPlot()->GetCityAttributes().GetWonderType() ==
                            static_cast<BuildingTypes>(-1) && district->IsComplete()) {
                        if (!pkCity->GetDistricts().IsContaminated(district->GetType())) {
                            const auto & districts = Definitions::GetDistrictDefinitions();
                            if (!districts.At(static_cast<uint>(district->GetType()))->IsInternalOnly()) {
                                kDestinations.push_back(static_cast<uint>(district->GetPlot()->GetIndex()));
                            }
                        }
                    }
                }

                if (!kDestinations.empty()) {
                    pkResults->SetVariant(0x7341ab55u, kDestinations.begin(), kDestinations.size());
                    return true;
                }
            }
        } else {
            if (IsValidTeleportDestination(pkUnit, kTargetLocation)) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2dadf30
void SpyCounterspy::Start(Unit::Instance * pkUnit, const Node & kNode, StartData & kCallerData) {
    const auto destination = GetParameters(kNode.pkParameters.get())->AsLocation();
    if (!destination.IsValid()) return;

    Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()),
                           pkUnit->GetComponentID(), 0);
    Placement::Set(pkUnit, destination, 0, 0);
    pkUnit->FinishMoves();

    const auto & definitions = Definitions::GetUnitOperationDefinitions();
    const auto * definition = definitions.Find(GetHash());
    if (!definition) {
        kCallerData.bDelete = true;
        return;
    }

    const int turns = Rules::Economic::Get().AdjustForGameSpeed(definition->GetTurns());
    pkUnit->EditEspionage().SetOperation(static_cast<UnitOperationTypes>(GetHash()));
    pkUnit->EditEspionage().SetOperationEndTurn(
        Context::Globals::GetGame()->GetCurrentGameTurn() + turns);
    Context::Globals::EditPlayer(pkUnit->GetOwner()).EditDiplomacy().RecheckVisibilityOn(pkUnit->GetPlot()->GetOwner());
    kCallerData.bAction = true;
    Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()),
                           pkUnit->GetComponentID(), 0);
}

// Linux XP2 RVA 0x2dae0e0
SharedParameters::InstanceRef SpyCounterspy::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_SpyCounterspy.cpp"),
        167, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2dae170
bool SpyCounterspy::Update(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    pkUnit->FinishMoves();
    kCallerData.bDone = false;
    return false;
}

// Linux XP2 RVA 0x2dae190
bool SpyCounterspy::CheckComplete(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    kCallerData.bDone = false;
    return true;
}

// Linux XP2 RVA 0x2dae1a0
void SpyCounterspy::ResolveOperation(Unit::Instance * pkUnit) {
    if (!pkUnit) return;

    const auto * pkPlot = pkUnit->GetPlot();
    if (!pkPlot) return;
    const int plotIndex = pkPlot->GetIndex();
    auto * pkCity = City::CManager::EditCity(pkPlot->GetCityAttributes().GetOwningCity());
    if (pkCity) {
        Rules::Espionage::Get().JumpToCityCenter(pkUnit, UnitOperationTypes::NO_OPERATION);
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
        Rules::Espionage::Get().ResetSpyData(pkUnit);
        pkUnit->EditEspionage().SetOperation(UnitOperationTypes::NO_OPERATION);
        pkUnit->EditEspionage().SetOperationEndTurn(0);

        const auto operation = static_cast<UnitOperationTypes>(GetHash());
        const int nameIndex = Context::Globals::GetPlayer(pkUnit->GetOwner()).GetNameManager().
            GetIndexFromCitizenName(pkUnit->GetName());
        const int level = pkUnit->GetExperience().GetLevel();
        Context::Globals::EditPlayer(pkUnit->GetOwner()).EditEspionage().AddSpyMission(
            nameIndex, operation, pkCity->GetOwner(),
            plotIndex, pkCity->GetID(), Rules::EspionageResultTypes::ESPIONAGE_SUCCESS_UNDETECTED,
            level, -1);
    } else {
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
        pkUnit->EditEspionage().SetOperation(UnitOperationTypes::NO_OPERATION);
        pkUnit->EditEspionage().SetOperationEndTurn(0);
    }
}

// Linux XP2 RVA 0x2dae370
bool SpyCounterspy::TurnStartCheck(Unit::Instance * pkUnit) {
    if (!pkUnit->GetEspionage().GetOperationEndTurn() >
        Context::Globals::GetGame()->GetCurrentGameTurn()) {
        ResolveOperation(pkUnit);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2dae3f0
bool SpyCounterspy::IsValidTeleportDestination(const Unit::Instance * pkUnit,
        const PlotCoord kDestination) const {
    if (!pkUnit || !kDestination.IsValid()) return false;
    const auto * pkDistrict = City::CManager::GetDistrictAt(kDestination);
    if (!pkDistrict) return false;
    if (pkDistrict->GetCityID() != pkUnit->GetPlot()->GetCityAttributes().GetOwningCity().GetID())
        return false;
    if (pkDistrict->GetPlot()->GetCityAttributes().GetWonderType() != static_cast<BuildingTypes>(-1))
        return false;
    const auto * definition = Definitions::GetDistrictDefinitions().At(
        static_cast<uint>(pkDistrict->GetType()));
    if (!definition->IsInternalOnly()) {
        const auto result = Placement::IsValidLocation(pkUnit, kDestination, 1, nullptr, 0x7fffffff, {});
        if (result == 1) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2dae3c0
int SpyCounterspy::GetTimeToComplete(Unit::Instance * pkUnit) const {
    return Rules::Espionage::Get().GetTimeToComplete(static_cast<UnitOperationTypes>(GetHash()), pkUnit);
}

// Linux XP2 RVA 0x2dae510
bool SpyCounterspy::Deactivate(Unit::Instance * pkUnit, const Node & kNode) {
    Rules::Espionage::Get().JumpToCityCenter(pkUnit, UnitOperationTypes::NO_OPERATION);
    Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
    Rules::Espionage::Get().ResetSpyData(pkUnit);
    return BaseHandler::Deactivate(pkUnit, kNode);
}

} // namespace GameCore::Unit::Operations
