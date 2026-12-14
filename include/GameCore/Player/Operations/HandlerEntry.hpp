#pragma once

#include "XP2/Types.hpp"

#include <cstdint>
#include <functional>
#include <memory>
#include <string>

namespace Simulation::PlayerOperations {
enum class Operation : std::uint32_t;
using Handler = std::unique_ptr<GameCore::Player::Operations::BaseHandler>;
using Factory = std::function<Handler()>;
}

namespace GameCore::Player::Operations {

class HandlerEntry {
public:
    HandlerEntry();
    HandlerEntry(const HandlerEntry&);
    HandlerEntry& operator=(const HandlerEntry&);
    ~HandlerEntry();

    // Registration fills the ID before copying the entry into the table.
    Simulation::PlayerOperations::Operation type;
    std::string name;
    Simulation::PlayerOperations::Factory factory;
};

} // namespace GameCore::Player::Operations
