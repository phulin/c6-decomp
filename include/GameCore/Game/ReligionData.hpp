#pragma once

#include "AutoVariableString.hpp"
#include "Simulation/Religion/Types.hpp"
#include "XP2/Types.hpp"

#include <string>
#include <vector>

namespace GameCore::Game {

struct ReligionData {
    Simulation::Religion::Id type = Simulation::Religion::none;
    Simulation::Religion::Id founder = Simulation::Religion::none;
    Simulation::PlotCoord holy_city = Simulation::PlotCoord::Default();
    bool awards_envoy = false;
    Simulation::Religion::Id founded_turn = Simulation::Religion::none;
    std::string custom_name{};
    std::vector<Simulation::Religion::Id> beliefs{};
    std::vector<Simulation::Religion::Id> enabled_buildings{};

    Simulation::Religion::Id anyone_condemns_favor = 0;
    bool condemn_prohibited = false;
    bool auto_spreads = false;
    std::vector<Simulation::Religion::Id> enabled_units{};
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

public:
    // XP2 declaration 0x28c56a0
    void Destruct();
    // XP2 declaration 0x2a159f0
    String::Basic GetName() const;
    // XP2 declaration 0x2a15b00
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2a19de0
    GameCore::Game::ReligionData & Assign(GameCore::Game::ReligionData &&);
    // XP2 declaration 0x2a1b070
    GameCore::Game::ReligionData & Assign(const GameCore::Game::ReligionData &);
};

} // namespace GameCore::Game
