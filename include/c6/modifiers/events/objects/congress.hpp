#pragma once

#include "c6/modifiers/events/effect_owners.hpp"
#include "c6/modifiers/events/interfaces_objects.hpp"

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
