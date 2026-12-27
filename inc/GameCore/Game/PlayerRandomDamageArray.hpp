#pragma once

#include "Libraries.hpp"

namespace GameCore::Game { class RandomEvents; }

#include "GameCore/PlayerTypes.hpp"
#include "GameCore/RandomEventTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/StaticArray.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Game {

struct PlayerRandomDamageArray {
    friend class RandomEvents;
private:
    ::Types::StaticArray<::Types::StaticArray<int, 19>, 64> vValues;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_DistrictsPillaged;
public:
    // XP2 declaration 0x2a12d70
    PlayerRandomDamageArray();
    // XP2 declaration 0x2a12df0
    void SendSignal(GameCore::RandomEventTypes eRandomEvent);
    // XP2 declaration 0x2a130b0
    void AdjustFertility(GameCore::PlayerTypes iPlayer, int amount);
    // XP2 declaration 0x2a130e0
    int GetFertilityAdded(GameCore::PlayerTypes iPlayer) const;
    // XP2 declaration 0x2a12ee0
    int GetAffectedTilesCount(GameCore::PlayerTypes iPlayer) const;
    // XP2 declaration 0x2a12ff0
    int GetKilledPopCount(GameCore::PlayerTypes iPlayer) const;
    // XP2 declaration 0x2a13020
    int GetKilledUnitsCount(GameCore::PlayerTypes iPlayer) const;
    // XP2 declaration 0x2a13110
    const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & GetDistrictsPillaged() const;
};

} // namespace GameCore::Game
