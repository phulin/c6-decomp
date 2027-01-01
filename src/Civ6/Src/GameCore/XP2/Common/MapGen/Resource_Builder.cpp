#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_ValidFeature.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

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

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Shared/Random.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/Types/Types_BlockAllocator.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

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
    if (!pkResource->IsLakeEligible() && pkPlot->IsLake() == true)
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
    if (!pkResource->GetValidTerrains().Contains(pkTerrainDefinition)) return false;
    return true;
}

// Linux XP2 RVA 0x2d0c230
bool Builder::UpdateRevealedAt(const GameCore::Map::Plot::Instance * pkPlot,
                               GameCore::PlayerTypes eForPlayer) {
    if (eForPlayer != static_cast<GameCore::PlayerTypes>(-1)) {

        auto & kVisManager = Context::Globals::EditPlayerVisibility();
        if (!(eForPlayer != GameCore::PlayerTypes::OBSERVER_ID && !GameCore::Player::Manager::GetInstance().IsAlive(eForPlayer))) {

            const GameCore::RevealedState eVisState =
                Context::Globals::GetPlayerVisibility(eForPlayer).GetRevealedState(pkPlot->GetIndex());
            if (eVisState != GameCore::RevealedState::NOT_REVEALED) {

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

                if (!(Context::Globals::GetLocalObserver() != eForPlayer || kVisManager.AreVisibilityUpdateMessagesDisabled() || !bChanged)) {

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
            }
        }
    }
    return false;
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
    if (ePlayer != ePrevPlayer) {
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
            if (eResource != static_cast<GameCore::ResourceTypes>(-1) || ePrevResource != static_cast<GameCore::ResourceTypes>(-1)) {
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
        }
    }
    return true;
}

bool Builder::RestoreVisualState(const GameCore::Map::Plot::Instance * pkPlot) {
    auto & kVisManager = Context::Globals::EditPlayerVisibility();
    if (pkPlot->GetResourceType() != static_cast<GameCore::ResourceTypes>(-1))
        kVisManager.SetRevealedResourceType(GameCore::PlayerTypes::OBSERVER_ID, pkPlot->GetIndex(), pkPlot->GetResourceType());

    if (!kVisManager.AreVisibilityUpdateMessagesDisabled()) {
        if (kVisManager.GetRevealedResourceType(Context::Globals::GetLocalObserver(), pkPlot->GetIndex()) !=
            static_cast<GameCore::ResourceTypes>(-1)) {
            Reporting::Event::Send(0x195088c7,
                                   pkPlot->GetLocation());
            Reporting::Event::Send(
                0x9aea8529, pkPlot->GetLocation(),
                static_cast<int>(kVisManager.GetVisibility(
                    Context::Globals::GetLocalObserver())
                                     .GetRevealedState(pkPlot->GetIndex())));
        }
    }
    return true;
}

bool Builder::RestoreVisibility(const GameCore::Map::Plot::Instance * pkPlot) {
    const GameCore::Map::Player::Visibility::Manager & kVisManager =
        Context::Globals::GetPlayerVisibility();
    if (kVisManager.AreVisibilityUpdateMessagesDisabled() ||
        pkPlot->GetResourceType() == static_cast<GameCore::ResourceTypes>(-1))
        return true;

    if (kVisManager.GetRevealedResourceType(Context::Globals::GetLocalObserver(), pkPlot->GetIndex()) !=
        static_cast<GameCore::ResourceTypes>(-1)) {
        Reporting::Event::Send(0x195088c7,
                               pkPlot->GetLocation());
        Reporting::Event::Send(
            0x9aea8529, pkPlot->GetLocation(),
            static_cast<int>(kVisManager.GetVisibility(
                Context::Globals::GetLocalObserver())
                                 .GetRevealedState(pkPlot->GetIndex())));
    } else {
        Reporting::Event::Send(0x265857f7,
                               pkPlot->GetLocation());
    }
    return true;
}

} // namespace GameCore::Map::Resource
