#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"

#include <string>

namespace Simulation::Modifiers::Events { struct ObjectStream; }
namespace GameEffects::Objects {

// Linux XP2 RVA 0x23724a0
struct ArtifactExtraction final : ModifierObject, IGameInterface, IPlotInterface, IRandomInterface,
        Simulation::Modifiers::Events::GameContext {
    ArtifactExtraction(Simulation::Modifiers::Events::Objects& objects, Simulation::PlotCoord location, Simulation::Modifiers::Id turn);
    Simulation::Modifiers::ObjectTypeId GetTypeId() const override;
    Simulation::Modifiers::Events::ObjectInterface* QueryInterface(const Simulation::Modifiers::ObjectTypeId& type, bool report) override;
    bool IsTemporary() const;
    bool operator<(const GameEffects::IModifierObject& other) const override;
    bool Equal(const ModifierObject& other) const override;
    GameCore::Game::Instance* EditGame() override;
    const GameCore::Game::Instance* GetGame() const override;
    Simulation::Initialization::Initializer* GetInitializer() const override;
    GameEffects::PlotReference GetPlot() const override;
    const GameCore::Map::IInstance::Plot* GeometryPlot() const;
    Simulation::Modifiers::Id GetPlotIndex() const override;
    Simulation::PlotCoord GetPlotLocation() const override;
    bool IsFixedLocation() const override;
    Simulation::Modifiers::Id GetRandomValue(Simulation::Modifiers::Id index) const override;
private:
    friend Simulation::Modifiers::Events::ObjectStream;
    Simulation::Modifiers::Events::Objects& objects;
    Simulation::PlotCoord location;
    Simulation::Modifiers::Id turn, roll;

public:
    // XP2 declaration 0x23724e0
    // DWARF: virtual std::__1::string GetTypeName() const;
    std::string GetTypeName() const override;
    // XP2 declaration 0x2372520
    // DWARF: virtual std::__1::string GetName() const;
    std::string GetName() const override;
    // XP2 declaration 0x2372650
    // DWARF: virtual std::__1::string ToString() const;
    std::string ToString() const;
};

} // namespace GameEffects::Objects

namespace Simulation::Modifiers::Events {

Object MakeObject(Objects& objects, PlotCoord location, Id turn);

} // namespace Simulation::Modifiers::Events
