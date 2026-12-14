#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Game/History/Manager.hpp"

namespace c6::ranged_operations { struct Results; }

namespace c6::history {

struct CombatOccurredMomentDispatcher : Dispatcher {
    struct Support {
        Id unit = -1, ability = -1;
    };
    Support general{}, admiral{}, comandante{};

    bool Initialize();
    void OnSignal(const ranged_operations::Results&) const;

public:
    // XP2 declaration 0x29ed6b0
    void Destruct();
    // XP2 declaration 0x29f1050
    static void Construct();
};

} // namespace c6::history
