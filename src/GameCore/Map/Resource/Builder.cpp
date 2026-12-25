#include "GameCore/Map/Resource/Builder.hpp"

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Resource_ValidFeature.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/Player/Visibility/VisibilityMask.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Value.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Message/Signal.inl"

#include <cstring>

namespace GameCore::Map::Resource {

// Linux XP2 RVA 0x2d0bf00
bool Builder::SetResourceType(GameCore::Map::Plot::Instance * pkPlot,
                              GameCore::ResourceTypes eNewType, int iAmount) {
    const GameCore::ResourceTypes eCurrentResource = pkPlot->GetResourceType();
    if (eNewType == eCurrentResource)
        return SetResourceCount(pkPlot, iAmount);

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
        Reporting::Event::Send(Reporting::Event::Type(0x9aea8529),
                               pkPlot->GetLocation(), 0);
        pkPlot->m_kVariants.m_eResourceType =
            static_cast<GameCore::Map::Plot::PackedResourceType>(eNewType);
        pkPlot->SetResourceCount(iAmount);
        Reporting::Event::Send(
            Reporting::Event::Type(0x265857f7),
            Reporting::Value(0x8c468e3c, pkPlot->GetLocation()),
            Reporting::Value(0x74c62f28, static_cast<int>(eCurrentResource)));
    }

    pkPlot->m_kVariants.m_eResourceType =
        static_cast<GameCore::Map::Plot::PackedResourceType>(eNewType);
    pkPlot->SetResourceCount(iAmount);

    if (eNewType != static_cast<GameCore::ResourceTypes>(-1)) {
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
        Reporting::Event::Send(Reporting::Event::Type(0x8c087865),
                               pkPlot->GetLocation());
    }

    const GameCore::PlayerTypes eLocalObserver = Context::Globals::GetLocalObserver();
    const int iPlotIndex = pkPlot->GetIndex();
    kVisManager.RefreshVisibility(
        eLocalObserver, iPlotIndex,
        kVisManager.GetVisibility(Context::Globals::GetLocalObserver())
            .GetRevealedState(pkPlot->GetIndex()),
        GameCore::Map::Player::Visibility::VISIBILITY_MASK_RESOURCES);
    return true;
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
        Reporting::Event::Send(Reporting::Event::Type(0x195088c7),
                               pkPlot->GetLocation());
        Reporting::Event::Send(
            Reporting::Event::Type(0x9aea8529), pkPlot->GetLocation(),
            static_cast<int>(eVisState));
    } else {
        Reporting::Event::Send(
            Reporting::Event::Type(0x265857f7),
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
    if (pkPlot->GetResourceCount() == iAmount)
        return false;

    pkPlot->SetResourceCount(iAmount);
    if (Context::Globals::GetMap()->GetPlayerVisibility()
            .AreVisibilityUpdateMessagesDisabled())
        return true;

    Reporting::Event::Send(Reporting::Event::Type(0x8c087865),
                           pkPlot->GetLocation());
    return true;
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

// Linux XP2 RVA 0x2d0c760
bool Builder::RestoreVisualState(const GameCore::Map::Plot::Instance * pkPlot) {
    auto & kVisManager = Context::Globals::EditPlayerVisibility();
    if (pkPlot->GetResourceType() != static_cast<GameCore::ResourceTypes>(-1))
        kVisManager.SetRevealedResourceType(GameCore::PlayerTypes::OBSERVER_ID, pkPlot->GetIndex(), pkPlot->GetResourceType());

    if (!kVisManager.AreVisibilityUpdateMessagesDisabled()) {
        const GameCore::PlayerTypes eLocalObserver = Context::Globals::GetLocalObserver();
        if (kVisManager.GetRevealedResourceType(eLocalObserver, pkPlot->GetIndex()) !=
            static_cast<GameCore::ResourceTypes>(-1)) {
            Reporting::Event::Send(Reporting::Event::Type(0x195088c7),
                                   pkPlot->GetLocation());
            Reporting::Event::Send(
                Reporting::Event::Type(0x9aea8529), pkPlot->GetLocation(),
                static_cast<int>(kVisManager.GetVisibility(
                    Context::Globals::GetLocalObserver())
                                     .GetRevealedState(pkPlot->GetIndex())));
        }
    }
    return true;
}

// Linux XP2 RVA 0x2d0c860
bool Builder::RestoreVisualState() {
    const GameCore::Map::IInstance * pkMap = Context::Globals::GetMap();
    for (int iI = 0; iI < pkMap->GetPlotCount(); ++iI)
        RestoreVisualState(pkMap->GetPlotUnchecked(iI));
    return true;
}

// Linux XP2 RVA 0x2d0c8b0
bool Builder::RestoreVisibility(const GameCore::Map::Plot::Instance * pkPlot) {
    const GameCore::Map::Player::Visibility::Manager & kVisManager =
        Context::Globals::GetPlayerVisibility();
    if (kVisManager.AreVisibilityUpdateMessagesDisabled() ||
        pkPlot->GetResourceType() == static_cast<GameCore::ResourceTypes>(-1))
        return true;

    const GameCore::PlayerTypes eLocalObserver = Context::Globals::GetLocalObserver();
    if (kVisManager.GetRevealedResourceType(eLocalObserver, pkPlot->GetIndex()) !=
        static_cast<GameCore::ResourceTypes>(-1)) {
        Reporting::Event::Send(Reporting::Event::Type(0x195088c7),
                               pkPlot->GetLocation());
        Reporting::Event::Send(
            Reporting::Event::Type(0x9aea8529), pkPlot->GetLocation(),
            static_cast<int>(kVisManager.GetVisibility(
                Context::Globals::GetLocalObserver())
                                 .GetRevealedState(pkPlot->GetIndex())));
    } else {
        Reporting::Event::Send(Reporting::Event::Type(0x265857f7),
                               pkPlot->GetLocation());
    }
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
            Reporting::Event::Send(Reporting::Event::Type(0x9aea8529),
                                   pkPlot->GetLocation(),
                                   static_cast<int>(eRevealedState));
        }
    }
    return true;
}

} // namespace GameCore::Map::Resource
