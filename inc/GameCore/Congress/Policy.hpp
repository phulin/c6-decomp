#pragma once

#include "Libraries.hpp"

namespace GameCore::Congress { class Manager; }
namespace GameCore::Interfaces { class ILogFile1; }

#include "GameCore/Congress/CongressPolicyTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "Types/StaticArray.hpp"

namespace GameCore::Congress {

class Policy {
    friend class Manager;
protected:
    int iActivatedTurn;
    int eTargetItem;
    ::Types::StaticArray<int, 64> iPlayerVotes;
    int ePassed;
public:
    // XP2 declaration 0x2c4e2a0
    Policy();
    // XP2 declaration 0x2038df0
    int GetTarget() const;
    // XP2 declaration 0x280cf20
    int GetPlayerVotes(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2c4e310
    virtual bool HasPlayerInteractedWith(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2c4e360
    virtual bool IsNew() const;
    virtual void LogVotes(GameCore::Interfaces::ILogFile1 *, GameCore::PlayerTypes, int) = 0;
    virtual void LogOptionsChosen(GameCore::Interfaces::ILogFile1 *, GameCore::PlayerTypes, int, int) = 0;
protected:
    // XP2 declaration 0x2c4e380
    virtual bool SetPlayerVotes(GameCore::PlayerTypes voter, int newVotes);
    // XP2 declaration 0x2c4fee0
    virtual GameCore::Congress::CongressPolicyTypes GetPolicyType() const;
    // XP2 declaration 0x2c4fef0
    virtual bool IsVotingAllowed() const;
};

} // namespace GameCore::Congress
