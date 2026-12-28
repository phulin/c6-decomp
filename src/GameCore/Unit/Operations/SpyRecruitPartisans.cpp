#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "GameCore/Unit/Operations/SpyRecruitPartisans.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/ProcessingData.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/UnitOperation.inl"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Definitions/GetUnitOperationDefinitions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Platform/Memory.hpp"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "Types/Vector.hpp"
#include "Types/Vector.inl"
#include "au/GameCore/Unit/Operations/SpyRecruitPartisans.cpp.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db1c40
void SpyRecruitPartisans::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2db1c70
SpyRecruitPartisans * SpyRecruitPartisans::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyRecruitPartisans.cpp",
        35, 51, 0) SpyRecruitPartisans();
}

// Linux XP2 RVA 0x2db1ce0
UnitOperationTypes SpyRecruitPartisans::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2db1d10
SpyRecruitPartisans::SpyRecruitPartisans() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2db1d40
bool SpyRecruitPartisans::CanStart(const Unit::Instance * pkUnit, const Operation &,
        const Map::Plot::Instance * pkPlot, bool, ResultsType * pkResults) const {
    if (pkUnit) {
        const auto * pkUnitDefinition = Definitions::GetUnitDefinitions().At(
            static_cast<uint>(pkUnit->GetType()));
        if (pkUnitDefinition && !pkUnitDefinition->IsSpy()) return false;
        if (!pkUnit->GetLocation().IsValid()) return false;
        if (pkPlot->GetOwner() == pkUnit->GetOwner()) return false;
        if (!pkPlot->IsCity()) return false;
        if (Context::Globals::GetPlayer(pkPlot->GetOwner()).GetDiplomacy().HasAllied(
                pkUnit->GetOwner())) return false;
        if (!pkPlot->GetLocation().IsValid()) return false;

        const auto * pkCity = City::CManager::GetCity(pkPlot->GetCityAttributes().GetOwningCity());
        const auto * pkOperationDefinition = Definitions::GetUnitOperationDefinitions().Find(GetHash());
        if (!pkOperationDefinition) return false;
        const auto * pkTargetDistrict = pkOperationDefinition->GetTargetDistrictReference();
        if (!pkTargetDistrict) return false;
        const auto districtType = static_cast<DistrictTypes>(pkTargetDistrict->GetCollectionIndex());
        if (!HasDistrictsToRecruit(pkCity)) return false;

        if (pkResults) {
            using DestinationFixedArray = ::Types::Vector<unsigned int,
                ::Types::LinearAlloc::DefaultInline<unsigned int, 128, 51, 0>>;
            DestinationFixedArray plotIndices;
            const auto * pkDistrict = pkCity->GetDistricts().GetDistrict(districtType, true);
            plotIndices.push_back(pkDistrict->GetPlot()->GetIndex());
            pkResults->SetVariant(0x7341ab55u, plotIndices.begin(), plotIndices.size());
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2db1f60
void SpyRecruitPartisans::Start(Unit::Instance *pkUnit, const Node &kNode, StartData &kCallerData) {
    const auto &definitions = Definitions::GetUnitOperationDefinitions();
    const auto operation = static_cast<UnitOperationTypes>(GetHash());
    const auto *definition = definitions.Find(GetHash());
    const auto *district = definition->GetTargetDistrictReference();
    const int turns = Rules::Espionage::Get().GetTimeToComplete(operation, pkUnit);
    pkUnit->EditEspionage().SetOperation(operation);
    pkUnit->EditEspionage().SetOperationEndTurn(Context::Globals::GetGame()->GetCurrentGameTurn() + turns);
    Rules::Espionage::Get().JumpToDistrict(pkUnit, static_cast<DistrictTypes>(district->GetCollectionIndex()));
    pkUnit->FinishMoves();
    Context::Globals::EditPlayer(pkUnit->GetOwner()).EditDiplomacy().RecheckVisibilityOn(pkUnit->GetPlot()->GetOwner());
    kCallerData.bAction = true;
    Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(), 0);
}

// Linux XP2 RVA 0x2db20a0
bool SpyRecruitPartisans::Update(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    pkUnit->FinishMoves();
    kCallerData.bDone = false;
    return false;
}

// Linux XP2 RVA 0x2db20c0
bool SpyRecruitPartisans::CheckComplete(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    kCallerData.bDone = false;
    return true;
}

// Linux XP2 RVA 0x2db20d0
bool SpyRecruitPartisans::TurnStartCheck(Unit::Instance * pkUnit) {
    if (!pkUnit) return false;

    const auto * pkCity = City::CManager::GetCity(
        pkUnit->GetPlot()->GetCityAttributes().GetOwningCity());
    if (pkCity) {
        if (Context::Globals::GetPlayer(pkUnit->GetOwner()).GetDiplomacy().HasAllied(pkCity->GetOwner())) {
            const auto operation = static_cast<UnitOperationTypes>(GetHash());
            Rules::Espionage::Get().AbortMission(operation, pkUnit);
        }
        if (!HasDistrictsToRecruit(pkCity)) {
            const auto operation = static_cast<UnitOperationTypes>(GetHash());
            Rules::Espionage::Get().AbortMission(operation, pkUnit);
        }
        if (pkUnit->GetEspionage().GetOperationEndTurn() > Context::Globals::GetGame()->GetCurrentGameTurn())
            return false;
        ResolveOperation(pkUnit);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2db21e0
int SpyRecruitPartisans::GetTimeToComplete(Unit::Instance * pkUnit) const {
    const auto type = static_cast<UnitOperationTypes>(GetHash());
    return Rules::Espionage::Get().GetTimeToComplete(type, pkUnit);
}

// Linux XP2 RVA 0x2db22f0
void SpyRecruitPartisans::ResolveOperation(Unit::Instance * pkUnit) {}

// Linux XP2 RVA 0x2db2300
void SpyRecruitPartisans::PillageAllBuildingsInTile(Unit::Instance * pkUnit) {
    auto * pkDistrict = City::CManager::EditDistrictAt(pkUnit->GetPlot()->GetLocation());
    if (!pkDistrict) return;

    auto building = pkDistrict->GetFirstPillagableBuilding();
    while (building != static_cast<BuildingTypes>(-1)) {
        pkDistrict->EditCity()->EditBuildings().SetPillaged(building, true, false, PlayerTypes::NO_PLAYER);
        building = pkDistrict->GetFirstPillagableBuilding();
    }
}

// Linux XP2 RVA 0x2db2370
bool SpyRecruitPartisans::HasDistrictsToRecruit(const City::Instance * pkCity) const {
    const auto * pkOperationDefinition = Definitions::GetUnitOperationDefinitions().Find(GetHash());
    if (!pkOperationDefinition) return false;
    const auto * pkTargetDistrict = pkOperationDefinition->GetTargetDistrictReference();
    if (!pkTargetDistrict) return false;
    const auto districtType = static_cast<DistrictTypes>(pkTargetDistrict->GetCollectionIndex());
    if (Rules::Espionage::Get().IsRequiredDistrictContaminated(pkCity, districtType)) return false;
    if (pkCity->GetDistricts().AreAnyPillaged(districtType)) return false;
    return pkCity->GetDistricts().HasDistrict(districtType, true, true);
}

// Linux XP2 RVA 0x2db2410
bool SpyRecruitPartisans::Deactivate(Unit::Instance * pkUnit, const Node & kNode) {
    if (!pkUnit->GetEspionage().IsEscapingSpy()) {
        Rules::Espionage::Get().JumpToCityCenter(pkUnit, UnitOperationTypes::NO_OPERATION);
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
        Rules::Espionage::Get().ResetSpyData(pkUnit);
    }
    return BaseHandler::Deactivate(pkUnit, kNode);
}

// Linux XP2 RVA 0x2db2210
Localization::String SpyRecruitPartisans::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    const Localization::String text = Localization::Lookup("LOC_ESPIONAGE_PARTISAN_REWARD");
    return Rules::Espionage::Get().BuildOperationConfirmationText(static_cast<GameCore::UnitOperationTypes>(GetHash()), pkUnit, text);
}

// Linux XP2 RVA 0x2db22d0
Localization::String SpyRecruitPartisans::GetOperationDetailText(
    GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    return Localization::String("");
}

} // namespace GameCore::Unit::Operations
