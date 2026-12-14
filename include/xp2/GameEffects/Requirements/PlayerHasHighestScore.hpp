#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerHasHighestScore : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2382b50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2382b60
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x2382c10
    // XP2 declaration 0x2382c70
    virtual ~PlayerHasHighestScore();
private:
    // XP2 declaration 0x2382c90
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2382ff0
    // DWARF: void FilterByHighestScore(std::__1::vector<std::__1::tuple<const GameCore::Player::Instance *, FixedPointT<8> >, std::__1::allocator<std::__1::tuple<const GameCore::Player::Instance *, FixedPointT<8> > > > & player_scores);
    void FilterByHighestScore(xp2::Type<"std::__1::vector<std::__1::tuple<const GameCore::Player::Instance *, FixedPointT<8> >, std::__1::allocator<std::__1::tuple<const GameCore::Player::Instance *, FixedPointT<8> > > >"> & player_scores);
    // XP2 declaration 0x2383080
    // DWARF: bool ContainsPlayer(std::__1::vector<std::__1::tuple<const GameCore::Player::Instance *, FixedPointT<8> >, std::__1::allocator<std::__1::tuple<const GameCore::Player::Instance *, FixedPointT<8> > > > & player_scores, GameCore::PlayerTypes player) const;
    bool ContainsPlayer(xp2::Type<"std::__1::vector<std::__1::tuple<const GameCore::Player::Instance *, FixedPointT<8> >, std::__1::allocator<std::__1::tuple<const GameCore::Player::Instance *, FixedPointT<8> > > >"> & player_scores, GameCore::PlayerTypes player) const;
    // XP2 declaration 0x23830e0
    void OnGameTurnIncremented();
    xp2::Type<"GameCore::Message::Handle"> m_OnGameTurnIncrementedEventHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
