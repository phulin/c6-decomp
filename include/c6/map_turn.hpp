#pragma once

#include "c6/components/game_components.hpp"
#include "c6/rivers.hpp"

#include <cstdint>
#include <functional>
#include <string>
#include <utility>
#include <vector>

namespace c6 {
namespace world { struct Volcanoes; }

namespace map_turn {

struct FeatureManager {
    static void RegisterComponent(components::Map&, const char*, components::MapFactory);
    static const FeatureManager* Get(const components::Game&);
    static FeatureManager* Edit(components::Game&);

    explicit FeatureManager(const plot_yield::Rules&);
    static constexpr std::uint32_t natural_wonder_flag = 0x80000000u;
    const plot_yield::Rules& rules;
    std::vector<Id> susceptible{};
    Reports reports{};
    bool generating = false;

    void DoTurn(Id turn, world::Volcanoes& volcanoes);
    void UpdateVolcanoes(Id turn, world::Volcanoes& volcanoes) const;
    void CalculateSusceptibleTiles(const world::Volcanoes& volcanoes);
    [[nodiscard]] std::vector<Id> GetAffectedNaturalWonderPlots(
        Id feature, const world::Volcanoes& volcanoes) const;
    void GetEruptionSusceptibleTiles(Id player, std::vector<Id>& out,
        const std::function<bool(Id, Id)>& is_revealed) const;

};

} // namespace map_turn

namespace world {

using Id = std::int32_t;

struct Effects;

struct Eruption {
    Id start, duration, severity;
    bool operator==(const Eruption&) const = default;
};

struct Volcano {
    // Linux XP2 RVA 0x2dd9250
    Volcano() = default;
    // Linux XP2 RVA 0x2de2bf0
    Volcano(const Volcano&) = default;
    // Linux XP2 RVA 0x2ddcd40
    Volcano(Volcano&&) noexcept = default;
    Volcano& operator=(const Volcano&) = default;
    Volcano& operator=(Volcano&&) noexcept = default;

    Id type = -1;
    Id plot = -1;
    std::int32_t active_since = -1;
    std::vector<Id> affected_plots{};
    std::vector<Eruption> eruptions{};
    std::uint32_t discovering_civ = 0;
    std::vector<Id> periods_q8{}, chances_q8{};
    std::string custom_name{};

    Volcano(Id kind, Id center, Id active = -1, std::vector<Id> plots = {},
            std::vector<Eruption> history = {}, std::uint32_t civ = 0,
            std::vector<Id> periods = {}, std::vector<Id> chances = {})
        : type(kind), plot(center), active_since(active), affected_plots(std::move(plots)),
          eruptions(std::move(history)), discovering_civ(civ), periods_q8(std::move(periods)),
          chances_q8(std::move(chances)) {}

    [[nodiscard]] bool IsNaturalWonder() const;
    void StoreVolcanoData(const Map&, const RandomEvents&, const random_events::Manager&);
    [[nodiscard]] const std::vector<Id>& GetEruptionPeriods() const;

    [[nodiscard]] bool IsActive() const noexcept;
    [[nodiscard]] const std::vector<Id>& GetAffectedPlots() const;
    [[nodiscard]] Id GetEruptions(Id severity) const;
    [[nodiscard]] bool IsErupting(Id turn, Id* severity = nullptr, Id* remaining = nullptr) const;
    void SetErupting(const Eruption& eruption, const map_turn::FeatureManager& manager);
    void DoTurn(Id turn, const map_turn::FeatureManager& manager);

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

    Id feature = -1;
    std::vector<Id> plots{};
    std::vector<Eruption> eruptions{};

    NaturalWonderVolcano(Id kind, std::vector<Id> tiles = {}, std::vector<Eruption> history = {})
        : feature(kind), plots(std::move(tiles)), eruptions(std::move(history)) {}

    [[nodiscard]] bool IsNaturalWonder() const;

    [[nodiscard]] bool IsActive() const noexcept;
    [[nodiscard]] Id GetEruptions(Id severity) const;
    [[nodiscard]] bool IsErupting(Id turn, Id* severity = nullptr, Id* remaining = nullptr) const;
    void SetErupting(const Eruption& eruption, const map_turn::FeatureManager& manager);
    void DoTurn(Id turn, const map_turn::FeatureManager& manager);

};

struct Volcanoes {
    std::vector<Volcano> normal;
    std::vector<NaturalWonderVolcano> wonders;

    [[nodiscard]] const Volcano* GetVolcano(Id type) const;
    [[nodiscard]] Id GetVolcanoTypeAtIndex(std::uint32_t index) const;
    [[nodiscard]] std::vector<Id> GetVolcanosEffecting(Id plot) const;
    [[nodiscard]] Id GetVolcanicPeriod(Id plot, Id minimum_severity) const; // Q8
    [[nodiscard]] std::uint32_t GetNumVolcanoes() const;
    [[nodiscard]] std::uint32_t GetNumNaturalWonderVolcanoes() const;
    [[nodiscard]] std::uint32_t GetTotalVolcanoes() const;
    [[nodiscard]] std::int32_t GetNumNormalVolcanoes(bool named_only) const noexcept;
    [[nodiscard]] std::int32_t GetNumActiveVolcanoes() const noexcept;
    [[nodiscard]] std::int32_t GetPercentVolcanoesActive() const noexcept;
    void SetVolcanoActive(bool named_only, std::int32_t turn, Random& gameplay, Effects& effects);
    void SetVolcanoInactive(bool named_only, Random& gameplay, Effects& effects);

    [[nodiscard]] PlotCoord GetVolcanoLocation(Id type, const Map& map) const;
    [[nodiscard]] const std::vector<Id>& GetNaturalWonderVolcanoLocation(Id feature) const;
    [[nodiscard]] Id GetNumEruptions() const;
    [[nodiscard]] Id GetNumNaturalWondersEruptions() const;
    [[nodiscard]] static Id GetDefaultEruptionDuration(Id severity);
    void MarkErupted(Id type, Id severity, Id turn, const map_turn::FeatureManager& manager);
    void MarkEruptedNaturalWonder(Id feature, Id severity, Id turn,
        const map_turn::FeatureManager& manager);
};

} // namespace world
} // namespace c6
