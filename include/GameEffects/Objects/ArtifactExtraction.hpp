#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"

#include <string>

namespace Simulation::Modifiers::Events { struct ObjectStream; }
namespace GameEffects::Objects {

struct ArtifactExtraction final : ModifierObject, Simulation::Modifiers::Events::PlotInterface, Simulation::Modifiers::Events::GameInterface, Simulation::Modifiers::Events::RandomInterface {
    ArtifactExtraction(Simulation::Modifiers::Events::Objects& objects, Simulation::PlotCoord location, Simulation::Modifiers::Id turn);
    Simulation::Modifiers::ObjectTypeId GetTypeId() const override;
    Simulation::Modifiers::Events::ObjectInterface* QueryInterface(const Simulation::Modifiers::ObjectTypeId& type, bool report);
    bool IsTemporary() const;
    bool Less(const ModifierObject& other) const override;
    bool Equal(const ModifierObject& other) const override;
    Simulation::Modifiers::Events::Game* EditGame() override;
    const Simulation::Modifiers::Events::Game* GetGame() const override;
    const GameCore::Map::IInstance::Plot* GetPlot() const override;
    Simulation::Modifiers::Id GetPlotIndex() const override;
    Simulation::PlotCoord GetPlotLocation() const override;
    bool IsFixedLocation() const;
    Simulation::Modifiers::Id GetRandomValue(Simulation::Modifiers::Id index) const override;
private:
    friend Simulation::Modifiers::Events::ObjectStream;
    Simulation::Modifiers::Events::Objects& objects;
    Simulation::PlotCoord location;
    Simulation::Modifiers::Id turn, roll;

public:
    // XP2 declaration 0x23724a0
    void Destruct();
    // XP2 declaration 0x23724e0
    // DWARF: virtual std::__1::string GetTypeName() const;
    std::string GetTypeName() const;
    // XP2 declaration 0x2372520
    // DWARF: virtual std::__1::string GetName() const;
    std::string GetName() const;
    // XP2 declaration 0x2372650
    // DWARF: virtual std::__1::string ToString() const;
    std::string ToString() const;
};

} // namespace GameEffects::Objects

namespace Simulation::Modifiers::Events {

Object MakeObject(Objects& objects, PlotCoord location, Id turn);

} // namespace Simulation::Modifiers::Events
