#pragma once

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
};

} // namespace c6::modifiers::events
