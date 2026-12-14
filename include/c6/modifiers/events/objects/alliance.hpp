#pragma once

#include "xp2/types.hpp"

#include "c6/modifiers/events/effect_owners.hpp"
#include "c6/modifiers/events/interfaces_objects.hpp"
#include "c6/modifiers/collections/diplomatic.hpp"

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

public:
    // XP2 declaration 0x23e7f00
    void Destruct();
    // XP2 declaration 0x23e7f40
    // DWARF: virtual std::__1::string GetTypeName() const;
    ::xp2::Type<"std::__1::string"> GetTypeName() const;
    // XP2 declaration 0x23e7f80
    // DWARF: virtual std::__1::string GetName() const;
    ::xp2::Type<"std::__1::string"> GetName() const;
    // XP2 declaration 0x23e81a0
    // DWARF: virtual std::__1::string ToString() const;
    ::xp2::Type<"std::__1::string"> ToString() const;
    // XP2 declaration 0x23e8320
    bool operator<(const GameEffects::IModifierObject & rhs) const;
};

} // namespace c6::modifiers::events
