#pragma once

#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "Serialization/MessageStream.hpp"
#include "Serialization/PlayerID.hpp"
#include "Serialization/TradeGraphStream.hpp"
#include "Simulation/UnitAiTurns.hpp"

namespace Simulation {

// The player supplies the receiver before loading, just as it supplies the
// controller registry. Never attach a foreign component on malformed input.
template<class Receiver>
GameCore::Player::Instance& movementOwner(Serialization::IStream& stream, unsigned expected,
        Receiver& ai, Receiver* GameCore::Player::Instance::*binding) {
    unsigned version;
    MessageStream::Read(stream.bytes, version);
    if (version != expected) throw std::invalid_argument("unsupported XP2 movement AI version");
    int id;
    Initialization::ReadPlayerID(stream.bytes, id);
    if (unsigned(id) >= 64) throw std::invalid_argument("invalid movement AI player");
    auto& player = GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes{id});
    if (player.GetID() != id || player.*binding != &ai || !UnitAiTurns<Receiver>::canBind(player, &ai, binding))
        throw std::invalid_argument("foreign movement AI player");
    return player;
}

// Tactical restores callbacks before its trailing fields. Undo a new
// registration on short input without removing the loaded controller slot.
template<class Callbacks>
class MovementCallbacks {
    GameCore::AI::Control::Instance* pending = nullptr;
public:
    MovementCallbacks(GameCore::Player::Instance& player, unsigned id, unsigned previous, Callbacks& callbacks) {
        auto& control = player.GetAiControlManager();
        if (previous != UINT32_MAX && previous != id) {
            auto* old = control.Find(previous);
            if (old && old->callbacks == &callbacks)
                throw std::invalid_argument("movement receiver already owns a different controller");
        }
        if (id == UINT32_MAX) return;
        auto* controller = control.Find(id);
        if (!controller || (controller->callbacks && controller->callbacks != &callbacks))
            throw std::invalid_argument("missing or occupied movement controller");
        if (!controller->callbacks) pending = controller;
        controller->Initialize(id, &callbacks);
    }
    void commit() { pending = nullptr; }
    ~MovementCallbacks() {
        if (pending) pending->callbacks = nullptr;
    }
};

} // namespace Simulation
