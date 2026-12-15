#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameCore/Combat/Results.hpp"

#include <string>

namespace Simulation::Requirements { struct CombatConditions; }

namespace Simulation::Modifiers::Events {

struct CombatResultsInterface : ObjectInterface {
    virtual const GameCore::Combat::Results* GetCombatResults() const = 0;
};

}

namespace GameEffects::Objects {

// The caller keeps the combat record alive for the lifetime of the temporary object.
struct CombatResults final : ModifierObject, Simulation::Modifiers::Events::CombatResultsInterface, Simulation::Modifiers::Events::PlotInterface, Simulation::Modifiers::Events::RandomInterface {
    CombatResults(Simulation::Modifiers::Events::Objects& objects, const GameCore::Combat::Results* results);
    Simulation::Modifiers::ObjectTypeId GetTypeId() const override;
    Simulation::Modifiers::Events::ObjectInterface* QueryInterface(const Simulation::Modifiers::ObjectTypeId& type, bool report);
    bool IsTemporary() const;
    bool Less(const ModifierObject& other) const override;
    bool Equal(const ModifierObject& other) const override;
    const GameCore::Combat::Results* GetCombatResults() const override;
    const GameCore::Map::IInstance::Plot* GetPlot() const override;
    Simulation::Modifiers::Id GetPlotIndex() const override;
    Simulation::PlotCoord GetPlotLocation() const override;
    bool IsFixedLocation() const;
    Simulation::Modifiers::Id GetRandomValue(Simulation::Modifiers::Id index) const override;
private:
    Simulation::Modifiers::Events::Objects& objects;
    const GameCore::Combat::Results* results;
    std::array<Simulation::Modifiers::Id, 3> rolls;

public:
    // XP2 declaration 0x2372c40
    void Destruct();
    // XP2 declaration 0x2372c80
    // DWARF: virtual std::__1::string GetTypeName() const;
    std::string GetTypeName() const;
    // XP2 declaration 0x2372cc0
    // DWARF: virtual std::__1::string GetName() const;
    std::string GetName() const;
    // XP2 declaration 0x2372df0
    // DWARF: virtual std::__1::string ToString() const;
    std::string ToString() const;
};

} // namespace GameEffects::Objects

namespace Simulation::Modifiers::Events {

Object MakeObject(Objects& objects, const GameCore::Combat::Results* results);
void BindCombatResults(Objects&, Requirements::CombatConditions&);

} // namespace Simulation::Modifiers::Events
