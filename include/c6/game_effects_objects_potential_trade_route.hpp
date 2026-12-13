#pragma once

#if 0 // XP2 scaffold
// GameEffects::Objects::PotentialTradeRoute
namespace GameEffects::Objects {
class PotentialTradeRoute : public GameEffects::Objects::ModifierObject, public GameEffects::ITradeRouteInterface, public GameEffects::IGameInterface, public GameEffects::IPlayerInterface {
public:
    // XP2 declaration 0x23ee650  stock constructor
    PotentialTradeRoute(const GameCore::Player::CityID & start, const GameCore::Player::CityID & end);
    // XP2 declaration 0x23ee720
    virtual ~PotentialTradeRoute();  // virtual slot 0
    // XP2 declaration 0x23ee740
    virtual GameEffects::ModifierObjectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x23ee940
    virtual GameEffects::IModifierObjectInterface * QueryInterface(const GameEffects::ModifierObjectTypeId & type, bool bAssert);  // virtual slot 3
    // XP2 declaration 0x23eea30
    virtual std::__1::string ToString() const;  // virtual slot 9
    // XP2 declaration 0x23eec10
    virtual bool IsTemporary() const;  // virtual slot 10
    // XP2 declaration 0x23ee760
    virtual std::__1::string GetTypeName() const;  // virtual slot 8
    // XP2 declaration 0x23ee7a0
    virtual std::__1::string GetName() const;  // virtual slot 7
    // XP2 declaration 0x23eec20
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;  // virtual slot 23
    // XP2 declaration 0x23eecf0
    virtual bool operator==(const GameEffects::IModifierObject & rhs) const;  // virtual slot 24
    // XP2 declaration 0x23eedb0  stock effect-adapter
    virtual GameCore::Trade::Route * EditRoute();  // virtual slot 26
    // XP2 declaration 0x23eee20
    virtual const GameCore::Trade::Route * GetRoute() const;  // virtual slot 27
    // XP2 declaration 0x23eee90  stock effect-adapter
    virtual const GameCore::Player::CityID GetOriginCity() const;  // virtual slot 28
    // XP2 declaration 0x23eeed0  stock effect-adapter
    virtual const GameCore::Player::CityID GetDestinationCity() const;  // virtual slot 29
    // XP2 declaration 0x23eed70  stock effect-adapter
    virtual GameCore::Game::Instance * EditGame();  // virtual slot 30
    // XP2 declaration 0x23eed90  stock effect-adapter
    virtual const GameCore::Game::Instance * GetGame() const;  // virtual slot 31
    // XP2 declaration 0x23eef10  stock effect-adapter
    virtual GameCore::Player::Instance * EditPlayer();  // virtual slot 32
    // XP2 declaration 0x23eef50  stock effect-adapter
    virtual const GameCore::Player::Instance * GetPlayer() const;  // virtual slot 33
    // XP2 declaration 0x23eef90  stock effect-adapter
    virtual const GameCore::PlayerTypes GetPlayerId() const;  // virtual slot 34
private:
    GameCore::Player::CityID m_OriginCity;  // offset 0x110
    GameCore::Player::CityID m_DestinationCity;  // offset 0x118
};
}
#endif // XP2 scaffold
