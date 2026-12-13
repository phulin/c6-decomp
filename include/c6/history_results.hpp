#pragma once

#include "c6/history.hpp"

namespace c6::ranged_operations { struct Results; }

namespace c6::history {

struct CombatOccurredMomentDispatcher : Dispatcher {
    struct Support {
        Id unit = -1, ability = -1;
    };
    Support general{}, admiral{}, comandante{};

    bool Initialize();
    void OnSignal(const ranged_operations::Results&) const;

#if 0 // XP2 scaffold
// GameCore::Game::History::CombatOccurredMomentDispatcher
public:
    // XP2 declaration 0x29f1050
    CombatOccurredMomentDispatcher();
    // XP2 declaration 0x29ed6b0
    virtual ~CombatOccurredMomentDispatcher();  // virtual slot 0
#endif // XP2 scaffold
};

} // namespace c6::history
