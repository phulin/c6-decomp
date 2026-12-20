#pragma once

#include "Serialization/PlayerStream.hpp"

namespace Simulation::Initialization {

// The AI portion of Player::Instance::InitializePostLoad, before sight and city updates.
void InitializePlayerAIPostLoad(GameCore::Player::Instance& player);

// Borrow the catalog for the session. Resolve each player's owners only after
// the manager has allocated and initialized that player's current slot.
struct PlayerManagerStream {
    const PlayerStream& codec;
    PlayerStream::Definitions minor_bonuses{}, resolutions{};
    // A standalone Initializer has no registered components.
    std::function<GameCore::Player::Bonuses&(GameCore::Player::Instance&)> standalone_bonuses{};
    std::function<void(const GameCore::Player::Instance&, PlayerRecords&)> bind{};
    PlayerStream::Reader read{};
    PlayerStream::Writer write{};
    // A complete v47 participant uses the same definition context for all AI records.
    const GameCore::AI::ValueManager* participant_definitions = nullptr;

    FAutoArchive* CreateCity(const Initializer&, FAutoArchiveHeader&, Serialization::IStream&) const;
    std::ostream& Write(std::ostream&, const Initializer&) const;
    std::istream& Read(std::istream&, Initializer&) const;
};

} // namespace Simulation::Initialization
