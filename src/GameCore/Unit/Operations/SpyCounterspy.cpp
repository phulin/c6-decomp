#include "GameCore/Unit/Operations/SpyCounterspy.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.inl"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Definitions/GetUnitOperationDefinitions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/NameManager.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/EspionageResultTypes.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/ProcessingData.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "Platform/Memory.hpp"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "Types/Vector.hpp"
#include "Types/Vector.inl"
#include "au/GameCore/Unit/Operations/SpyCounterspy.cpp.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2dadb30
void SpyCounterspy::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dadb60
SpyCounterspy * SpyCounterspy::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyCounterspy.cpp",
        36, 51, 0) SpyCounterspy();
}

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
    auto & diplomacy = Context::Globals::EditPlayer(pkUnit->GetOwner()).EditDiplomacy();
    diplomacy.RecheckVisibilityOn(pkUnit->GetPlot()->GetOwner());
    kCallerData.bAction = true;
    Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()),
                           pkUnit->GetComponentID(), 0);
}

// Linux XP2 RVA 0x2dae0e0
SharedParameters::InstanceRef SpyCounterspy::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyCounterspy.cpp",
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
    if (pkUnit->GetEspionage().GetOperationEndTurn() >
        Context::Globals::GetGame()->GetCurrentGameTurn()) return false;
    ResolveOperation(pkUnit);
    return true;
}

// Linux XP2 RVA 0x2dae3f0
bool SpyCounterspy::IsValidTeleportDestination(const Unit::Instance * pkUnit,
        const PlotCoord kDestination) const {
    if (!pkUnit) return false;
    if (!kDestination.IsValid()) return false;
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

// Linux XP2 RVA 0x2dae5c0
SpyCounterspy::ClassParameters * SpyCounterspy::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2dae5d0
const SpyCounterspy::ClassParameters * SpyCounterspy::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

} // namespace GameCore::Unit::Operations
