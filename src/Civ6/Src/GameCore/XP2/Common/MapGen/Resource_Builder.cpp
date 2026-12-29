#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_ValidFeature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureRemovalTech.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/VisibilityUpdates.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditReligion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditTreasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditEspionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Alive.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/FormationsAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/BoostSupportAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ErasAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/EspionageAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourcesAccess.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.parts/Value.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_ValidFeature.parts/Resource_ValidFeature.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Boundaries.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.inl"

#include <cstring>

namespace GameCore::Map::Resource {

// Linux XP2 RVA 0x2d0bf00
bool Builder::SetResourceType(GameCore::Map::Plot::Instance * pkPlot,
                              GameCore::ResourceTypes eNewType, int iAmount) {
    const GameCore::ResourceTypes eCurrentResource = pkPlot->GetResourceType();
    if (eCurrentResource != eNewType) {
        auto & kVisManager = Context::Globals::EditMap()->GetPlayerVisibility();
        if (eCurrentResource != static_cast<GameCore::ResourceTypes>(-1)) {
            if (pkPlot->GetArea())
                pkPlot->GetArea()->ChangeResourceCount(eCurrentResource, -1);
            Context::Globals::EditMap()->ChangeResourceCount(eCurrentResource, -1);
            if (!pkPlot->IsWater())
                Context::Globals::EditMap()->ChangeLandResourceCount(eCurrentResource, -1);
        }

        if (eNewType == static_cast<GameCore::ResourceTypes>(-1) &&
            !kVisManager.AreVisibilityUpdateMessagesDisabled() &&
            kVisManager.GetRevealedResourceType(Context::Globals::GetLocalObserver(),
                                                 pkPlot->GetIndex()) !=
                static_cast<GameCore::ResourceTypes>(-1)) {
            Reporting::Event::Send(0x9aea8529,
                                   pkPlot->GetLocation(), 0);
            pkPlot->m_kVariants.m_eResourceType =
                static_cast<GameCore::Map::Plot::PackedResourceType>(eNewType);
            pkPlot->SetResourceCount(iAmount);
            Reporting::Event::Send(
                0x265857f7,
                Reporting::Value(0x8c468e3c, pkPlot->GetLocation()),
                Reporting::Value(0x74c62f28, static_cast<int>(eCurrentResource)));
        }

        pkPlot->m_kVariants.m_eResourceType =
            static_cast<GameCore::Map::Plot::PackedResourceType>(eNewType);
        pkPlot->SetResourceCount(iAmount);

        if (static_cast<GameCore::ResourceTypes>(-1) != eNewType) {
            if (pkPlot->GetArea())
                pkPlot->GetArea()->ChangeResourceCount(eNewType, 1);
            Context::Globals::EditMap()->ChangeResourceCount(eNewType, 1);
            if (!pkPlot->IsWater())
                Context::Globals::EditMap()->ChangeLandResourceCount(eNewType, 1);
        } else {
            GameCore::Game::Instance * pGame = Context::Globals::GetGame();
            GameCore::Message::Signal<void (GameCore::Map::Plot::Instance *,
                                            GameCore::ResourceTypes),
                                      GameCore::Message::SignalBase::CollectorDefault<void> > &
                resourceHarvested = pGame->GetSignals().OnResourceHarvested;
            resourceHarvested.Dispatch(pkPlot, eCurrentResource);
        }

        for (GameCore::PlayerTypes ePlayer :
             GameCore::Player::Manager::GetInstance().GetAliveIDs())
            UpdateRevealedAt(pkPlot, ePlayer);
        UpdateRevealedAt(pkPlot, GameCore::PlayerTypes::OBSERVER_ID);

        if (eNewType != static_cast<GameCore::ResourceTypes>(-1) &&
            !kVisManager.AreVisibilityUpdateMessagesDisabled()) {
            Reporting::Event::Send(0x8c087865,
                                   pkPlot->GetLocation());
        }

        kVisManager.RefreshVisibility(
            Context::Globals::GetLocalObserver(), pkPlot->GetIndex(),
            kVisManager.GetVisibility(Context::Globals::GetLocalObserver())
                .GetRevealedState(pkPlot->GetIndex()),
            GameCore::Map::Player::Visibility::VISIBILITY_MASK_RESOURCES);
        return true;
    }
    return SetResourceCount(pkPlot, iAmount);
}

// Linux XP2 RVA 0x2d0c230
bool Builder::UpdateRevealedAt(const GameCore::Map::Plot::Instance * pkPlot,
                               GameCore::PlayerTypes eForPlayer) {
    if (eForPlayer == static_cast<GameCore::PlayerTypes>(-1))
        return false;

    auto & kVisManager = Context::Globals::EditPlayerVisibility();
    if (eForPlayer != GameCore::PlayerTypes::OBSERVER_ID &&
        !GameCore::Player::Manager::GetInstance().IsAlive(eForPlayer))
        return false;

    const GameCore::Map::Player::Visibility::Instance & kPlayerVisibility =
        Context::Globals::GetPlayerVisibility(eForPlayer);
    const GameCore::RevealedState eVisState =
        kPlayerVisibility.GetRevealedState(pkPlot->GetIndex());
    if (eVisState == GameCore::RevealedState::NOT_REVEALED)
        return false;

    bool bChanged;
    if (eForPlayer == GameCore::PlayerTypes::OBSERVER_ID) {
        bChanged = kVisManager.SetRevealedResourceType(
            eForPlayer, pkPlot->GetIndex(), pkPlot->GetResourceType());
    } else {
        GameCore::Player::Instance & kPlayer = Context::Globals::GetPlayer(eForPlayer);
        bChanged = kVisManager.SetRevealedResourceType(
            eForPlayer, pkPlot->GetIndex(),
            kPlayer.GetResources().GetVisibleResource(pkPlot->GetResourceType()));
        GameCore::Game::Instance * pGame = Context::Globals::GetGame();
        pGame->GetSignals().OnTileResourceVisibilityChanged.Dispatch(
            &kPlayer, pkPlot->GetResourceType());
    }

    if (Context::Globals::GetLocalObserver() != eForPlayer ||
        kVisManager.AreVisibilityUpdateMessagesDisabled() || !bChanged)
        return false;

    if (pkPlot->GetResourceType() != static_cast<GameCore::ResourceTypes>(-1)) {
        Reporting::Event::Send(0x195088c7,
                               pkPlot->GetLocation());
        Reporting::Event::Send(
            0x9aea8529, pkPlot->GetLocation(),
            static_cast<int>(eVisState));
    } else {
        Reporting::Event::Send(
            0x265857f7,
            Reporting::Value(0x8c468e3c, pkPlot->GetLocation()),
            Reporting::Value(0x74c62f28, -1));
    }
    return true;
}

// Linux XP2 RVA 0x2d0c470
bool Builder::SetResourceCount(GameCore::Map::Plot::Instance * pkPlot,
                               int iAmount) {
    if (pkPlot->GetResourceType() == static_cast<GameCore::ResourceTypes>(-1))
        iAmount = 0;
    if (pkPlot->GetResourceCount() != iAmount) {
        pkPlot->SetResourceCount(iAmount);
        if (Context::Globals::GetMap()->GetPlayerVisibility()
                .AreVisibilityUpdateMessagesDisabled())
            return true;

        Reporting::Event::Send(0x8c087865,
                               pkPlot->GetLocation());
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d0c500
void Builder::ChangeResourceCount(GameCore::Map::Plot::Instance * pkPlot,
                                  int iChange) {
    SetResourceCount(pkPlot, pkPlot->GetResourceCount() + iChange);
}

// Linux XP2 RVA 0x2d0c530
bool Builder::CanHaveResource(const GameCore::Map::Plot::Instance * pkPlot,
                              GameCore::ResourceTypes eResource,
                              bool bIgnoreExistingResource) const {
    if (eResource == static_cast<GameCore::ResourceTypes>(-1))
        return true;
    if (pkPlot->GetResourceType() != static_cast<GameCore::ResourceTypes>(-1) &&
        !bIgnoreExistingResource)
        return false;
    if (pkPlot->IsCity())
        return false;
    if (pkPlot->IsStartingPlot())
        return false;

    const GameCore::Definition::Resource * pkResource =
        GameCore::Definitions::GetResourceDefinitions().At(
            static_cast<uint>(eResource));
    if (!pkResource)
        return false;
    if (pkResource->IsNoRiver() && pkPlot->IsRiver())
        return false;
    if (!pkResource->IsLakeEligible() && pkPlot->IsLake())
        return false;
    if (pkResource->IsRequiresRiver() && !pkPlot->IsRiver())
        return false;
    if (pkResource->IsAdjacentToLand() && !pkPlot->IsAdjacentToLand())
        return false;

    const GameCore::Map::IInstance * pkMap = Context::Globals::GetMap();
    const GameCore::PlotCoord kLocation = pkPlot->GetLocation();
    const GameCore::Definition::FeatureCollection & kFeatureDefs =
        GameCore::Definitions::GetFeatureDefinitions();
    for (int iI = 0; iI < 6; ++iI) {
        const GameCore::Map::Plot::Instance * pAdjacentPlot =
            pkMap->GetAdjacentPlot(kLocation,
                                   static_cast<GameCore::DirectionTypes>(iI));
        if (!pAdjacentPlot)
            continue;

        const GameCore::FeatureTypes eAdjacentFeatureType =
            pAdjacentPlot->GetFeatureType();
        if (eAdjacentFeatureType == static_cast<GameCore::FeatureTypes>(-1))
            continue;
        const GameCore::Definition::Feature * const kFeatureDefinitions =
            kFeatureDefs.At(static_cast<uint>(eAdjacentFeatureType));
        if (kFeatureDefinitions->IsNoResource())
            return false;
    }

    const GameCore::FeatureTypes eFeatureType = pkPlot->GetFeatureType();
    if (eFeatureType != static_cast<GameCore::FeatureTypes>(-1)) {
        const uint eFeatureTypeHash =
            GameCore::Types::GetHash(pkPlot->GetFeatureType());
        const GameCore::Definition::Resource_ValidFeatureCollection & kValidFeatures =
            GameCore::Definitions::GetResource_ValidFeatureDefinitions();
        auto it = kValidFeatures.begin();
        while (it != kValidFeatures.end()) {
            if (!std::strcmp((*it)->GetResourceType(),
                             pkResource->GetResourceType()) &&
                eFeatureTypeHash ==
                    GameCore::Utilities::MakeHash((*it)->GetFeatureType()))
                return true;
            ++it;
        }
        return false;
    }

    const GameCore::TerrainTypes eTerrainType = pkPlot->GetTerrainType();
    const GameCore::Definition::Terrain * const pkTerrainDefinition =
        GameCore::Definitions::GetTerrainDefinitions().At(
            static_cast<uint>(eTerrainType));
    return pkResource->GetValidTerrains().Contains(pkTerrainDefinition);
}

// Linux XP2 RVA 0x2d0c860
bool Builder::RestoreVisualState() {
    const GameCore::Map::IInstance * pkMap = Context::Globals::GetMap();
    for (int iI = 0; iI < pkMap->GetPlotCount(); ++iI)
        RestoreVisualState(pkMap->GetPlotUnchecked(iI));
    return true;
}

// Linux XP2 RVA 0x2d0c9c0
bool Builder::RestoreVisibility() {
    const GameCore::Map::IInstance * pkMap = Context::Globals::GetMap();
    for (int iI = 0; iI < pkMap->GetPlotCount(); ++iI)
        RestoreVisibility(pkMap->GetPlotUnchecked(iI));
    return true;
}

// Linux XP2 RVA 0x2d0ca10
bool Builder::SwapVisibility(GameCore::PlayerTypes ePrevPlayer) {
    if (ePrevPlayer == static_cast<GameCore::PlayerTypes>(-1))
        return RestoreVisibility();

    const GameCore::Map::Instance & kMap = GameCore::Map::GetInstance();
    const GameCore::Map::Player::Visibility::Manager & kPlayerVisManager =
        kMap.GetPlayerVisibility();
    const GameCore::PlayerTypes ePlayer = Context::Globals::GetLocalObserver();
    if (ePlayer == ePrevPlayer)
        return true;

    const GameCore::Map::Player::Visibility::Instance & kPlayerVis =
        Context::Globals::GetPlayerVisibility(ePlayer);
    const GameCore::Map::Player::Visibility::Instance & kPrevPlayerVis =
        Context::Globals::GetPlayerVisibility(ePrevPlayer);

    for (int iI = 0; iI < kMap.GetPlotCount(); ++iI) {
        const GameCore::Map::Plot::Instance * pkPlot = kMap.GetPlotUnchecked(iI);
        const GameCore::ResourceTypes eResource =
            kPlayerVisManager.GetRevealedResourceType(ePlayer, iI);
        const GameCore::ResourceTypes ePrevResource =
            kPlayerVisManager.GetRevealedResourceType(ePrevPlayer, iI);
        if (eResource == static_cast<GameCore::ResourceTypes>(-1) &&
            ePrevResource == static_cast<GameCore::ResourceTypes>(-1))
            continue;

        const GameCore::RevealedState ePrevRevealedState =
            kPrevPlayerVis.GetRevealedState(iI);
        const GameCore::RevealedState eRevealedState =
            kPlayerVis.GetRevealedState(iI);
        if (eResource != ePrevResource ||
            ePrevRevealedState != eRevealedState) {
            Reporting::Event::Send(0x9aea8529,
                                   pkPlot->GetLocation(),
                                   static_cast<int>(eRevealedState));
        }
    }
    return true;
}

} // namespace GameCore::Map::Resource
