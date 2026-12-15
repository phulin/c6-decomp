#pragma once

#include "GameCore/Player/Instance.hpp"

#include <EASTL/fixed_vector.h>
#include <EASTL/hash_map.h>
#include <array>
#include <memory>
#include <vector>

namespace Simulation::Initialization {

struct Lists {
    std::vector<Id> alive, majors, minors, barbarians, free;
    std::vector<Id> ever_alive, ever_majors, ever_minors;
    GameCore::Player::TeamMap teams;
};

// The manager and its initializer view use the same stable slots. Standalone
// initializers also have storage before a component registry is attached.
struct PlayerStorage {
    using Table = std::array<Id, 65>;
    Initializer* view = nullptr;
    bool initialized = false;
    std::array<GameCore::Player::Instance, 64> players{};
    GameCore::Player::Instance scratch{};
    std::vector<Id> allocation;
    Lists lists;
    Table to_index{}, to_id{};
    PlotYield::PropertyMap defaults;
};

// A registry may outlive an external initializer. Revoke the view before
// releasing its storage and keep the addresses of the bound slots stable.
struct PlayerStorageView {
    std::shared_ptr<PlayerStorage> storage = std::make_shared<PlayerStorage>();
    explicit PlayerStorageView(Initializer* owner);
    PlayerStorageView(const PlayerStorageView&) = delete;
    PlayerStorageView& operator=(const PlayerStorageView&) = delete;
    ~PlayerStorageView();
};

} // namespace Simulation::Initialization
