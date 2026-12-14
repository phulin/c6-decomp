#pragma once

#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/Game/StartingGrants.hpp"

namespace c6 {

namespace unit_pillage { struct World; }

struct BribedTerritory {
    std::int32_t player;
    bool operator()(const movement::Plot*, const movement::Unit*, const movement::UnitDefinition*) const;
};

// Bind once to the shared camp world. The listener and managers must outlive
// signal dispatch. Supply live unit operation managers for formation expulsion.
struct TribeLifecycle {
    ClanOperations& rules;
    unit_lifetime::Manager& lifetime;
    std::function<skip_turn::Manager&(initialization::StartingUnit&)> operations{};

    void Bind(unit_pillage::World* pillage = nullptr);
};

} // namespace c6
