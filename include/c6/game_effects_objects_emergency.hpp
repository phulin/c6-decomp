#pragma once

#if 0 // XP2 scaffold
// GameEffects::Objects::Emergency
namespace GameEffects::Objects {
class Emergency : public GameEffects::Objects::ModifierObject, public GameEffects::IEmergencyInterface, public GameEffects::IGameInterface, public GameEffects::IPlayerInterface, public GameEffects::ICityInterface {
public:
    // XP2 declaration 0x23eaba0  stock constructor
    Emergency(const GameEffects::EmergencyReference & emergency);
    // XP2 declaration 0x23eac60
    virtual ~Emergency();  // virtual slot 0
    // XP2 declaration 0x23eac80
    virtual GameEffects::ModifierObjectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x23eae80
    virtual GameEffects::IModifierObjectInterface * QueryInterface(const GameEffects::ModifierObjectTypeId & type, bool bAssert);  // virtual slot 3
    // XP2 declaration 0x23eafa0
    virtual std::__1::string ToString() const;  // virtual slot 9
    // XP2 declaration 0x23eb110
    virtual bool IsTemporary() const;  // virtual slot 10
    // XP2 declaration 0x23eaca0
    virtual std::__1::string GetTypeName() const;  // virtual slot 8
    // XP2 declaration 0x23eace0
    virtual std::__1::string GetName() const;  // virtual slot 7
    // XP2 declaration 0x23eb120
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;  // virtual slot 23
    // XP2 declaration 0x23eb1e0
    virtual bool operator==(const GameEffects::IModifierObject & rhs) const;  // virtual slot 24
    // XP2 declaration 0x23eb260  stock effect-adapter
    virtual const GameEffects::EmergencyReference GetEmergency() const;  // virtual slot 26
    // XP2 declaration 0x23eb280  stock effect-adapter
    virtual GameCore::Game::Instance * EditGame();  // virtual slot 27
    // XP2 declaration 0x23eb2a0  stock effect-adapter
    virtual const GameCore::Game::Instance * GetGame() const;  // virtual slot 28
    // XP2 declaration 0x23eb2c0  stock effect-adapter
    virtual GameCore::Player::Instance * EditPlayer();  // virtual slot 29
    // XP2 declaration 0x23eb2f0  stock effect-adapter
    virtual const GameCore::Player::Instance * GetPlayer() const;  // virtual slot 30
    // XP2 declaration 0x23eb320  stock effect-adapter
    virtual const GameCore::PlayerTypes GetPlayerId() const;  // virtual slot 31
    // XP2 declaration 0x23eb340  stock effect-adapter
    virtual GameCore::City::Instance * EditCity();  // virtual slot 32
    // XP2 declaration 0x23eb3c0  stock effect-adapter
    virtual const GameCore::City::Instance * GetCity() const;  // virtual slot 33
    // XP2 declaration 0x23eb440  stock effect-adapter
    virtual GameCore::Player::ComponentID GetCityComponentId() const;  // virtual slot 34
private:
    GameEffects::EmergencyReference m_Emergency;  // offset 0x118
};
}
#endif // XP2 scaffold
