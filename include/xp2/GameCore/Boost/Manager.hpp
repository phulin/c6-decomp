#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/Component/IInstance.hpp"

namespace xp2::GameCore::Boost {

class Manager : public GameCore::Game::Component::IInstance {
public:
    // XP2 declaration 0x283eae0
    static GameCore::Boost::Manager * CreateComponent();
private:
    // XP2 declaration 0x2842390
    void PublishTelemetry(const GameCore::Player::Instance * player, const char * systemBoosted);
    // XP2 declaration 0x2843050
    void CheckGoldAndUnit(GameCore::PlayerTypes ePlayer, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843100
    void CheckGoldProfit(GameCore::PlayerTypes ePlayer, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843af0
    void CheckNumPolicies(GameCore::Player::Instance * pPlayer, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843d60
    void CheckUnitLevel(const GameCore::Unit::Instance * unit, GameCore::UnitPromotionTypes promotion, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843fb0
    void CheckNumCityStatesSuzerain(GameCore::Player::Instance * pPlayer, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844070
    void CheckNationalPark(GameCore::PlayerTypes ePlayer, GameCore::PlotCoord plotcoord, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844120
    void CheckTurnNumber(const GameCore::Player::Instance * player, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844180
    void CheckResourceRevealed(const GameCore::Player::Instance * player, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x28447e0
    void OnResearchAgreement(const GameCore::Player::Instance * pPlayerOne, const GameCore::Player::Instance * pPlayerTwo, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844c20
    void OnPolicyEnacted(GameCore::Player::Instance * pPlayer, GameCore::PolicyTypes policy, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844e70
    void OnHaveMajorityReligion(GameCore::City::Instance * city, GameCore::ReligionTypes eReligion, const GameCore::Definition::BoostReference & kBoost);
public:
    // XP2 declaration 0x2849d10
    // XP2 declaration 0x2849d40
    virtual ~Manager();
private:
    unsigned int ms_uiComponentIndex;
    unsigned int ms_uiComponentID;
    xp2::Type<"const uint"> GAME_BOOSTS;
    xp2::Type<"Types::Vector<GameCore::Message::Handle, Types::LinearAlloc::Default<1, 0> >"> m_handles;  // 0x18
    xp2::Type<"std::__1::vector<std::__1::tuple<GameCore::Message::Handle, std::__1::shared_ptr<GameEffects::IRequirementSet> >, std::__1::allocator<std::__1::tuple<GameCore::Message::Handle, std::__1::shared_ptr<GameEffects::IRequirementSet> > > >"> m_RequirementSets;  // 0x30
};

} // namespace xp2::GameCore::Boost
