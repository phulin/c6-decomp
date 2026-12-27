#include "GameCore/Game/History/ResourceMonopolyGained.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"
#include "au/GameCore/Game/History/ResourceMonopolyGained.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e3890
bool ResourceMonopolyGained::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnResourceMonopolyGained,
               Message::Slot(this, &ResourceMonopolyGained::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e3900
void ResourceMonopolyGained::OnSignal(PlayerTypes ePlayer, ResourceTypes eResource) {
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

} // namespace GameCore::Game::History

#include "GameCore/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::ResourceMonopolyGained> autoregResourceMonopolyGained;
}
