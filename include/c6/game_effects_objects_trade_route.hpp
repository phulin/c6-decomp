#pragma once

#if 0 // XP2 scaffold
// GameEffects::Objects::TradeRoute
namespace GameEffects::Objects {
class TradeRoute : public GameEffects::Objects::ModifierObject, public GameEffects::ITradeRouteInterface, public GameEffects::IGameInterface, public GameEffects::IPlayerInterface {
public:
    // XP2 declaration 0x23effa0  stock constructor
    TradeRoute(const GameCore::Trade::Route * route);
    // XP2 declaration 0x23f0080  stock constructor
    TradeRoute(const GameCore::Player::CityID & start, const GameCore::Player::CityID & end);
    // XP2 declaration 0x23f0150
    virtual ~TradeRoute();  // virtual slot 0
    // XP2 declaration 0x23f0170
    virtual GameEffects::ModifierObjectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x23f0370
    virtual GameEffects::IModifierObjectInterface * QueryInterface(const GameEffects::ModifierObjectTypeId & type, bool bAssert);  // virtual slot 3
    // XP2 declaration 0x23f0460
    virtual std::__1::string ToString() const;  // virtual slot 9
    // XP2 declaration 0x23f0640
    virtual bool IsTemporary() const;  // virtual slot 10
    // XP2 declaration 0x23f0190
    virtual std::__1::string GetTypeName() const;  // virtual slot 8
    // XP2 declaration 0x23f01d0
    virtual std::__1::string GetName() const;  // virtual slot 7
    // XP2 declaration 0x23f0650
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;  // virtual slot 23
    // XP2 declaration 0x23f0720
    virtual bool operator==(const GameEffects::IModifierObject & rhs) const;  // virtual slot 24
    // XP2 declaration 0x23f07e0  stock effect-adapter
    virtual GameCore::Trade::Route * EditRoute();  // virtual slot 26
    // XP2 declaration 0x23f0850
    virtual const GameCore::Trade::Route * GetRoute() const;  // virtual slot 27
    // XP2 declaration 0x23f08c0  stock effect-adapter
    virtual const GameCore::Player::CityID GetOriginCity() const;  // virtual slot 28
    // XP2 declaration 0x23f0900  stock effect-adapter
    virtual const GameCore::Player::CityID GetDestinationCity() const;  // virtual slot 29
    // XP2 declaration 0x23f07a0  stock effect-adapter
    virtual GameCore::Game::Instance * EditGame();  // virtual slot 30
    // XP2 declaration 0x23f07c0  stock effect-adapter
    virtual const GameCore::Game::Instance * GetGame() const;  // virtual slot 31
    // XP2 declaration 0x23f0940  stock effect-adapter
    virtual GameCore::Player::Instance * EditPlayer();  // virtual slot 32
    // XP2 declaration 0x23f0980  stock effect-adapter
    virtual const GameCore::Player::Instance * GetPlayer() const;  // virtual slot 33
    // XP2 declaration 0x23f09c0  stock effect-adapter
    virtual const GameCore::PlayerTypes GetPlayerId() const;  // virtual slot 34
private:
    GameCore::Player::CityID m_OriginCity;  // offset 0x110
    GameCore::Player::CityID m_DestinationCity;  // offset 0x118
};
}
#endif // XP2 scaffold
