#pragma once

#include "c6/effect_owners.hpp"
#include "c6/game_effects_interfaces_objects.hpp"
#include "c6/diplomatic_collections.hpp"

namespace c6::modifiers::events {

struct AllianceInterface : ObjectInterface {
    virtual collections::AllianceReference GetAlliance() const = 0;
};

struct AllianceObject final : ModifierObject, AllianceInterface, GameInterface {
    AllianceObject(Objects& objects, collections::AllianceReference key);
    ObjectTypeId GetTypeId() const override;
    bool Equal(const ModifierObject& other) const override;
    bool IsTemporary() const;
    ObjectInterface* QueryInterface(const ObjectTypeId& type, bool report);
    Game* EditGame() override;
    const Game* GetGame() const override;
    collections::AllianceReference GetAlliance() const override;
private:
    Objects& objects;
    collections::AllianceReference key;
};

} // namespace c6::modifiers::events

#if 0 // XP2 scaffold
// GameEffects::Objects::Alliance
namespace GameEffects::Objects {
class Alliance : public GameEffects::Objects::ModifierObject, public GameEffects::IAllianceInterface, public GameEffects::IGameInterface {
public:
    // XP2 declaration 0x23e7f00
    virtual ~Alliance();  // virtual slot 0
    // XP2 declaration 0x23e81a0
    virtual std::__1::string ToString() const;  // virtual slot 9
    // XP2 declaration 0x23e7f40
    virtual std::__1::string GetTypeName() const;  // virtual slot 8
    // XP2 declaration 0x23e7f80
    virtual std::__1::string GetName() const;  // virtual slot 7
    // XP2 declaration 0x23e8320
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;  // virtual slot 23
private:
    GameEffects::AllianceReference m_Alliance;  // offset 0x108
};
}
#endif // XP2 scaffold
