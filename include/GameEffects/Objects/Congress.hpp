#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"

#include <string>

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23e9a00
struct Congress final : ModifierObject, IGameInterface, Simulation::Modifiers::Events::GameContext {
    explicit Congress(Simulation::Modifiers::Events::Objects& objects);
    Simulation::Modifiers::ObjectTypeId GetTypeId() const override;
    bool Equal(const ModifierObject& other) const override;
    bool IsTemporary() const;
    Simulation::Modifiers::Events::ObjectInterface* QueryInterface(const Simulation::Modifiers::ObjectTypeId& type, bool report) override;
    GameCore::Game::Instance* EditGame() override;
    const GameCore::Game::Instance* GetGame() const override;
    Simulation::Initialization::Initializer* GetInitializer() const override;
private:
    Simulation::Modifiers::Events::Objects& objects;

public:
    // XP2 declaration 0x23e9a40
    // DWARF: virtual std::__1::string GetTypeName() const;
    std::string GetTypeName() const override;
    // XP2 declaration 0x23e9a80
    // DWARF: virtual std::__1::string GetName() const;
    std::string GetName() const override;
    // XP2 declaration 0x23e9b50
    // DWARF: virtual std::__1::string ToString() const;
    std::string ToString() const;
    // XP2 declaration 0x23e9ca0
    bool operator<(const GameEffects::IModifierObject & rhs) const override;
};

} // namespace GameEffects::Objects
