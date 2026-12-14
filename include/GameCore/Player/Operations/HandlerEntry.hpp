#pragma once

#include "xp2/types.hpp"

#include <cstdint>
#include <functional>
#include <memory>
#include <string>

namespace c6::player_operations {
enum class Operation : std::uint32_t;
using Handler = std::unique_ptr<BaseHandler>;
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
    c6::player_operations::Operation type;
    std::string name;
    c6::player_operations::Factory factory;
};

} // namespace GameCore::Player::Operations
