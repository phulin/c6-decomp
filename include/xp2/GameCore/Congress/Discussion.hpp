#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Congress/Policy.hpp"

namespace xp2::GameCore::Congress {

class Discussion : public GameCore::Congress::Policy {
public:
    // XP2 declaration 0x2c4e4d0
    virtual void LogVotes(GameCore::Interfaces::ILogFile1 * log, GameCore::PlayerTypes player, int numVotes);
    // XP2 declaration 0x2c4f630
    ~Discussion();
    // XP2 declaration 0x2c4fec0
    virtual void LogOptionsChosen(GameCore::Interfaces::ILogFile1 *, GameCore::PlayerTypes, int, int);
private:
    GameCore::PlayerTypes eProposingPlayer;  // 0x114
    xp2::Type<"Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1, 0> >"> vPossibleDiscussions;  // 0x118
    GameCore::DiscussionTypes eDiscussionPoint;  // 0x130
};

} // namespace xp2::GameCore::Congress
