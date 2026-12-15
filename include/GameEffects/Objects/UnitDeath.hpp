#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameCore/Combat/Results.hpp"

#include <string>

namespace Simulation::Modifiers::Events { struct ObjectStream; }
namespace Simulation::Modifiers::Events {

struct UnitDeathInterface : ObjectInterface {
    virtual Id GetVictimUnitType() const = 0;
    virtual Id GetVictimPlayerType() const = 0;
    virtual Id GetKillerUnitType() const = 0;
    virtual Id GetKillerDistrictType() const = 0;
    virtual Id GetKillerPlayerType() const = 0;
    virtual Id GetTurnOfDeath() const = 0;
};

}

namespace GameEffects::Objects {

struct UnitDeath final : ModifierObject, Simulation::Modifiers::Events::PlotInterface, Simulation::Modifiers::Events::GameInterface, Simulation::Modifiers::Events::UnitDeathInterface, Simulation::Modifiers::Events::RandomInterface {
    UnitDeath(Simulation::Modifiers::Events::Objects& objects, const GameCore::Combat::Results* results, Simulation::Modifiers::Id unique_id);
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
    Simulation::Modifiers::Id GetVictimUnitType() const override;
    Simulation::Modifiers::Id GetVictimPlayerType() const override;
    Simulation::Modifiers::Id GetKillerUnitType() const override;
    Simulation::Modifiers::Id GetKillerDistrictType() const override;
    Simulation::Modifiers::Id GetKillerPlayerType() const override;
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
    // XP2 declaration 0x2373470
    void Destruct();
    // XP2 declaration 0x23734b0
    // DWARF: virtual std::__1::string GetTypeName() const;
    std::string GetTypeName() const;
    // XP2 declaration 0x23734f0
    // DWARF: virtual std::__1::string GetName() const;
    std::string GetName() const;
    // XP2 declaration 0x2373650
    // DWARF: virtual std::__1::string ToString() const;
    std::string ToString() const;
};

} // namespace GameEffects::Objects

namespace Simulation::Modifiers::Events {

Object MakeObject(Objects& objects, const GameCore::Combat::Results* results, Id unique_id);

} // namespace Simulation::Modifiers::Events
