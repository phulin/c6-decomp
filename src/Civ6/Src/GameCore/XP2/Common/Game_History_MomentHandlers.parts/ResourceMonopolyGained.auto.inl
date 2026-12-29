#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/ResourceMonopolyGained.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace GameCore::Game::History {
inline ResourceMonopolyGained::~ResourceMonopolyGained() = default;
}
namespace GameCore::Game::History {
inline bool ResourceMonopolyGained::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnResourceMonopolyGained,
               Message::Slot(this, &ResourceMonopolyGained::OnSignal));
    }
    return true;
}
}
namespace GameCore::Game::History {
inline void ResourceMonopolyGained::OnSignal(PlayerTypes ePlayer, ResourceTypes eResource) {
    if (ePlayer == PlayerTypes::NO_PLAYER || eResource == ResourceTypes::NO_RESOURCE)
        return;

    MomentTypes moment_type = MomentTypes::MOMENT_FIRST_LUXURY_RESOURCE_MONOPOLY_IN_WORLD;
    if (HasMoment(moment_type, PlayerTypes::NO_PLAYER)) {
        if (HasMoment(moment_type, ePlayer) ||
            HasMoment(MomentTypes::MOMENT_FIRST_LUXURY_RESOURCE_MONOPOLY, ePlayer))
            return;
        moment_type = MomentTypes::MOMENT_FIRST_LUXURY_RESOURCE_MONOPOLY;
    }

    Moment moment(moment_type, ePlayer, PlotCoord());
    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_RESOURCE, static_cast<int>(eResource));
    HandleMoment(moment);
}
}
