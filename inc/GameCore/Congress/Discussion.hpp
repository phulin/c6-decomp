#pragma once

#include "Libraries.hpp"

namespace GameCore::Congress { class Manager; }
namespace GameCore::Interfaces { class ILogFile1; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/Congress/CongressPolicyTypes.hpp"
#include "GameCore/Congress/Policy.hpp"
#include "GameCore/DiscussionTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Congress { class Discussion; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Congress::Discussion &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Congress::Discussion &);
}

namespace GameCore::Congress {

class Discussion : public GameCore::Congress::Policy {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Congress::Discussion &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Congress::Discussion &);
    friend class Manager;
    GameCore::PlayerTypes eProposingPlayer;
    ::Types::Vector<GameCore::DiscussionTypes, ::Types::LinearAlloc::Default<1, 0> > vPossibleDiscussions;
    GameCore::DiscussionTypes eDiscussionPoint;
public:
    // XP2 declaration 0x2c4e3c0
    Discussion();
    // XP2 declaration 0x2c4e410
    Discussion(GameCore::PlayerTypes eTarget, GameCore::PlayerTypes eProposer);
    // XP2 declaration 0x280cec0
    GameCore::PlayerTypes GetRequestingPlayer() const;
    // XP2 declaration 0x2038dc0
    GameCore::DiscussionTypes GetDiscussionType() const;
    // XP2 declaration 0x2c4e480
    bool IsDiscussionAvailable(GameCore::DiscussionTypes eDiscussionPoint) const;
    ::Types::Vector<GameCore::DiscussionTypes, ::Types::LinearAlloc::Default<1, 0> > GetAvailableActions() const;
    // XP2 declaration 0x2c4e4d0
    virtual void LogVotes(GameCore::Interfaces::ILogFile1 * log, GameCore::PlayerTypes player, int numVotes);
    // XP2 declaration 0x2c4fec0
    virtual void LogOptionsChosen(GameCore::Interfaces::ILogFile1 *, GameCore::PlayerTypes, int, int);
private:
    // XP2 declaration 0x2c4fed0
    virtual GameCore::Congress::CongressPolicyTypes GetPolicyType() const;
    // XP2 declaration 0x2c4e570
    virtual bool IsVotingAllowed() const;
};

} // namespace GameCore::Congress
