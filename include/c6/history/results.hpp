#pragma once

#include "c6/history/history.hpp"

namespace c6::ranged_operations { struct Results; }

namespace c6::history {

struct CombatOccurredMomentDispatcher : Dispatcher {
    struct Support {
        Id unit = -1, ability = -1;
    };
    Support general{}, admiral{}, comandante{};

    bool Initialize();
    void OnSignal(const ranged_operations::Results&) const;

};

} // namespace c6::history
