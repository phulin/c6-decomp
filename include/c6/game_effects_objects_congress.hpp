#pragma once

#if 0 // XP2 scaffold
// GameEffects::Objects::Congress
namespace GameEffects::Objects {
class Congress : public GameEffects::Objects::ModifierObject, public GameEffects::IGameInterface {
public:
    // XP2 declaration 0x23e99c0
    Congress();
    // XP2 declaration 0x23e9a00
    virtual ~Congress();  // virtual slot 0
    // XP2 declaration 0x23e9a20
    virtual GameEffects::ModifierObjectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x23e9ac0
    virtual GameEffects::IModifierObjectInterface * QueryInterface(const GameEffects::ModifierObjectTypeId & type, bool bAssert);  // virtual slot 3
    // XP2 declaration 0x23e9b50
    virtual std::__1::string ToString() const;  // virtual slot 9
    // XP2 declaration 0x23e9c90
    virtual bool IsTemporary() const;  // virtual slot 10
    // XP2 declaration 0x23e9a40
    virtual std::__1::string GetTypeName() const;  // virtual slot 8
    // XP2 declaration 0x23e9a80
    virtual std::__1::string GetName() const;  // virtual slot 7
    // XP2 declaration 0x23e9ca0
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;  // virtual slot 23
    // XP2 declaration 0x23e9d10
    virtual bool operator==(const GameEffects::IModifierObject & rhs) const;  // virtual slot 24
    // XP2 declaration 0x23e9d40  stock effect-adapter
    virtual GameCore::Game::Instance * EditGame();  // virtual slot 26
    // XP2 declaration 0x23e9d60  stock effect-adapter
    virtual const GameCore::Game::Instance * GetGame() const;  // virtual slot 27
};
}
#endif // XP2 scaffold
