#pragma once

#include "xp2/types.hpp"

#include "c6/modifiers/events/effect_owners.hpp"
#include "c6/modifiers/events/interfaces_objects.hpp"
#include "c6/initialization/initialization.hpp"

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

public:
    // XP2 declaration 0x23eb660
    void Destruct();
    // XP2 declaration 0x23eb6c0
    // DWARF: virtual std::__1::string GetTypeName() const;
    ::xp2::Type<"std::__1::string"> GetTypeName() const;
    // XP2 declaration 0x23eb700
    // DWARF: virtual std::__1::string GetName() const;
    ::xp2::Type<"std::__1::string"> GetName() const;
    // XP2 declaration 0x23eb7d0
    // DWARF: virtual std::__1::string ToString() const;
    ::xp2::Type<"std::__1::string"> ToString() const;
    // XP2 declaration 0x23eb810
    bool operator<(const GameEffects::IModifierObject & rhs) const;
};

} // namespace c6::modifiers::events
