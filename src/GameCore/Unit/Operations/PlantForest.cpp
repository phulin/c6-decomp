#include "GameCore/Unit/Operations/PlantForest.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/CInstance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da6220
void PlantForest::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2da6250
PlantForest * PlantForest::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_PlantForest.cpp",
        35, 51, 0) PlantForest();
}

// Linux XP2 RVA 0x2da6290
UnitOperationTypes PlantForest::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da62c0
PlantForest::PlantForest() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2da6650
Request PlantForest::MakeRequest() {
    return Request(GetOperationType());
}

// Linux XP2 RVA 0x2da62f0
bool PlantForest::CanStart(const Unit::Instance * pkUnit, const Operation &, const Map::Plot::Instance * pkPlot,
    bool bIsExclusionTest, ResultsType * pkResults) const {
    if (pkUnit->GetBuildCharges() <= 0 || pkUnit->IsGreatPerson() || !pkUnit->CanMove()) return false;
    if (pkPlot->GetCityAttributes().GetDistrictType() != static_cast<DistrictTypes>(-1)) return false;

    const PlayerTypes owner = pkUnit->GetOwner();
    if (owner != static_cast<PlayerTypes>(-1) && Context::Globals::GetPlayer(pkUnit->GetOwner()).GetResources().GetVisibleResource(
            pkPlot->GetResourceType()) != static_cast<ResourceTypes>(-1)) return false;
    if (pkPlot->GetImprovementType() != static_cast<ImprovementTypes>(-1)) return false;
    if (pkPlot->GetFeatureType() != static_cast<FeatureTypes>(-1)) return false;
    if (pkUnit->GetFormationClass() != FormationClassTypes::FORMATION_CLASS_CIVILIAN) return false;

    const auto * feature = Definitions::GetFeatureDefinitions().Find(Utilities::MakeHash("FEATURE_FOREST"));
    if (feature == nullptr) return false;
    return Context::Globals::GetMap()->GetTerrainBuilder().CanUnitAddFeature(
        static_cast<FeatureTypes>(feature->GetCollectionIndex()), pkPlot, pkUnit, bIsExclusionTest, pkResults);
}

// Linux XP2 RVA 0x2da6420
void PlantForest::Start(Unit::Instance * pkUnit, const Node &, StartData & kCallerData) {
    if (Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        Reporting::Event::Send(Reporting::Event::Type(0xb6b48d9cu), pkUnit->GetX(), pkUnit->GetY());
    }

    Player::Instance & player = Context::Globals::GetPlayer(pkUnit->GetOwner());
    const bool visible = Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation());
    Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(), 0);
    if (visible) {
        Reporting::Event::Send(Reporting::Event::Type(0x981a9186u, 0xeebd0d4cu), pkUnit->GetComponentID());
    }

    Context::Globals::EditMap()->EditPlot(pkUnit->GetLocation())->SetFeatureHasBeenAdded(true);
    Reporting::Event::Send(Reporting::Event::Type(0x878cd252u), pkUnit->GetLocation(), 0);

    Map::Terrain::Builder & terrainBuilder = Context::Globals::EditMap()->GetTerrainBuilder();
    const auto * feature = Definitions::GetFeatureDefinitions().Find(Utilities::MakeHash("FEATURE_FOREST"));
    const auto featureType = static_cast<FeatureTypes>(feature->GetCollectionIndex());
    terrainBuilder.SetFeatureType(Context::Globals::EditMap()->EditPlot(pkUnit->GetLocation()), featureType,
        static_cast<DirectionTypes>(-1));

    pkUnit->ChangeBuildCharges(-1);
    if (pkUnit->GetBuildCharges() > 0) {
        pkUnit->FinishMoves();
    } else {
        Reporting::Event::Send(Reporting::Event::Type(0xc1300ee7u), pkUnit->GetComponentID(), 0);
        player.EditUnits().DelayedDestroy(pkUnit);
    }
    kCallerData.bAction = true;
}

} // namespace GameCore::Unit::Operations
