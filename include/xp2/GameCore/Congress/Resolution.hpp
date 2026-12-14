#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Congress {

class Resolution {
public:
    // XP2 declaration 0x280cdc0
    String::Basic GetTargetStringForUI() const;
    // XP2 declaration 0x2c4f4c0
    ~Resolution();
    // XP2 declaration 0x2c50ec0
    GameCore::Congress::Resolution & operator=(const GameCore::Congress::Resolution &);
    // XP2 declaration 0x2c542a0
    GameCore::Congress::Resolution & operator=(GameCore::Congress::Resolution &&);
    // XP2 declaration 0x2c56780
    void LogVotes(GameCore::Interfaces::ILogFile1 * log, GameCore::PlayerTypes player, int numVotes);
    // XP2 declaration 0x2c56820
    void LogBids(GameCore::Interfaces::ILogFile1 * log, GameCore::PlayerTypes player, int numVotes);
    // XP2 declaration 0x2c568c0
    void LogOptionsChosen(GameCore::PlayerTypes player, int option, int target);
    // XP2 declaration 0x2c58420
    // DWARF: void GetResolutionTargets<String::BasicT<String::BasicStringAlloc, ASCII> >(GameCore::PlayerTypes player, GameCore::Congress::Resolution::PossibleResolutionVector<String::BasicT<String::BasicStringAlloc, ASCII> > & output) const;
    void GetResolutionTargets(GameCore::PlayerTypes player, xp2::Type<"GameCore::Congress::Resolution::PossibleResolutionVector<String::BasicT<String::BasicStringAlloc, ASCII> >"> & output, xp2::Specialization<"String::BasicT<String::BasicStringAlloc, ASCII>">) const;
    // XP2 declaration 0x2c58440
    // DWARF: void GetResolutionTargetsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    void GetResolutionTargetsForUI(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const;
    // XP2 declaration 0x2c58460
    // DWARF: void GetChosenTargetsForUI(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;
    void GetChosenTargetsForUI(xp2::Type<"Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64>"> & output) const;
private:
    GameCore::ResolutionTypes eResolution;  // 0x0
    xp2::Type<"Types::StaticArray<int, 64>"> iSelectedOption;  // 0x4
    xp2::Type<"Types::StaticArray<int, 64>"> iPlayerVotes;  // 0x104
    GameCore::PlayerTypes eWinningPlayer;  // 0x204
    xp2::Type<"std::__1::shared_ptr<GameCore::Congress::ResolutionTarget>"> m_target;  // 0x208
};

} // namespace xp2::GameCore::Congress
