#pragma once

namespace GameCore { class Random; }

namespace Simulation {

// One tracked variable. A null membership flag represents an unattached variable.
struct SyncRandomVariable {
    GameCore::Random& value;
    bool* changed;
    GameCore::Random& edit() noexcept;
};

} // namespace Simulation
