#pragma once

#include "GameCore/Messages/BaseMessage.hpp"

#include <memory>
#include <stdexcept>

namespace Simulation::Test {

template<class Message>
std::unique_ptr<Message> CreateMessage(Message prototype) {
    GameCore::Messages::BaseMessage& base = prototype;
    std::unique_ptr<GameCore::Messages::BaseMessage> result(base.CreateMessage());
    auto* message = dynamic_cast<Message*>(result.get());
    if (!message || message->GetHash() != base.GetHash())
        throw std::runtime_error("wrong message factory result");
    result.release();
    return std::unique_ptr<Message>(message);
}

} // namespace Simulation::Test
