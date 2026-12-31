#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_PlantForest.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da6220
void PlantForest::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2da62f0
bool PlantForest::CanStart(const Unit::Instance * pkUnit, const Operation &, const Map::Plot::Instance * pkPlot,
    bool bIsExclusionTest, ResultsType * pkResults) const {
    if (pkUnit->GetBuildCharges() <= 0) {
        return false;
    }
    if (pkUnit->IsGreatPerson()) {
        return false;
    }
    if (!pkUnit->CanMove()) {
        return false;
    }
    if (pkPlot->GetCityAttributes().GetDistrictType() != static_cast<DistrictTypes>(-1)) {
        return false;
    }
    if (pkUnit->GetOwner() != static_cast<PlayerTypes>(-1)) {
        auto & kPlayer = Context::Globals::GetPlayer(pkUnit->GetOwner());
        const auto & kPlayerResources = kPlayer.GetResources();
        const ResourceTypes eResource = kPlayerResources.GetVisibleResource(pkPlot->GetResourceType());
        if (eResource != static_cast<ResourceTypes>(-1)) {
            return false;
        }
    }
    if (pkPlot->GetImprovementType() != static_cast<ImprovementTypes>(-1)) {
        return false;
    }
    if (pkPlot->GetFeatureType() != static_cast<FeatureTypes>(-1)) {
        return false;
    }
    if (pkUnit->GetFormationClass() != FormationClassTypes::FORMATION_CLASS_CIVILIAN) {
        return false;
    }
    const auto * const & featureDef = Definitions::GetFeatureDefinitions().Find(Utilities::MakeHash("FEATURE_FOREST"));
    if (featureDef == nullptr) {
        return false;
    }
    const auto & kBuilder = Context::Globals::GetMap()->GetTerrainBuilder();
    return kBuilder.CanUnitAddFeature(static_cast<FeatureTypes>(featureDef->GetCollectionIndex()), pkPlot, pkUnit, bIsExclusionTest, pkResults);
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
    if (pkUnit->GetBuildCharges() <= 0) {
        Reporting::Event::Send(0xc1300ee7u, pkUnit->GetComponentID(), 0);
        player.EditUnits().DelayedDestroy(pkUnit);
    } else {
        pkUnit->FinishMoves();
    }
    kCallerData.bAction = true;
}

// Linux XP2 RVA 0x2da6250
PlantForest * PlantForest::Create() {
    return new (Platform::GetMemBlockType(),
        C6_GAME_FILE(R"(Shared\Base\UnitOperations\Unit_Operations_PlantForest.cpp)", "Shared/Base/UnitOperations/Unit_Operations_PlantForest.cpp"),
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

} // namespace GameCore::Unit::Operations
