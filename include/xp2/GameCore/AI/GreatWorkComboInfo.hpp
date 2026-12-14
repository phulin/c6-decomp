#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

class GreatWorkComboInfo {
public:
    // XP2 declaration 0x20542d0
    GreatWorkComboInfo();
    // XP2 declaration 0x20543e0
    GreatWorkComboInfo(GameCore::GreatWorkListIndex gwIndex, int index, int building, unsigned int slot, const GameCore::Player::Instance * player);
    // XP2 declaration 0x2054730
    bool CanCombine(const GameCore::AI::GreatWorkComboInfo & other) const;
    // XP2 declaration 0x20548a0
    GameCore::AI::GreatWorkComboInfo operator+(const GameCore::AI::GreatWorkComboInfo & rhs) const;
    // XP2 declaration 0x2059390
    GreatWorkComboInfo(const GameCore::AI::GreatWorkComboInfo &);
    // XP2 declaration 0x2059630
    ~GreatWorkComboInfo();
    // XP2 declaration 0x205a5f0
    GreatWorkComboInfo(GameCore::AI::GreatWorkComboInfo &&);
    // XP2 declaration 0x205af70
    GameCore::AI::GreatWorkComboInfo & operator=(const GameCore::AI::GreatWorkComboInfo &);
    // XP2 declaration 0x205b170
    GameCore::AI::GreatWorkComboInfo & operator=(GameCore::AI::GreatWorkComboInfo &&);
private:
    int Index;  // 0x0
    xp2::Type<"Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1, 0> >"> GreatWorkListIndices;  // 0x8
    xp2::Type<"Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1, 0> >"> ObjectTypes;  // 0x20
    xp2::Type<"Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1, 0> >"> Creators;  // 0x38
    xp2::Type<"Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1, 0> >"> Eras;  // 0x50
    xp2::Type<"Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1, 0> >"> Civilizations;  // 0x68
    int Building;  // 0x80
    int OriginalSlot;  // 0x84
    bool ThemedByCreator;  // 0x88
    bool ThemedByEra;  // 0x89
    unsigned int DuplicateCreators;  // 0x8c
    unsigned int DuplicateEras;  // 0x90
    GameCore::FixedPoint BaseYieldScore;  // 0x94
    GameCore::FixedPoint BaseTourismScore;  // 0x98
    GameCore::FixedPoint WorkingScore;  // 0x9c
    GameCore::FixedPoint AssignedScore;  // 0xa0
    int GoalBuilding;  // 0xa4
};

} // namespace xp2::GameCore::AI
