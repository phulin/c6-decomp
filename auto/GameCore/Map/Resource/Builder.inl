#pragma once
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
namespace GameCore::Map::Resource {
inline bool Builder::RestoreVisualState(const GameCore::Map::Plot::Instance * pkPlot) {
    auto & kVisManager = Context::Globals::EditPlayerVisibility();
    if (pkPlot->GetResourceType() != static_cast<GameCore::ResourceTypes>(-1))
        kVisManager.SetRevealedResourceType(GameCore::PlayerTypes::OBSERVER_ID, pkPlot->GetIndex(), pkPlot->GetResourceType());

    if (!kVisManager.AreVisibilityUpdateMessagesDisabled()) {
        const GameCore::PlayerTypes eLocalObserver = Context::Globals::GetLocalObserver();
        if (kVisManager.GetRevealedResourceType(eLocalObserver, pkPlot->GetIndex()) !=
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
}
namespace GameCore::Map::Resource {
inline bool Builder::RestoreVisibility(const GameCore::Map::Plot::Instance * pkPlot) {
    const GameCore::Map::Player::Visibility::Manager & kVisManager =
        Context::Globals::GetPlayerVisibility();
    if (kVisManager.AreVisibilityUpdateMessagesDisabled() ||
        pkPlot->GetResourceType() == static_cast<GameCore::ResourceTypes>(-1))
        return true;

    const GameCore::PlayerTypes eLocalObserver = Context::Globals::GetLocalObserver();
    if (kVisManager.GetRevealedResourceType(eLocalObserver, pkPlot->GetIndex()) !=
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
}
