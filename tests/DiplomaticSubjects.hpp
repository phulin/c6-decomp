#pragma once

#include "GameEffects/Objects/Alliance.hpp"
#include "GameEffects/Objects/Emergency.hpp"

namespace Simulation::Test {

struct AllianceSubject final : GameEffects::Objects::ModifierObject, GameEffects::IAllianceInterface {
    AllianceSubject(int instance, Modifiers::Collections::AllianceReference alliance)
        : ModifierObject{instance}, alliance{alliance} {}

    GameEffects::IModifierObjectInterface* QueryInterface(
            const GameEffects::ModifierObjectInterfaceTypeId& id, bool) override {
        return id == GetInterfaceTypeId() ? static_cast<IAllianceInterface*>(this) : nullptr;
    }
    const GameEffects::AllianceReference GetAlliance() const override {
        ++calls;
        return {GameCore::PlayerTypes(alliance.first), GameCore::PlayerTypes(alliance.second),
                GameCore::AllianceTypes(alliance.type)};
    }

    Modifiers::Collections::AllianceReference alliance;
    mutable int calls = 0;
};

struct EmergencySubject final : GameEffects::Objects::ModifierObject, GameEffects::IEmergencyInterface {
    EmergencySubject(int instance, Congress::EmergencyStore::Key key)
        : ModifierObject{instance}, key{key} {}

    GameEffects::IModifierObjectInterface* QueryInterface(
            const GameEffects::ModifierObjectInterfaceTypeId& id, bool) override {
        return id == GetInterfaceTypeId() ? static_cast<IEmergencyInterface*>(this) : nullptr;
    }
    const GameEffects::EmergencyReference GetEmergency() const override {
        const auto [target, type, start] = key;
        return {GameCore::PlayerTypes(target), GameCore::EmergencyTypes(type), start};
    }

    Congress::EmergencyStore::Key key;
};

} // namespace Simulation::Test
