#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "FixedPointT.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/PlayerScore.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class PlayerHasHighestScore final : public GameEffects::Requirements::SimpleRequirement {
    using PlayerScore = std::tuple<const GameCore::Player::Instance *, FixedPointT<8> >;
    GameCore::Message::Handle m_OnGameTurnIncrementedEventHandle;
public:
    // XP2 declaration 0x2382c10
    // XP2 declaration 0x2382c70
    virtual ~PlayerHasHighestScore();
    // XP2 declaration 0x2382b40
    static const char * GetTypeName();
    // XP2 declaration 0x2382b50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2382b60
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2382c90
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23830e0
    void OnGameTurnIncremented();
    // XP2 declaration 0x2382ff0
    void FilterByHighestScore(std::vector<std::tuple<const GameCore::Player::Instance *, FixedPointT<8> >, std::allocator<std::tuple<const GameCore::Player::Instance *, FixedPointT<8> > > > & player_scores);
    // XP2 declaration 0x2383080
    bool ContainsPlayer(std::vector<std::tuple<const GameCore::Player::Instance *, FixedPointT<8> >, std::allocator<std::tuple<const GameCore::Player::Instance *, FixedPointT<8> > > > & player_scores, GameCore::PlayerTypes player) const;
};

} // namespace GameEffects::Requirements
