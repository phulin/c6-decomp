#pragma once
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
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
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
