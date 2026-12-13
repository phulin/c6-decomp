#pragma once

#include "c6/requirements.hpp"

namespace c6::requirements {

class PlayerHasHighestScore : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x25250c0
    PlayerHasHighestScore() = default;
    // Linux XP2 RVA 0x2382b40
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_HAS_HIGHEST_SCORE"; }
private:
    Unsubscribe m_OnGameTurnIncrementedEventHandle{};
};

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasHighestScore
namespace GameEffects::Requirements {
class PlayerHasHighestScore : public GameEffects::Requirements::SimpleRequirement {
public:
private:
    using PlayerScore = std::__1::tuple<const GameCore::Player::Instance *, FixedPointT<8> >;
public:
    // XP2 declaration 0x2382c10
    // XP2 declaration 0x2382c70
    virtual ~PlayerHasHighestScore();  // virtual slot 0
    // XP2 declaration 0x2382b50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2382b60
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
    // XP2 declaration 0x2382c90
    virtual GameEffects::RequirementState Test();  // virtual slot 23
    // XP2 declaration 0x23830e0
    void OnGameTurnIncremented();
    // XP2 declaration 0x2382ff0
    void FilterByHighestScore(std::__1::vector<std::__1::tuple<const GameCore::Player::Instance *, FixedPointT<8> >, std::__1::allocator<std::__1::tuple<const GameCore::Player::Instance *, FixedPointT<8> > > > & player_scores);
    // XP2 declaration 0x2383080
    bool ContainsPlayer(std::__1::vector<std::__1::tuple<const GameCore::Player::Instance *, FixedPointT<8> >, std::__1::allocator<std::__1::tuple<const GameCore::Player::Instance *, FixedPointT<8> > > > & player_scores, GameCore::PlayerTypes player) const;
    GameCore::Message::Handle m_OnGameTurnIncrementedEventHandle;  // offset 0x88
};
}
#endif // XP2 scaffold
