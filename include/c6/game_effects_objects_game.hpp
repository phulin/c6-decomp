#pragma once

#if 0 // XP2 scaffold
// GameEffects::Objects::Game
namespace GameEffects::Objects {
class Game : public GameEffects::Objects::ModifierObject, public GameEffects::IGameInterface {
public:
    // XP2 declaration 0x23eb610  stock constructor
    Game(GameEffects::GameSubType subType, int32_t subValue);
    // XP2 declaration 0x23eb660
    virtual ~Game();  // virtual slot 0
    // XP2 declaration 0x23eb680
    virtual GameEffects::ModifierObjectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x23eb6a0
    virtual GameEffects::ModifierObjectReference GetPrimaryObject();  // virtual slot 4
    // XP2 declaration 0x23eb740
    virtual GameEffects::IModifierObjectInterface * QueryInterface(const GameEffects::ModifierObjectTypeId & type, bool bAssert);  // virtual slot 3
    // XP2 declaration 0x23eb7d0
    virtual std::__1::string ToString() const;  // virtual slot 9
    // XP2 declaration 0x23eb920
    virtual bool IsTemporary() const;  // virtual slot 10
    // XP2 declaration 0x23eb6c0
    virtual std::__1::string GetTypeName() const;  // virtual slot 8
    // XP2 declaration 0x23eb700
    virtual std::__1::string GetName() const;  // virtual slot 7
    // XP2 declaration 0x23eb810
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;  // virtual slot 23
    // XP2 declaration 0x23eb8b0
    virtual bool operator==(const GameEffects::IModifierObject & rhs) const;  // virtual slot 24
    // XP2 declaration 0x23eb930
    GameEffects::GameSubType GetGameSubType() const;
    // XP2 declaration 0x23eb940
    int32_t GetGameSubValue() const;
    // XP2 declaration 0x23eb950  stock effect-adapter
    virtual GameCore::Game::Instance * EditGame();  // virtual slot 26
    // XP2 declaration 0x23eb970  stock effect-adapter
    virtual const GameCore::Game::Instance * GetGame() const;  // virtual slot 27
private:
    GameEffects::GameSubType m_SubType;  // offset 0x100
    int32_t m_SubValue;  // offset 0x104
};
}
#endif // XP2 scaffold
