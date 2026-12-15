#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/Collections/Diplomatic.hpp"

#include <string>

namespace Simulation::Modifiers::Events {

struct AllianceInterface : ObjectInterface {
    virtual Collections::AllianceReference GetAlliance() const = 0;
};

}

namespace GameEffects::Objects {

struct Alliance final : ModifierObject, Simulation::Modifiers::Events::AllianceInterface, Simulation::Modifiers::Events::GameInterface {
    Alliance(Simulation::Modifiers::Events::Objects& objects, Simulation::Modifiers::Collections::AllianceReference key);
    Simulation::Modifiers::ObjectTypeId GetTypeId() const override;
    bool Equal(const ModifierObject& other) const override;
    bool IsTemporary() const;
    Simulation::Modifiers::Events::ObjectInterface* QueryInterface(const Simulation::Modifiers::ObjectTypeId& type, bool report);
    Simulation::Modifiers::Events::Game* EditGame() override;
    const Simulation::Modifiers::Events::Game* GetGame() const override;
    Simulation::Modifiers::Collections::AllianceReference GetAlliance() const override;
private:
    Simulation::Modifiers::Events::Objects& objects;
    Simulation::Modifiers::Collections::AllianceReference key;

public:
    // XP2 declaration 0x23e7f00
    void Destruct();
    // XP2 declaration 0x23e7f40
    // DWARF: virtual std::__1::string GetTypeName() const;
    std::string GetTypeName() const;
    // XP2 declaration 0x23e7f80
    // DWARF: virtual std::__1::string GetName() const;
    std::string GetName() const;
    // XP2 declaration 0x23e81a0
    // DWARF: virtual std::__1::string ToString() const;
    std::string ToString() const;
    // XP2 declaration 0x23e8320
    bool operator<(const GameEffects::IModifierObject & rhs) const;
};

} // namespace GameEffects::Objects
