#pragma once

#include "c6/player_operations/player_operation_requests.hpp"

#include <sstream>
#include <stdexcept>

namespace c6::test {

inline std::unique_ptr<player_operations::Message> RoundTripPlayerOrder(
    const player_operations::Manager& manager, const player_operations::Request& order) {
    using namespace player_operations;
    std::stringstream wire;
    Message(manager.player, order).PutInBufferBody(wire);
    auto decoded = Message::CreateMessage();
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

} // namespace c6::test
