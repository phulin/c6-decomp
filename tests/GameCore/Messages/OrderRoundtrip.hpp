#pragma once

#include "GameCore/Messages/Factory.hpp"
#include "GameCore/Messages/PlayerOperation.hpp"

#include <sstream>
#include <stdexcept>

namespace Simulation::Test {

inline std::unique_ptr<GameCore::Messages::PlayerOperation> RoundTripPlayerOrder(
    const PlayerOperations::Manager& manager, const GameCore::Player::Operations::Request& order) {
    using namespace PlayerOperations;
    std::stringstream wire;
    GameCore::Messages::PlayerOperation(manager.player, order).PutInBufferBody(wire);
    auto decoded = Simulation::Test::CreateMessage(GameCore::Messages::PlayerOperation{});
    decoded->SetFromBufferBody(wire);
    const auto& request = decoded->request;
    if (decoded->owner != manager.player || request.type != order.type ||
        request.mode != order.mode || request.parameters != order.parameters ||
        wire.peek() != std::char_traits<char>::eof())
        throw std::runtime_error("player order changed in transit");

    auto handler = manager.registry.CreateHandler(decoded->owner, request);
    std::stringstream state("marker");
    if (!handler || !handler->Write(state) || !handler->Read(state) ||
        state.str() != "marker" || state.tellg() != 0 || state.tellp() != 0 ||
        handler->player != manager.player || handler->GetType() != order.type ||
        handler->parameters != order.parameters)
        throw std::runtime_error("unexpected player handler state");
    return decoded;
}

} // namespace Simulation::Test
