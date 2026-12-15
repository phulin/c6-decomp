#pragma once

#include "GameCore/PlotCoord.hpp"
#include "XP2/Types.hpp"

#include <cstdint>
#include <string>
#include <vector>

class AutoVariableString;
namespace Simulation::World { struct RandomEvents; }
namespace Simulation::RandomEvents { struct Manager; }

namespace Simulation::World {

using Id = std::int32_t;

struct Effects;

struct Eruption {
    Id start, duration, severity;
    bool operator==(const Eruption&) const = default;
};

} // namespace Simulation::World

namespace GameCore::Map::Feature {

struct Volcano {
    // Linux XP2 RVA 0x2dd9250
    Volcano() = default;
    // Linux XP2 RVA 0x2de2bf0
    Volcano(const Volcano&) = default;
    // Linux XP2 RVA 0x2ddcd40
    Volcano(Volcano&&) noexcept = default;
    Volcano& operator=(const Volcano&) = default;
    Volcano& operator=(Volcano&&) noexcept = default;

    Simulation::World::Id type = -1;
    Simulation::World::Id plot = -1;
    std::int32_t active_since = -1;
    std::vector<Simulation::World::Id> affected_plots{};
    std::vector<Simulation::World::Eruption> eruptions{};
    std::uint32_t discovering_civ = 0;
    std::vector<Simulation::World::Id> periods_q8{}, chances_q8{};
    std::string custom_name{};

    Volcano(Simulation::World::Id kind, Simulation::World::Id center, Simulation::World::Id active = -1, std::vector<Simulation::World::Id> plots = {},
            std::vector<Simulation::World::Eruption> history = {}, std::uint32_t civ = 0,
            std::vector<Simulation::World::Id> periods = {}, std::vector<Simulation::World::Id> chances = {});

    [[nodiscard]] bool IsNaturalWonder() const;
    void StoreVolcanoData(const GameCore::Map::IInstance&, const Simulation::World::RandomEvents&, const Simulation::RandomEvents::Manager&);
    [[nodiscard]] const std::vector<Simulation::World::Id>& GetEruptionPeriods() const;

    [[nodiscard]] bool IsActive() const noexcept;
    [[nodiscard]] const std::vector<Simulation::World::Id>& GetAffectedPlots() const;
    [[nodiscard]] Simulation::World::Id GetEruptions(Simulation::World::Id severity) const;
    [[nodiscard]] bool IsErupting(Simulation::World::Id turn, Simulation::World::Id* severity = nullptr, Simulation::World::Id* remaining = nullptr) const;
    void SetErupting(const Simulation::World::Eruption& eruption, const Manager& manager);
    void DoTurn(Simulation::World::Id turn, const Manager& manager);

public:
    // XP2 declaration 0x2dd9430
    // XP2 declaration 0x2dd9a20
    void Destruct();
    // XP2 declaration 0x2dd9940
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2ddd1c0
    GameCore::Map::Feature::Volcano & Assign(GameCore::Map::Feature::Volcano &&);
    // XP2 declaration 0x2de2e00
    GameCore::Map::Feature::Volcano & Assign(const GameCore::Map::Feature::Volcano &);
};

struct NaturalWonderVolcano {
    // Linux XP2 RVA 0x2dd9760
    NaturalWonderVolcano() = default;
    // Linux XP2 RVA 0x2de2640
    NaturalWonderVolcano(const NaturalWonderVolcano&) = default;
    // Linux XP2 RVA 0x2dde5f0
    NaturalWonderVolcano(NaturalWonderVolcano&&) noexcept = default;
    NaturalWonderVolcano& operator=(const NaturalWonderVolcano&) = default;
    NaturalWonderVolcano& operator=(NaturalWonderVolcano&&) noexcept = default;

    Simulation::World::Id feature = -1;
    std::vector<Simulation::World::Id> plots{};
    std::vector<Simulation::World::Eruption> eruptions{};

    NaturalWonderVolcano(Simulation::World::Id kind, std::vector<Simulation::World::Id> tiles = {}, std::vector<Simulation::World::Eruption> history = {});

    [[nodiscard]] bool IsNaturalWonder() const;

    [[nodiscard]] bool IsActive() const noexcept;
    [[nodiscard]] Simulation::World::Id GetEruptions(Simulation::World::Id severity) const;
    [[nodiscard]] bool IsErupting(Simulation::World::Id turn, Simulation::World::Id* severity = nullptr, Simulation::World::Id* remaining = nullptr) const;
    void SetErupting(const Simulation::World::Eruption& eruption, const Manager& manager);
    void DoTurn(Simulation::World::Id turn, const Manager& manager);

public:
    // XP2 declaration 0x2dd9810
    // XP2 declaration 0x2dd9a60
    void Destruct();
    // XP2 declaration 0x2dd99d0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2dde7a0
    GameCore::Map::Feature::NaturalWonderVolcano & Assign(GameCore::Map::Feature::NaturalWonderVolcano &&);
    // XP2 declaration 0x2de22d0
    GameCore::Map::Feature::NaturalWonderVolcano & Assign(const GameCore::Map::Feature::NaturalWonderVolcano &);
};

} // namespace GameCore::Map::Feature

namespace Simulation::World {

struct Volcanoes {
    std::vector<GameCore::Map::Feature::Volcano> normal;
    std::vector<GameCore::Map::Feature::NaturalWonderVolcano> wonders;

    [[nodiscard]] const GameCore::Map::Feature::Volcano* GetVolcano(Id type) const;
    [[nodiscard]] Id GetVolcanoTypeAtIndex(std::uint32_t index) const;
    [[nodiscard]] std::vector<Id> GetVolcanosEffecting(Id plot) const;
    [[nodiscard]] Id GetVolcanicPeriod(Id plot, Id minimum_severity) const; // Q8
    [[nodiscard]] std::uint32_t GetNumVolcanoes() const;
    [[nodiscard]] std::uint32_t GetNumNaturalWonderVolcanoes() const;
    [[nodiscard]] std::uint32_t GetTotalVolcanoes() const;
    [[nodiscard]] std::int32_t GetNumNormalVolcanoes(bool named_only) const noexcept;
    [[nodiscard]] std::int32_t GetNumActiveVolcanoes() const noexcept;
    [[nodiscard]] std::int32_t GetPercentVolcanoesActive() const noexcept;
    void SetVolcanoActive(bool named_only, std::int32_t turn, GameCore::Random& gameplay, Effects& effects);
    void SetVolcanoInactive(bool named_only, GameCore::Random& gameplay, Effects& effects);

    [[nodiscard]] PlotCoord GetVolcanoLocation(Id type, const GameCore::Map::IInstance& map) const;
    [[nodiscard]] const std::vector<Id>& GetNaturalWonderVolcanoLocation(Id feature) const;
    [[nodiscard]] Id GetNumEruptions() const;
    [[nodiscard]] Id GetNumNaturalWondersEruptions() const;
    [[nodiscard]] static Id GetDefaultEruptionDuration(Id severity);
    void MarkErupted(Id type, Id severity, Id turn, const GameCore::Map::Feature::Manager& manager);
    void MarkEruptedNaturalWonder(Id feature, Id severity, Id turn,
        const GameCore::Map::Feature::Manager& manager);
};

} // namespace Simulation::World
