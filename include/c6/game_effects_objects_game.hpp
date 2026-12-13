#pragma once

#include "c6/effect_owners.hpp"
#include "c6/game_effects_interfaces_objects.hpp"
#include "c6/initialization.hpp"

namespace c6::modifiers::events {

struct GameObject final : ModifierObject, GameInterface {
    GameObject(Objects& objects, Id subtype, Id value);
    ObjectTypeId GetTypeId() const override;
    bool Equal(const ModifierObject& other) const override;
    bool IsTemporary() const;
    ObjectInterface* QueryInterface(const ObjectTypeId& type, bool report);
    Game* EditGame() override;
    const Game* GetGame() const override;
    Object GetPrimaryObject() override;
    Id GetGameSubType() const;
    Id GetGameSubValue() const;
private:
    Objects& objects;
    Id subtype, value;
};

} // namespace c6::modifiers::events

#if 0 // XP2 scaffold
// GameEffects::Objects::Game
namespace GameEffects::Objects {
class Game : public GameEffects::Objects::ModifierObject, public GameEffects::IGameInterface {
public:
    // XP2 declaration 0x23eb660
    virtual ~Game();  // virtual slot 0
    // XP2 declaration 0x23eb7d0
    virtual std::__1::string ToString() const;  // virtual slot 9
    // XP2 declaration 0x23eb6c0
    virtual std::__1::string GetTypeName() const;  // virtual slot 8
    // XP2 declaration 0x23eb700
    virtual std::__1::string GetName() const;  // virtual slot 7
    // XP2 declaration 0x23eb810
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;  // virtual slot 23
private:
    GameEffects::GameSubType m_SubType;  // offset 0x100
    int32_t m_SubValue;  // offset 0x104
};
}
#endif // XP2 scaffold
