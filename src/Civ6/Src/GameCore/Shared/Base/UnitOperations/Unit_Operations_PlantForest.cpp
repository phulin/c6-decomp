#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_PlantForest.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/PlantForest.cpp.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da6220
void PlantForest::Register() {
    Manager::Edit().Register(Create());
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
        Reporting::Event::Send(0xb6b48d9cu, pkUnit->GetX(), pkUnit->GetY());
    }

    Player::Instance & player = Context::Globals::GetPlayer(pkUnit->GetOwner());
    const bool visible = Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation());
    Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(), 0);
    if (visible) {
        Reporting::Event::Send(Reporting::Event::Type(0x981a9186u, 0xeebd0d4cu), pkUnit->GetComponentID());
    }

    Context::Globals::EditMap()->EditPlot(pkUnit->GetLocation())->SetFeatureHasBeenAdded(true);
    Reporting::Event::Send(0x878cd252u, pkUnit->GetLocation(), 0);

    Map::Terrain::Builder & terrainBuilder = Context::Globals::EditMap()->GetTerrainBuilder();
    const auto * feature = Definitions::GetFeatureDefinitions().Find(Utilities::MakeHash("FEATURE_FOREST"));
    const auto featureType = static_cast<FeatureTypes>(feature->GetCollectionIndex());
    terrainBuilder.SetFeatureType(Context::Globals::EditMap()->EditPlot(pkUnit->GetLocation()), featureType,
        static_cast<DirectionTypes>(-1));

    pkUnit->ChangeBuildCharges(-1);
    if (pkUnit->GetBuildCharges() > 0) {
        pkUnit->FinishMoves();
    } else {
        Reporting::Event::Send(0xc1300ee7u, pkUnit->GetComponentID(), 0);
        player.EditUnits().DelayedDestroy(pkUnit);
    }
    kCallerData.bAction = true;
}

} // namespace GameCore::Unit::Operations
