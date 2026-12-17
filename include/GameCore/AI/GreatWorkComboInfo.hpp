#pragma once

#include "Types/Vector.hpp"
#include "XP2/Types.hpp"

namespace GameCore::AI {

class GreatWorkComboInfo {
public:
    template<class T>
    using Vector = ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0>>;

    // Linux XP2 RVA 0x20542d0
    GreatWorkComboInfo() = default;
    // XP2 declaration 0x20543e0
    GreatWorkComboInfo(GameCore::GreatWorkListIndex gwIndex, int index, int building, unsigned int slot, const GameCore::Player::Instance * player);
    // XP2 declaration 0x2054730
    bool CanCombine(const GameCore::AI::GreatWorkComboInfo & other) const;
    // XP2 declaration 0x20548a0
    GameCore::AI::GreatWorkComboInfo operator+(const GameCore::AI::GreatWorkComboInfo & rhs) const;
    // Linux XP2 RVA 0x2059390
    GreatWorkComboInfo(const GameCore::AI::GreatWorkComboInfo &) = default;
    // Linux XP2 RVA 0x2059630
    ~GreatWorkComboInfo() = default;
    // Linux XP2 RVA 0x205a5f0
    GreatWorkComboInfo(GameCore::AI::GreatWorkComboInfo &&) noexcept = default;
    // Linux XP2 RVA 0x205af70
    GameCore::AI::GreatWorkComboInfo & operator=(const GameCore::AI::GreatWorkComboInfo &) = default;
    // Linux XP2 RVA 0x205b170
    GameCore::AI::GreatWorkComboInfo & operator=(GameCore::AI::GreatWorkComboInfo &&) noexcept = default;

    int Index = -1;  // 0x0
    Vector<GameCore::GreatWorkListIndex> GreatWorkListIndices{};  // 0x8
    Vector<GameCore::GreatWorkObjectTypes> ObjectTypes{};  // 0x20
    Vector<GameCore::GreatPersonIndividualTypes> Creators{};  // 0x38
    Vector<GameCore::EraTypes> Eras{};  // 0x50
    Vector<GameCore::PlayerTypes> Civilizations{};  // 0x68
    int Building = -1;  // 0x80
    int OriginalSlot = -1;  // 0x84
    bool ThemedByCreator = true;  // 0x88
    bool ThemedByEra = true;  // 0x89
    unsigned int DuplicateCreators = 0;  // 0x8c
    unsigned int DuplicateEras = 0;  // 0x90
    GameCore::FixedPoint BaseYieldScore{0};  // 0x94
    GameCore::FixedPoint BaseTourismScore{0};  // 0x98
    GameCore::FixedPoint WorkingScore{0};  // 0x9c
    GameCore::FixedPoint AssignedScore{0};  // 0xa0
    int GoalBuilding = -1;  // 0xa4
};

static_assert(sizeof(GreatWorkComboInfo) == 0xa8);

} // namespace GameCore::AI
