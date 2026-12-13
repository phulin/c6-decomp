#pragma once

#include "c6/effect_owners.hpp"
#include "c6/game_effects_interfaces_objects.hpp"

namespace c6::modifiers::events {

struct CongressObject final : ModifierObject, GameInterface {
    explicit CongressObject(Objects& objects);
    ObjectTypeId GetTypeId() const override;
    bool Equal(const ModifierObject& other) const override;
    bool IsTemporary() const;
    ObjectInterface* QueryInterface(const ObjectTypeId& type, bool report);
    Game* EditGame() override;
    const Game* GetGame() const override;
private:
    Objects& objects;
};

} // namespace c6::modifiers::events

#if 0 // XP2 scaffold
// GameEffects::Objects::Congress
namespace GameEffects::Objects {
class Congress : public GameEffects::Objects::ModifierObject, public GameEffects::IGameInterface {
public:
    // XP2 declaration 0x23e9a00
    virtual ~Congress();  // virtual slot 0
    // XP2 declaration 0x23e9b50
    virtual std::__1::string ToString() const;  // virtual slot 9
    // XP2 declaration 0x23e9a40
    virtual std::__1::string GetTypeName() const;  // virtual slot 8
    // XP2 declaration 0x23e9a80
    virtual std::__1::string GetName() const;  // virtual slot 7
    // XP2 declaration 0x23e9ca0
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;  // virtual slot 23
};
}
#endif // XP2 scaffold
