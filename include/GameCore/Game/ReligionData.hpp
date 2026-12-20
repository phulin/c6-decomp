#pragma once

#include "AutoVariableString.hpp"
#include "Simulation/Religion/Types.hpp"
#include "XP2/Types.hpp"

#include "String/Basic.hpp"
#include <string>
#include <EASTL/vector.h>

namespace GameCore::Game {

// XP2 declaration 0x28c56a0
// XP2 declaration 0x2a19de0
// XP2 declaration 0x2a1b070
// The compiler supplies destruction and both assignments in member order.
// Linux XP2 RVA 0x28c56a0
// Linux XP2 RVA 0x2a19de0
// Linux XP2 RVA 0x2a1b070
struct ReligionData {
    Simulation::Religion::Id type = Simulation::Religion::none;
    Simulation::Religion::Id founder = Simulation::Religion::none;
    Simulation::PlotCoord holy_city = Simulation::PlotCoord::Default();
    bool awards_envoy = false;
    Simulation::Religion::Id founded_turn = Simulation::Religion::none;
    String::Basic custom_name{};
    BeliefList beliefs{};
    ReligiousBuildingList enabled_buildings{};
    ReligiousUnitList enabled_units{};

    Simulation::Religion::Id anyone_condemns_favor = 0;
    bool condemn_prohibited = false;
    bool auto_spreads = false;
    Simulation::Religion::Id envoy_pressure = 0;

    [[nodiscard]] static ReligionData Default();
    [[nodiscard]] static ReligionData Founded(Simulation::Religion::Id type, Simulation::Religion::Id founder, bool pantheon, Simulation::Religion::Id turn);
    [[nodiscard]] static ReligionData Copy(const ReligionData&);
    [[nodiscard]] static ReligionData Move(ReligionData&&);
    void SetAwardsEnvoyReligiousPressure(Simulation::Religion::Id delta);
    [[nodiscard]] Simulation::Religion::Id GetAwardsEnvoyReligiousPressure() const;
    [[nodiscard]] bool IsAutoSpreadsToNewCities() const;
    void SetAutoSpreadsToNewCities(bool);
    [[nodiscard]] bool IsAwardsEnvoy() const;
    void SetAwardsEnvoy(bool);
    [[nodiscard]] bool IsAnyoneCondemns() const;
    [[nodiscard]] Simulation::Religion::Id GetAnyoneCondemnsFavor() const;
    void ChangeAnyoneCondemnsFavor(Simulation::Religion::Id);
    [[nodiscard]] bool IsCondemnProhibited() const;
    void SetCondemnProhibited(bool);
    void SetCustomName(std::string name);
    [[nodiscard]] bool HasBelief(std::uint32_t index_or_hash, const Simulation::Religion::BeliefDefinitions&) const;
    [[nodiscard]] Simulation::Religion::Id GetNumBeliefs() const;

    // XP2 declaration 0x2a159f0
    String::Basic GetName() const;
    // XP2 declaration 0x2a15b00
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::Game
