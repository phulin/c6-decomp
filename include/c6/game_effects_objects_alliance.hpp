#pragma once

#if 0 // XP2 scaffold
// GameEffects::Objects::Alliance
namespace GameEffects::Objects {
class Alliance : public GameEffects::Objects::ModifierObject, public GameEffects::IAllianceInterface, public GameEffects::IGameInterface {
public:
    // XP2 declaration 0x23e7e50  stock constructor
    Alliance(const GameEffects::AllianceReference & alliance);
    // XP2 declaration 0x23e7f00
    virtual ~Alliance();  // virtual slot 0
    // XP2 declaration 0x23e7f20
    virtual GameEffects::ModifierObjectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x23e80e0
    virtual GameEffects::IModifierObjectInterface * QueryInterface(const GameEffects::ModifierObjectTypeId & type, bool bAssert);  // virtual slot 3
    // XP2 declaration 0x23e81a0
    virtual std::__1::string ToString() const;  // virtual slot 9
    // XP2 declaration 0x23e8310
    virtual bool IsTemporary() const;  // virtual slot 10
    // XP2 declaration 0x23e7f40
    virtual std::__1::string GetTypeName() const;  // virtual slot 8
    // XP2 declaration 0x23e7f80
    virtual std::__1::string GetName() const;  // virtual slot 7
    // XP2 declaration 0x23e8320
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;  // virtual slot 23
    // XP2 declaration 0x23e83e0
    virtual bool operator==(const GameEffects::IModifierObject & rhs) const;  // virtual slot 24
    // XP2 declaration 0x23e8460  stock effect-adapter
    virtual const GameEffects::AllianceReference GetAlliance() const;  // virtual slot 26
    // XP2 declaration 0x23e8480  stock effect-adapter
    virtual GameCore::Game::Instance * EditGame();  // virtual slot 27
    // XP2 declaration 0x23e84a0  stock effect-adapter
    virtual const GameCore::Game::Instance * GetGame() const;  // virtual slot 28
private:
    GameEffects::AllianceReference m_Alliance;  // offset 0x108
};
}
#endif // XP2 scaffold
