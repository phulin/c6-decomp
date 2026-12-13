#pragma once

#include "c6/geometry.hpp"

#include <cstdint>
#include <functional>
#include <optional>
#include <span>
#include <vector>

namespace c6 {
class Random;
namespace plot_yield { struct Rules; struct River; struct Flood; }
namespace world { struct Volcanoes; }
namespace disaster_damage { struct Manager; }

namespace map_turn {

using Id = std::int32_t;

struct Report {
    enum class Type : std::uint32_t { eruption = 0x280f6a6f, flood = 0x1c8fa8d7 };
    Type type;
    PlotCoord location;
    bool active;
    Id revealed_state;
    std::optional<bool> prevented{}; // Only present for the start of a flood.
    bool operator==(const Report&) const = default;
};

struct Reports {
    // A subscriber requires the local observer's visibility lookup.
    std::function<Id(Id player, Id plot)> revealed_state{};
    std::function<void(const Report&)> send{};
};

struct FeatureManager {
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

struct RiverDataModel {
    std::span<plot_yield::River* const> rivers;
    std::span<const std::vector<Id>> plot_river_ids{};
    [[nodiscard]] const plot_yield::River* GetRiverByID(Id id) const;
    [[nodiscard]] std::vector<Id> GetRiverTypes(Id plot) const;
    [[nodiscard]] const plot_yield::River* GetRiver(Id type) const;
    [[nodiscard]] PlotCoord GetFloodplainLocation(Id type, const Map& map) const;
    [[nodiscard]] Id GetNumFloods() const;
    [[nodiscard]] const plot_yield::River* GetRiverInstanceForFloodplain(Id plot) const;
    [[nodiscard]] Id GetRiverForFloodplain(Id plot) const;
    [[nodiscard]] bool CanBeFlooded(Id plot) const;
    [[nodiscard]] Id GetRiverEdgesAtPlot(Id plot) const;
    [[nodiscard]] bool HasDistrictOnFloodplain(const plot_yield::Rules&, Id district, Id river,
        bool operational, Id player, Id& owner) const;
    [[nodiscard]] bool IsFlooded(Id plot, Id turn, plot_yield::Flood* out = nullptr) const;
};

struct RiverManager {
    const plot_yield::Rules& rules;
    // Same instances as Plot::floodplain_river, in river model order.
    std::vector<plot_yield::River*> rivers{};
    Reports reports{};
    bool generating = false;

    // Ordered instance IDs from the initialized river model, indexed by plot.
    std::vector<std::vector<Id>> plot_river_ids{};

    void DoTurn(Id turn);
    void UpdateFloods(Id turn);
    [[nodiscard]] std::vector<Id> GetRiverTypes(Id plot) const;
    void DamageAllStructures(Id type, disaster_damage::Manager&) const;
    [[nodiscard]] const plot_yield::River* GetRiver(Id type) const;
    [[nodiscard]] Id GetRiverForFloodplain(Id plot) const;
    [[nodiscard]] Id GetRiverEdgesAtPlot(Id plot) const;
    [[nodiscard]] bool HasDistrictOnFloodplain(Id district, Id river, bool operational, Id player, Id& owner) const;
    [[nodiscard]] PlotCoord GetFloodplainLocation(Id type) const;
    [[nodiscard]] Id GetNumFloods() const;
    [[nodiscard]] static Id GetDefaultFloodDuration(Id severity);
    void MarkFlooded(Id type, Id severity, Id turn, bool prevented);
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
    Id type;
    Id plot;
    std::int32_t active_since = -1;
    std::vector<Id> affected_plots{};
    std::vector<Eruption> eruptions{};

    [[nodiscard]] bool IsActive() const noexcept;
    [[nodiscard]] const std::vector<Id>& GetAffectedPlots() const;
    [[nodiscard]] Id GetEruptions(Id severity) const;
    [[nodiscard]] bool IsErupting(Id turn, Id* severity = nullptr, Id* remaining = nullptr) const;
    void SetErupting(const Eruption& eruption, const map_turn::FeatureManager& manager);
    void DoTurn(Id turn, const map_turn::FeatureManager& manager);
};

struct NaturalWonderVolcano {
    Id feature;
    std::vector<Id> plots{};
    std::vector<Eruption> eruptions{};

    [[nodiscard]] bool IsActive() const noexcept;
    [[nodiscard]] Id GetEruptions(Id severity) const;
    [[nodiscard]] bool IsErupting(Id turn, Id* severity = nullptr, Id* remaining = nullptr) const;
    void SetErupting(const Eruption& eruption, const map_turn::FeatureManager& manager);
    void DoTurn(Id turn, const map_turn::FeatureManager& manager);
};

struct Volcanoes {
    std::vector<Volcano> normal;
    std::vector<NaturalWonderVolcano> wonders;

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
