#pragma once

#include "GameCore/City/WorkerCityID.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Map/IInstance.hpp"

#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <span>
#include <vector>

class AutoVariableString;
namespace GameCore::Rules::Appeal { struct Instance; }
namespace GameCore::Map::Improvement { struct Yields; }
namespace GameCore::City { struct Instance; }
namespace GameCore::Game { struct Religion; }

namespace Simulation {

struct City;

struct PlotWorkers {
    std::int32_t ordinary = 0;
    std::int32_t forced = 0;
};

struct WorkerBuilding {
    std::optional<std::int32_t> slots{};  // Empty for missing definition or unset slots.
    bool pillaged = false;
};

struct WorkerPlot {
    PlotCoord location{};
    bool present = true;
    bool working_city_matches = true;
    bool wonder = false;
    bool impassable = false;
    std::int32_t owner = -1;
    bool owner_can_work_impassable = false;
    bool fallout = false;
    bool allowed_to_work_fallout = false;
    std::int32_t improvement = -1;
    std::int32_t improvement_owner = -1;
    std::optional<bool> improvement_workable{};  // Empty for missing definition.
    bool district = false;
    bool district_complete = false;
    bool district_pillaged = false;  // False for a missing instance.
    std::optional<std::int32_t> district_slots{};
    std::span<const WorkerBuilding> buildings{};  // At this plot.
};

struct WorkerYield {
    std::int32_t index;
    bool favored = false;
    bool disfavored = false;
};

struct OtherOwningCity {
    GameCore::Player::CityID city;
    explicit OtherOwningCity(WorkerCityID);
    OtherOwningCity(const OtherOwningCity&);
    OtherOwningCity(OtherOwningCity&&);
    [[nodiscard]] bool operator()(WorkerCityID owning_city) const noexcept;
};

enum class ImprovementWork : std::uint32_t { Started = 0x6461324a, Stopped = 0xb973bf06 };

// Borrowed for a single assignment. Plot indices are city indices, center first.
// Capacity uses owner yields in numeric index order. Scoring asks for player -1.
struct WorkerInputs {
    WorkerCityID city{};
    std::span<const WorkerPlot> plots{};
    std::span<const WorkerYield> yields{};  // All definitions in collection order.
    std::int32_t food_index = 0;
    std::int32_t gold_index = 2;
    std::int32_t normal_capacity = 1;
    // The owner supplies food surplus. Yield reads use the live plot rules directly.
    std::function<std::int32_t()> food_surplus_q8{};
    const GameCore::Map::Improvement::Yields* yield_rules = nullptr;
    std::function<void(WorkerCityID, PlotCoord, std::int32_t count, std::int32_t)> report_workers{};
    std::function<void(PlotCoord, ImprovementWork)> report_improvement{};
    GameCore::Rules::Appeal::Instance* appeal = nullptr;
};

struct SimpleScoring {
    // A missing native plot pointer is represented by city index -1.
    std::int32_t plot = -1;
    std::int32_t food = 0;
    std::int32_t favored = 0;
    std::int32_t other = 0;

    // Linux XP2 RVA 0x28710a0
    SimpleScoring() noexcept = default;

    void Initialize(std::int32_t index, const WorkerInputs& inputs);
    [[nodiscard]] SimpleScoring operator+(const SimpleScoring& rhs) const noexcept;
    [[nodiscard]] bool operator>(const SimpleScoring& rhs) const noexcept;
    [[nodiscard]] bool Beats(const SimpleScoring& previous, std::int32_t deficit) const noexcept;
};

[[nodiscard]] std::size_t SelectWorkerCandidates(std::span<SimpleScoring> candidates,
    std::uint32_t available, std::int32_t deficit);

// Moves selected items to the prefix in traceback order and returns its length.
[[nodiscard]] std::size_t SelectWorkers(std::span<SimpleScoring> candidates,
    std::uint32_t available, std::int32_t deficit);

}

namespace GameCore::City {

struct Citizens {
    std::vector<Simulation::PlotWorkers> plots{};  // City index order, center first.
    std::int32_t unassigned = 0;
    std::int32_t assigned = 0;
    std::vector<Simulation::WorkerYield> focus{};
    bool pending_post_load = false;
    const Instance* parent = nullptr;

    // The in-place constructor keeps short, aggregate worker fixtures usable.
    void Construct(std::size_t yield_count);
    void Initialize(const Instance*, std::size_t yield_count);
    void Initialize(const Instance& city, std::size_t yield_count);
    // The paired focus and plot vectors are destroyed in reverse declaration
    // order. The borrowed city has no teardown.
    // Linux XP2 RVA 0x286eb20
    ~Citizens() = default;
    Citizens& operator=(const Citizens&);
    void ResetVariable(std::size_t yield_count);
    void InitializePostLoad(GameCore::Rules::Appeal::Instance*);
    [[nodiscard]] const Instance& GetCity() const;
    [[nodiscard]] std::int32_t GetNumUnassignedCitizens() const noexcept;

    [[nodiscard]] bool IsPlotWorked(const GameCore::Map::IInstance&, const Simulation::PlotCoord&) const;
    [[nodiscard]] std::int32_t GetPlotWorkers(const GameCore::Map::IInstance&, const Simulation::PlotCoord&) const;
    [[nodiscard]] bool IsPlotWorked(const GameCore::Map::IInstance&, const GameCore::Map::IInstance::Plot*) const;
    [[nodiscard]] std::int32_t GetPlotWorkers(const GameCore::Map::IInstance&, const GameCore::Map::IInstance::Plot*) const;
    [[nodiscard]] bool IsPlotForceWorked(const GameCore::Map::IInstance&, const GameCore::Map::IInstance::Plot*) const;
    [[nodiscard]] std::int32_t GetPlotForcedWorkers(const GameCore::Map::IInstance&, const GameCore::Map::IInstance::Plot*) const;
    [[nodiscard]] std::int32_t GetPlotIndexWorkers(std::int32_t index) const noexcept;
    [[nodiscard]] std::int32_t GetPlotForcedWorkers(std::int32_t index) const noexcept;
    [[nodiscard]] static std::int32_t GetPlotWorkerCapacity(
        std::int32_t index, const Simulation::WorkerInputs& inputs);
    [[nodiscard]] static bool CanWork(std::int32_t index, const Simulation::WorkerInputs& inputs);
    void SendPlotIndexWorkerChange(std::int32_t index, std::int32_t before,
        const Simulation::WorkerInputs& inputs) const;
    // Supply the selected index and capacity. A non-null notify enables reports.
    void AssignCitizenToWorkPlot(std::int32_t index, std::int32_t capacity,
        bool use_unassigned = true, const Simulation::WorkerInputs* notify = nullptr);
    void RemoveAllCitizenWorkers(const Simulation::City& city, bool notify, const Simulation::WorkerInputs& inputs);
    bool TryAssignAllWorkers(bool notify, const Simulation::WorkerInputs& inputs);
    void ForceWorkerToPlot(std::int32_t index, const Simulation::City& city, const Simulation::WorkerInputs& inputs);
    void ReallocateCitizens(const Simulation::City& city, const Simulation::WorkerInputs& inputs);
    void AssignCitizens(const Simulation::City& city, const Simulation::WorkerInputs& inputs);
    void DoFoundCity(const Simulation::City& city, const Simulation::WorkerInputs& inputs);
    void ChangeNumCitizens(const Simulation::City& city, std::int32_t delta, const Simulation::WorkerInputs& inputs);

public:
    // XP2 declaration 0x286fd20
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::City

namespace Simulation {

// No borrowed state is retained by City. The caller binds its citizen component
// and the external religion, signal and reporting subscribers for this step.
struct PopulationEffects {
    GameCore::City::Citizens& citizens;
    WorkerInputs workers{};
    GameCore::City::Religion* faith = nullptr;
    const GameCore::Game::Religion* religions = nullptr;
    std::function<void(const City&, std::int32_t delta)> signal{};
    std::function<void(WorkerCityID, std::int32_t population)> report_population{};
};

} // namespace Simulation
