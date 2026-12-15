#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameCore/Game/Initialization.hpp"

#include <string>

namespace GameEffects::Objects {

struct Game final : ModifierObject, Simulation::Modifiers::Events::GameInterface {
    Game(Simulation::Modifiers::Events::Objects& objects, Simulation::Modifiers::Id subtype, Simulation::Modifiers::Id value);
    Simulation::Modifiers::ObjectTypeId GetTypeId() const override;
    bool Equal(const ModifierObject& other) const override;
    bool IsTemporary() const;
    Simulation::Modifiers::Events::ObjectInterface* QueryInterface(const Simulation::Modifiers::ObjectTypeId& type, bool report);
    Simulation::Modifiers::Events::Game* EditGame() override;
    const Simulation::Modifiers::Events::Game* GetGame() const override;
    Simulation::Modifiers::Object GetPrimaryObject() override;
    Simulation::Modifiers::Id GetGameSubType() const;
    Simulation::Modifiers::Id GetGameSubValue() const;
private:
    Simulation::Modifiers::Events::Objects& objects;
    Simulation::Modifiers::Id subtype, value;

public:
    // XP2 declaration 0x23eb660
    void Destruct();
    // XP2 declaration 0x23eb6c0
    // DWARF: virtual std::__1::string GetTypeName() const;
    std::string GetTypeName() const;
    // XP2 declaration 0x23eb700
    // DWARF: virtual std::__1::string GetName() const;
    std::string GetName() const;
    // XP2 declaration 0x23eb7d0
    // DWARF: virtual std::__1::string ToString() const;
    std::string ToString() const;
    // XP2 declaration 0x23eb810
    bool operator<(const GameEffects::IModifierObject & rhs) const;
};

} // namespace GameEffects::Objects
