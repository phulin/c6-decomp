#pragma once

#include "xp2/types.hpp"

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

class PlayerHasHighestScore : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x25250c0
    PlayerHasHighestScore() = default;
    // Linux XP2 RVA 0x2382b40
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_HAS_HIGHEST_SCORE"; }
private:
    Unsubscribe m_OnGameTurnIncrementedEventHandle{};

public:
    // XP2 declaration 0x2382b50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2382b60
    bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2382c10
    // XP2 declaration 0x2382c70
    void Destruct();
    // XP2 declaration 0x2382c90
    GameEffects::RequirementState Test();
    // XP2 declaration 0x2382ff0
    // DWARF: void FilterByHighestScore(std::__1::vector<std::__1::tuple<const GameCore::Player::Instance *, FixedPointT<8> >, std::__1::allocator<std::__1::tuple<const GameCore::Player::Instance *, FixedPointT<8> > > > & player_scores);
    void FilterByHighestScore(::xp2::Type<"std::__1::vector<std::__1::tuple<const GameCore::Player::Instance *, FixedPointT<8> >, std::__1::allocator<std::__1::tuple<const GameCore::Player::Instance *, FixedPointT<8> > > >"> & player_scores);
    // XP2 declaration 0x2383080
    // DWARF: bool ContainsPlayer(std::__1::vector<std::__1::tuple<const GameCore::Player::Instance *, FixedPointT<8> >, std::__1::allocator<std::__1::tuple<const GameCore::Player::Instance *, FixedPointT<8> > > > & player_scores, GameCore::PlayerTypes player) const;
    bool ContainsPlayer(::xp2::Type<"std::__1::vector<std::__1::tuple<const GameCore::Player::Instance *, FixedPointT<8> >, std::__1::allocator<std::__1::tuple<const GameCore::Player::Instance *, FixedPointT<8> > > >"> & player_scores, GameCore::PlayerTypes player) const;
    // XP2 declaration 0x23830e0
    void OnGameTurnIncremented();
};

} // namespace c6::requirements
