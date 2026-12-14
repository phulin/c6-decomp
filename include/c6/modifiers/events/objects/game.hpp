#pragma once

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
};

} // namespace c6::modifiers::events
