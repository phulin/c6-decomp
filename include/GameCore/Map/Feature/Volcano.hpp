#pragma once

#include "GameCore/Map/Feature/Eruption.hpp"
#include "GameCore/Map/Feature/IVolcano.hpp"
#include "GameCore/PlotCoord.hpp"
#include "String/Basic.hpp"
#include <EASTL/vector.h>
#include "XP2/Types.hpp"

#include <cstdint>
#include <vector>

class AutoVariableString;
namespace Simulation::World { struct RandomEvents; }
namespace Simulation::RandomEvents { struct Manager; }

namespace Simulation::World {

using Id = std::int32_t;

struct Effects;

using Eruption = GameCore::Map::Feature::Eruption;

} // namespace Simulation::World

namespace GameCore::Map::Feature {

struct Volcano : IVolcano {
    // Linux XP2 RVA 0x2dd9250
    Volcano() = default;
    // Linux XP2 RVA 0x2de2bf0
    Volcano(const Volcano&) = default;
    // Linux XP2 RVA 0x2ddcd40
    Volcano(Volcano&&) noexcept = default;
    Volcano& operator=(const Volcano&);
    Volcano& operator=(Volcano&&) noexcept;
    ~Volcano() override;

    NamedVolcanoTypes type{-1};
    int plot = -1;
    unsigned discovering_civ = 0;
    int active_since = -1;
    String::Basic custom_name;
    eastl::vector<Eruption> eruptions;
    PlotIndexVector affected_plots;
    eastl::vector<FixedPointT<8>> periods_q8, chances_q8;

    Volcano(Simulation::World::Id kind, Simulation::World::Id center, Simulation::World::Id active = -1, std::vector<Simulation::World::Id> plots = {},
            std::vector<Simulation::World::Eruption> history = {}, std::uint32_t civ = 0,
            std::vector<Simulation::World::Id> periods = {}, std::vector<Simulation::World::Id> chances = {});

    [[nodiscard]] bool IsNaturalWonder() const override;
    void StoreVolcanoData(const GameCore::Map::IInstance&, const Simulation::World::RandomEvents&, const Simulation::RandomEvents::Manager&);
    [[nodiscard]] const eastl::vector<FixedPointT<8>>& GetEruptionPeriods() const;

    [[nodiscard]] bool IsActive() const noexcept override;
    [[nodiscard]] const PlotIndexVector& GetAffectedPlots() const;
    [[nodiscard]] Simulation::World::Id GetEruptions(Simulation::World::Id severity) const override;
    [[nodiscard]] bool IsErupting(Simulation::World::Id turn, Simulation::World::Id* severity = nullptr, Simulation::World::Id* remaining = nullptr) const override;
    void SetErupting(const Simulation::World::Eruption& eruption, const Manager& manager);
    void DoTurn(Simulation::World::Id turn, const Manager& manager);

    // XP2 declaration 0x2dd9940
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

struct NaturalWonderVolcano : IVolcano {
    // Linux XP2 RVA 0x2dd9760
    NaturalWonderVolcano() = default;
    // Linux XP2 RVA 0x2de2640
    NaturalWonderVolcano(const NaturalWonderVolcano&) = default;
    // Linux XP2 RVA 0x2dde5f0
    NaturalWonderVolcano(NaturalWonderVolcano&&) noexcept = default;
    NaturalWonderVolcano& operator=(const NaturalWonderVolcano&);
    NaturalWonderVolcano& operator=(NaturalWonderVolcano&&) noexcept;
    ~NaturalWonderVolcano() override;

    FeatureTypes feature{-1};
    PlotIndexVector plots;
    eastl::vector<Eruption> eruptions;

    NaturalWonderVolcano(Simulation::World::Id kind, std::vector<Simulation::World::Id> tiles = {}, std::vector<Simulation::World::Eruption> history = {});

    [[nodiscard]] bool IsNaturalWonder() const override;

    [[nodiscard]] bool IsActive() const noexcept override;
    [[nodiscard]] Simulation::World::Id GetEruptions(Simulation::World::Id severity) const override;
    [[nodiscard]] bool IsErupting(Simulation::World::Id turn, Simulation::World::Id* severity = nullptr, Simulation::World::Id* remaining = nullptr) const override;
    void SetErupting(const Simulation::World::Eruption& eruption, const Manager& manager);
    void DoTurn(Simulation::World::Id turn, const Manager& manager);

    // XP2 declaration 0x2dd99d0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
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
    [[nodiscard]] const GameCore::Map::Feature::PlotIndexVector& GetNaturalWonderVolcanoLocation(Id feature) const;
    [[nodiscard]] Id GetNumEruptions() const;
    [[nodiscard]] Id GetNumNaturalWondersEruptions() const;
    [[nodiscard]] static Id GetDefaultEruptionDuration(Id severity);
    void MarkErupted(Id type, Id severity, Id turn, const GameCore::Map::Feature::Manager& manager);
    void MarkEruptedNaturalWonder(Id feature, Id severity, Id turn,
        const GameCore::Map::Feature::Manager& manager);
};

} // namespace Simulation::World
