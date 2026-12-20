#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameCore/Combat/Results.hpp"

#include <string>

namespace Simulation::Modifiers::Events { struct ObjectStream; }
namespace GameEffects::Objects {

// Linux XP2 RVA 0x2373470
struct UnitDeath final : ModifierObject, IGameInterface, IPlotInterface, IUnitDeathInterface,
        IRandomInterface, Simulation::Modifiers::Events::GameContext {
    UnitDeath(Simulation::Modifiers::Events::Objects& objects, const GameCore::Combat::Results* results, Simulation::Modifiers::Id unique_id);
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
    GameCore::UnitTypes GetVictimUnitType() const override;
    GameCore::PlayerTypes GetVictimPlayerType() const override;
    GameCore::UnitTypes GetKillerUnitType() const override;
    GameCore::DistrictTypes GetKillerDistrictType() const override;
    GameCore::PlayerTypes GetKillerPlayerType() const override;
    Simulation::Modifiers::Id GetTurnOfDeath() const override;
    Simulation::Modifiers::Id GetRandomValue(Simulation::Modifiers::Id index) const override;
private:
    friend Simulation::Modifiers::Events::ObjectStream;
    Simulation::Modifiers::Events::Objects& objects;
    Simulation::Modifiers::Id unique_id;
    Simulation::Modifiers::Id victim_unit = -1, victim_player = -1, killer_player = -1, killer_unit = -1, killer_district = -1;
    Simulation::PlotCoord location = Simulation::PlotCoord::Default();
    Simulation::Modifiers::Id turn = -1;
    std::array<Simulation::Modifiers::Id, 3> rolls{100, 100, 100};

public:
    // XP2 declaration 0x23734b0
    // DWARF: virtual std::__1::string GetTypeName() const;
    std::string GetTypeName() const override;
    // XP2 declaration 0x23734f0
    // DWARF: virtual std::__1::string GetName() const;
    std::string GetName() const override;
    // XP2 declaration 0x2373650
    // DWARF: virtual std::__1::string ToString() const;
    std::string ToString() const;
};

} // namespace GameEffects::Objects

namespace Simulation::Modifiers::Events {

Object MakeObject(Objects& objects, const GameCore::Combat::Results* results, Id unique_id);

} // namespace Simulation::Modifiers::Events
