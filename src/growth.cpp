#include "c6/growth.hpp"

#include "c6/found_city.hpp"
#include "c6/initialization.hpp"
#include "c6/player_events.hpp"
#include "c6/plot_yield.hpp"
#include "c6/power.hpp"
#include "c6/production.hpp"
#include "c6/stockpile.hpp"
#include "c6/treasury.hpp"

#include <algorithm>
#include <charconv>
#include <cmath>
#include <istream>
#include <limits>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>

namespace c6 {
namespace {

constexpr std::uint32_t luxury_class = 0xa9f06a65u;
constexpr std::int32_t q8_scale = 256;
constexpr auto minimum_int = std::numeric_limits<std::int32_t>::min();
constexpr auto maximum_int = std::numeric_limits<std::int32_t>::max();

// A live city can have a persistent listener and a scoped observer for the
// same report. Both see the payload captured after the population signal.
void SendPopulationReport(const found_city::Record& record, NotificationTarget target,
                          std::int32_t count, const PopulationEffects* effects = nullptr) {
    if (record.population_report) record.population_report(0x10419f1f, target, count);
    if (effects && effects->report_population) effects->report_population({target.owner, target.id}, count);
}

struct HappinessBand {
    Happiness level;
    std::int32_t maximum_surplus;
    std::int32_t growth_percent;
};

constexpr HappinessBand happiness_bands[] = {
    {Happiness::Revolt, -7, -100},
    {Happiness::Unrest, -5, -100},
    {Happiness::Unhappy, -3, -30},
    {Happiness::Displeased, -1, -15},
    {Happiness::Content, 2, 0},
    {Happiness::Happy, 4, 10},
    {Happiness::Ecstatic, maximum_int, 20},
};

std::int32_t AddPoints(std::int32_t points, std::int32_t delta) noexcept {
    return static_cast<std::int32_t>(std::int64_t{points} + delta);
}

// Yield arithmetic stores the low 32 bits after each fixed-point operation.
std::int32_t WholeToQ8(std::int32_t value) noexcept {
    return static_cast<std::int32_t>(std::int64_t{value} * q8_scale);
}

std::int32_t FloatToQ8(float value) noexcept {
    const auto whole = std::floor(value);
    // The low byte holds the truncated fraction. An out-of-range x86
    // conversion supplies INT_MIN, whose shifted bits vanish.
    if (!(whole >= -0x1p31f && whole < 0x1p31f)) return 0;
    const auto fraction = static_cast<std::int32_t>((value - whole) * q8_scale);
    return WholeToQ8(static_cast<std::int32_t>(whole)) | (fraction & 255);
}

std::int32_t MultiplyQ8(std::int32_t left, std::int32_t right) noexcept {
    return static_cast<std::int32_t>((static_cast<std::int64_t>(left) * right) >> 8);
}

std::int32_t FoodChange(const City& city, const GrowthInputs& inputs, const Economic& economic) {
    const auto surplus = CityGrowth::GetFoodSurplus(city, inputs.food_yield_q8, economic);
    if (surplus <= 0) {
        return surplus;
    }
    return MultiplyQ8(surplus, CityGrowth::GetOverallGrowthModifier(city, inputs, economic));
}

// The forecast takes the ceiling after division has discarded sub-Q8 fractions.
std::int32_t Turns(std::int32_t food_q8, std::int32_t rate_q8) {
    const auto ratio_q8 = static_cast<std::int32_t>(
        static_cast<std::int64_t>(food_q8) * q8_scale / rate_q8);
    return (ratio_q8 >> 8) + ((ratio_q8 & 255) != 0);
}

std::int32_t ReadInteger(std::istream& input) {
    std::string token;
    if (!(input >> token)) {
        throw std::invalid_argument("growth requires population food_q8 speed_percent delta_q8");
    }

    std::string_view digits = token;
    if (digits.front() == '+') {
        digits.remove_prefix(1);
        if (digits.empty() || digits.front() < '0' || digits.front() > '9') {
            throw std::invalid_argument("growth arguments must be signed 32-bit integers");
        }
    }

    std::int32_t value = 0;
    const auto end = digits.data() + digits.size();
    const auto result = std::from_chars(digits.data(), end, value);
    if (result.ec != std::errc{} || result.ptr != end) {
        throw std::invalid_argument("growth arguments must be signed 32-bit integers");
    }
    return value;
}

}  // namespace

// Linux XP2 RVA 0x2be3230
std::int32_t Economic::GetGrowthThreshold(std::int32_t population) const {
    const auto previous_population = AddPoints(population, -1);
    const auto linear = static_cast<std::int32_t>(15 + 8LL * previous_population);
    const float nonlinear = std::pow(static_cast<float>(previous_population), 1.5f);
    const auto threshold_q8 = AddPoints(WholeToQ8(linear), FloatToQ8(nonlinear));
    return AdjustForGameSpeed(threshold_q8) >> 8;
}

// Linux XP2 RVA 0x2be3300
std::int32_t Economic::AdjustForGameSpeed(std::int32_t value_q8) const {
    switch (speed_percent_) {
    case 50:
    case 67:
    case 100:
    case 150:
    case 300:
        break;
    default:
        throw std::invalid_argument("unsupported game speed percentage");
    }

    const auto scaled_q8 = static_cast<std::int64_t>(value_q8) * speed_percent_ / 100;
    return static_cast<std::int32_t>(
        std::clamp<std::int64_t>(scaled_q8, minimum_int, maximum_int));
}

// Linux XP2 RVA 0x2be3380
std::int32_t Economic::GetFoodConsumption(std::int32_t population) const {
    return static_cast<std::int32_t>(2LL * population);
}

// Linux XP2 RVA 0x2be33a0
std::int32_t Economic::GetHousingSurplusReduction(std::int64_t housing_surplus) const {
    if (housing_surplus < -4) {
        return 0;
    }
    if (housing_surplus <= 0) {
        return q8_scale / 4;
    }
    if (housing_surplus == 1) {
        return q8_scale / 2;
    }
    return q8_scale;
}

// Linux XP2 RVA 0x2be31c0
std::int32_t Economic::GetAmenitiesNeeded(std::int32_t population) const {
    if (!AmenitiesEnabled()) return 0;
    return std::max(0, AddPoints(population, 1) / 2);
}

// Linux XP2 RVA 0x2be3420
Happiness Economic::GetHappinessFromSurplusAmenities(std::int32_t surplus) const noexcept {
    for (const auto& band : happiness_bands) {
        if (surplus <= band.maximum_surplus) {
            return band.level;
        }
    }
    return Happiness::None;
}

// Linux XP2 RVA 0x2be3500
std::int32_t Economic::GetHappinessGrowthModifier(Happiness happiness) const noexcept {
    for (const auto& band : happiness_bands) {
        if (happiness == band.level) {
            return band.growth_percent * q8_scale;
        }
    }
    return 0;
}

// Linux XP2 RVA 0x271a320
std::int32_t CityGrowth::GetFood() const noexcept {
    return food_q8;
}

// Linux XP2 RVA 0x1fe4bc0
std::int32_t City::GetPopulation() const noexcept {
    return population;
}

// Linux XP2 RVA 0x2894cf0
void City::ChangePopulation(std::int32_t delta, const PopulationEffects* effects) {
    const auto next = std::int64_t{population} + delta;
    if (next <= 0) {
        return;
    }
    population = static_cast<std::int32_t>(next);
    if (effects) {
        effects->citizens.ChangeNumCitizens(*this, delta, effects->workers);
        if (effects->religion) effects->religion(*this, delta);
    }
    if (const auto* record = growth.parent; record && record->districts.world) {
        record->districts.world->grants.game.GetSignals().city_population_changed.Emit(record, delta);
    }
    if (effects && effects->signal) effects->signal(*this, delta);
    if (const auto* record = growth.parent) {
        SendPopulationReport(*record, record->GetComponentID(), population, effects);
    } else if (effects && effects->report_population) {
        effects->report_population(effects->workers.city, population);
    }
}

// Linux XP2 RVA 0x286ff00
bool OtherOwningCity::operator()(WorkerCityID owning_city) const noexcept {
    return owning_city != city;
}

// Linux XP2 RVA 0x286fbd0
void SimpleScoring::Initialize(std::int32_t index, const WorkerInputs& inputs) {
    plot = index;
    for (const auto& yield : inputs.yields) {
        const auto value = inputs.get_yield(plot, yield.index, -1);
        if (yield.index == inputs.food_index) {
            food = static_cast<std::int32_t>(std::int64_t{food} + value);
        }
        if (!yield.disfavored) {
            auto& total = yield.favored ? favored : other;
            const int weight = yield.index == inputs.gold_index ? 1 : 2;
            total = static_cast<std::int32_t>(total + std::int64_t{value} * weight);
        }
    }
}

// Linux XP2 RVA 0x286fb70
SimpleScoring SimpleScoring::operator+(const SimpleScoring& rhs) const noexcept {
    SimpleScoring sum;
    sum.food = static_cast<std::int32_t>(std::int64_t{food} + rhs.food);
    sum.favored = static_cast<std::int32_t>(std::int64_t{favored} + rhs.favored);
    sum.other = static_cast<std::int32_t>(std::int64_t{other} + rhs.other);
    return sum;
}

// Linux XP2 RVA 0x286fbb0
bool SimpleScoring::operator>(const SimpleScoring& rhs) const noexcept {
    return favored != rhs.favored ? favored > rhs.favored : other > rhs.other;
}

// Linux XP2 RVA 0x2870430
bool SimpleScoring::Beats(const SimpleScoring& previous, std::int32_t deficit) const noexcept {
    // Only crossing the target in this direction overrides the yield comparison.
    return (previous.food < deficit && food >= deficit) || *this > previous;
}

// Linux XP2 RVA 0x286fd10
std::size_t SelectWorkerCandidates(std::span<SimpleScoring> candidates,
    std::uint32_t available, std::int32_t deficit) {
    return SelectWorkers(candidates, available, deficit);
}

// Linux XP2 RVA 0x286ff40
std::size_t SelectWorkers(std::span<SimpleScoring> candidates,
    std::uint32_t available, std::int32_t deficit) {
    if (available == 0 || candidates.empty()) {
        return 0;
    }

    // Row i considers the first i items. Each column allows up to j workers.
    struct Cell {
        SimpleScoring score;
        bool take = false;
    };
    const auto capacity = std::min<std::size_t>(available, candidates.size());
    std::vector<std::vector<Cell>> rows(candidates.size() + 1, std::vector<Cell>(capacity + 1));
    for (std::size_t i = 1; i <= candidates.size(); ++i) {
        const auto& previous = rows[i - 1];
        for (std::size_t j = 1; j <= capacity; ++j) {
            const auto trial = previous[j - 1].score + candidates[i - 1];
            const auto& incumbent = previous[j].score;
            const bool take = trial.Beats(incumbent, deficit);
            rows[i][j] = {take ? trial : incumbent, take};
        }
    }

    std::vector<SimpleScoring> selected;
    auto remaining = capacity;
    for (auto i = candidates.size(); i > 0; --i) {
        if (rows[i][remaining].take) {
            selected.push_back(candidates[i - 1]);
            --remaining;
        }
    }
    std::copy(selected.begin(), selected.end(), candidates.begin());
    return selected.size();
}

// Local lookup for callers that already hold a city index.
std::int32_t CityCitizens::GetPlotForcedWorkers(std::int32_t index) const noexcept {
    if (index < 0 || static_cast<std::size_t>(index) >= plots.size()) {
        return 0;
    }
    return plots[index].forced;
}

// Linux XP2 RVA 0x286f4d0
bool CityCitizens::IsPlotForceWorked(const Map& map, const Map::Plot* plot) const {
    return GetPlotForcedWorkers(map, plot) > 0;
}

// Linux XP2 RVA 0x286f4e0
std::int32_t CityCitizens::GetPlotForcedWorkers(const Map& map, const Map::Plot* plot) const {
    if (!plot) return 0; // Native callers supply a resolved plot.
    return GetPlotForcedWorkers(found_city::CityHexspace::GetCityIndexFromPlot(map, GetCity(), *plot));
}

// Linux XP2 RVA 0x286f530
void CityCitizens::ForceWorkerToPlot(std::int32_t index, const City& city, const WorkerInputs& inputs) {
    auto available = city.GetPopulation();
    for (std::size_t i = 0; available > 0 && i < inputs.plots.size(); ++i) {
        if (!inputs.plots[i].present || static_cast<std::int32_t>(i) == index) continue;
        available = static_cast<std::int32_t>(std::int64_t{available} -
            GetPlotForcedWorkers(static_cast<std::int32_t>(i)));
    }
    if (available <= 0 || index < 0 || static_cast<std::size_t>(index) >= plots.size()) return;
    const auto forced = GetPlotForcedWorkers(index);
    const auto capacity = GetPlotWorkerCapacity(index, inputs);
    const auto before = GetPlotIndexWorkers(index);
    plots[index].forced = forced < capacity && forced < available ? forced + 1 : 0;
    SendPlotIndexWorkerChange(index, before, inputs);
    ReallocateCitizens(city, inputs);
}

// Linux XP2 RVA 0x286f660
std::int32_t CityCitizens::GetPlotWorkerCapacity(std::int32_t index, const WorkerInputs& inputs) {
    if (index < 0 || static_cast<std::size_t>(index) >= inputs.plots.size()) {
        return 0;
    }
    const auto& plot = inputs.plots[index];
    if (!plot.present || plot.location == inputs.plots[0].location
        || !plot.working_city_matches || plot.wonder) {
        return 0;
    }
    if (plot.impassable && (plot.owner == -1 || !plot.owner_can_work_impassable)) {
        return 0;
    }
    if (plot.fallout && !plot.allowed_to_work_fallout) {
        return 0;
    }
    bool positive = false;
    for (std::size_t i = 0; i < inputs.yields.size(); ++i) {
        if (inputs.get_yield(index, static_cast<std::int32_t>(i), inputs.city.owner) > 0) {
            positive = true;
            break;
        }
    }
    if (!positive || !plot.improvement_workable.value_or(true)) {
        return 0;
    }
    if (!plot.district) {
        return inputs.normal_capacity;
    }
    if (!plot.district_complete || plot.district_pillaged) {
        return 0;
    }
    auto capacity = plot.district_slots.value_or(0);
    for (const auto& building : plot.buildings) {
        if (!building.pillaged && building.slots) {
            capacity = static_cast<std::int32_t>(std::int64_t{capacity} + *building.slots);
        }
    }
    return capacity;
}

// Linux XP2 RVA 0x286fb50
bool CityCitizens::CanWork(std::int32_t index, const WorkerInputs& inputs) {
    return index >= 0 && static_cast<std::size_t>(index) < inputs.plots.size()
        && inputs.plots[index].present && GetPlotWorkerCapacity(index, inputs) != 0;
}

// Linux XP2 RVA 0x286f2b0
void CityCitizens::SendPlotIndexWorkerChange(std::int32_t index, std::int32_t before,
    const WorkerInputs& inputs) const {
    const auto count = GetPlotIndexWorkers(index);
    if (count == before || index < 0 || static_cast<std::size_t>(index) >= inputs.plots.size()
        || !inputs.plots[index].present) {
        return;
    }
    const auto& plot = inputs.plots[index];
    if (inputs.report_workers) {
        inputs.report_workers(inputs.city, plot.location, count, 0);
    }
    if (plot.improvement == -1 || plot.improvement_owner != inputs.city.owner
        || !inputs.report_improvement) {
        return;
    }
    if (count == 0) {
        inputs.report_improvement(plot.location, ImprovementWork::Stopped);
    } else if (before == 0) {
        inputs.report_improvement(plot.location, ImprovementWork::Started);
    }
}

// Linux XP2 RVA 0x286e990
void CityCitizens::Construct(std::size_t yield_count) {
    focus.clear();
    Initialize(nullptr, yield_count);
}

// Linux XP2 RVA 0x286ea40
void CityCitizens::Initialize(const found_city::Record* city, std::size_t yield_count) {
    parent = city;
    plots.assign(found_city::CityHexspace::GetNumPlots(), {});
    pending_post_load = false;
    unassigned = assigned = 0;
    // XP2 resizes both focus lists without clearing their existing prefix.
    focus.resize(yield_count);
    for (std::size_t i = 0; i < focus.size(); ++i) focus[i].index = static_cast<std::int32_t>(i);
}

// Linux XP2 RVA 0x28b1760
CityCitizens& CityCitizens::operator=(const CityCitizens& other) {
    parent = other.parent;
    plots = other.plots;
    focus = other.focus;
    unassigned = other.unassigned;
    assigned = other.assigned;
    pending_post_load = other.pending_post_load;
    return *this;
}

// FAutoVariable<Citizens, Instance>::reset assigns an unbound temporary.
// Linux XP2 RVA 0x28b14e0
void CityCitizens::ResetVariable(std::size_t yield_count) {
    CityCitizens fresh;
    fresh.Construct(yield_count);
    *this = fresh;
}

// Linux XP2 RVA 0x2870f60
const found_city::Record& CityCitizens::GetCity() const {
    if (!parent) throw std::logic_error("City citizens require a parent city");
    return *parent;
}

// Linux XP2 RVA 0x289c470
std::int32_t CityCitizens::GetNumUnassignedCitizens() const noexcept {
    return unassigned;
}

// Linux XP2 RVA 0x286f3e0
bool CityCitizens::IsPlotWorked(const Map& map, const PlotCoord& location) const {
    return GetPlotWorkers(map, location) > 0;
}

// Linux XP2 RVA 0x286f3f0
std::int32_t CityCitizens::GetPlotWorkers(const Map& map, const PlotCoord& location) const {
    return GetPlotIndexWorkers(found_city::CityHexspace::GetCityIndexFromPlot(map, GetCity(), location));
}

// Linux XP2 RVA 0x286f440
bool CityCitizens::IsPlotWorked(const Map& map, const Map::Plot* plot) const {
    return GetPlotWorkers(map, plot) > 0;
}

// Linux XP2 RVA 0x286f450
std::int32_t CityCitizens::GetPlotWorkers(const Map& map, const Map::Plot* plot) const {
    if (!plot) return 0; // Native callers supply a resolved plot.
    return GetPlotIndexWorkers(found_city::CityHexspace::GetCityIndexFromPlot(map, GetCity(), *plot));
}

// Linux XP2 RVA 0x286f480
std::int32_t CityCitizens::GetPlotIndexWorkers(std::int32_t index) const noexcept {
    if (index < 0 || static_cast<std::size_t>(index) >= plots.size()) {
        return 0;
    }
    const auto& plot = plots[index];
    return static_cast<std::int32_t>(std::int64_t{plot.ordinary} + plot.forced);
}

// Linux XP2 RVA 0x286ec00
void CityCitizens::AssignCitizenToWorkPlot(
    std::int32_t index, std::int32_t capacity, bool use_unassigned, const WorkerInputs* notify) {
    if (index < 0 || static_cast<std::size_t>(index) >= plots.size()) {
        return;
    }
    auto& plot = plots[index];
    if (use_unassigned && plot.ordinary >= capacity) {
        return;
    }
    const auto before = GetPlotIndexWorkers(index);
    plot.ordinary = static_cast<std::int32_t>(std::int64_t{plot.ordinary} + 1);
    if (index != 0) {
        assigned = static_cast<std::int32_t>(std::int64_t{assigned} + 1);
        if (use_unassigned) {
            unassigned = static_cast<std::int32_t>(std::int64_t{unassigned} - 1);
        }
    }
    if (notify) {
        SendPlotIndexWorkerChange(index, before, *notify);
    }
}

// Linux XP2 RVA 0x286ed80
void CityCitizens::RemoveAllCitizenWorkers(
    const City& city, bool notify, const WorkerInputs& inputs) {
    unassigned = city.GetPopulation();
    for (const auto& plot : plots) {
        if (plot.forced > 0) {
            unassigned = static_cast<std::int32_t>(std::int64_t{unassigned} - plot.forced);
        }
    }
    assigned = 0;

    const auto count = static_cast<std::int32_t>(plots.size());
    for (std::int32_t i = 0; i < count; ++i) {
        auto& forced = plots[i].forced;
        if (forced <= 0 || static_cast<std::size_t>(i) >= inputs.plots.size()
            || !inputs.plots[i].present || GetPlotWorkerCapacity(i, inputs) >= forced) {
            continue;
        }
        const auto before = GetPlotIndexWorkers(i);
        const auto excess = std::int64_t{forced} - GetPlotWorkerCapacity(i, inputs);
        forced = static_cast<std::int32_t>(forced - excess);
        unassigned = static_cast<std::int32_t>(unassigned + excess);
        if (notify) {
            SendPlotIndexWorkerChange(i, before, inputs);
        }
    }

    if (unassigned < 0) {
        for (std::int32_t i = 0; i < count; ++i) {
            auto& forced = plots[i].forced;
            if (forced <= 0) {
                continue;
            }
            const auto before = GetPlotIndexWorkers(i);
            const auto release = std::min(forced, static_cast<std::int32_t>(-std::int64_t{unassigned}));
            forced = static_cast<std::int32_t>(std::int64_t{forced} - release);
            unassigned = static_cast<std::int32_t>(std::int64_t{unassigned} + release);
            if (notify) {
                SendPlotIndexWorkerChange(i, before, inputs);
            }
            // The native jle exits even if this plot did not cover the deficit.
            if (unassigned <= 0) {
                break;
            }
        }
        unassigned = 0;
    }

    for (std::int32_t i = 0; i < count; ++i) {
        auto& ordinary = plots[i].ordinary;
        if (i != 0 && ordinary <= 0) {
            continue;
        }
        const auto before = GetPlotIndexWorkers(i);
        ordinary = i == 0 ? 1 : 0;
        if (notify) {
            SendPlotIndexWorkerChange(i, before, inputs);
        }
    }
}

// Linux XP2 RVA 0x286f050
bool CityCitizens::TryAssignAllWorkers(bool notify, const WorkerInputs& inputs) {
    const auto deficit = std::max(0, -(inputs.food_surplus_q8() >> 8));
    std::vector<SimpleScoring> candidates;
    const OtherOwningCity other{inputs.city};
    for (std::int32_t i = 0; i < static_cast<std::int32_t>(plots.size()); ++i) {
        if (inputs.update_appeal) {
            inputs.update_appeal(i, other);
        }
        if (!CanWork(i, inputs)) {
            continue;
        }
        SimpleScoring score;
        score.Initialize(i, inputs);
        // GetPlotIndexWorkers already includes forced workers. XP2 subtracts
        // them a second time when counting copies of a candidate.
        const auto capacity = GetPlotWorkerCapacity(i, inputs);
        const auto copies = static_cast<std::int32_t>(
            std::int64_t{capacity} - GetPlotIndexWorkers(i) - GetPlotForcedWorkers(i));
        if (copies > 0) {
            candidates.insert(candidates.end(), copies, score);
        }
    }
    if (!candidates.empty()) {
        const auto selected = SelectWorkerCandidates(candidates, static_cast<std::uint32_t>(unassigned), deficit);
        for (std::size_t i = 0; i < selected; ++i) {
            const auto index = candidates[i].plot;
            AssignCitizenToWorkPlot(index, GetPlotWorkerCapacity(index, inputs), true,
                notify ? &inputs : nullptr);
        }
    }
    return true;
}

// Linux XP2 RVA 0x286ecc0
void CityCitizens::ReallocateCitizens(const City& city, const WorkerInputs& inputs) {
    std::vector<std::int32_t> before;
    before.reserve(plots.size());
    for (const auto& plot : plots) {
        before.push_back(plot.ordinary);
    }
    RemoveAllCitizenWorkers(city, false, inputs);
    TryAssignAllWorkers(false, inputs);
    for (std::size_t i = 0; i < before.size(); ++i) {
        SendPlotIndexWorkerChange(static_cast<std::int32_t>(i), before[i], inputs);
    }
}

// Linux XP2 RVA 0x286ed70
void CityCitizens::AssignCitizens(const City& city, const WorkerInputs& inputs) {
    ReallocateCitizens(city, inputs);
}

// Linux XP2 RVA 0x286ebc0
void CityCitizens::DoFoundCity(const City& city, const WorkerInputs& inputs) {
    if (!inputs.plots.empty() && inputs.plots[0].present) {
        AssignCitizenToWorkPlot(0, 0, false, &inputs);
        ReallocateCitizens(city, inputs);
    }
}

// Linux XP2 RVA 0x286fb30
void CityCitizens::ChangeNumCitizens(
    const City& city, std::int32_t delta, const WorkerInputs& inputs) {
    unassigned = static_cast<std::int32_t>(std::int64_t{unassigned} + delta);
    if (unassigned < 0) {
        ReallocateCitizens(city, inputs);
    } else {
        TryAssignAllWorkers(true, inputs);
    }
}

// Partial. Supplied plot food only. Omits outside-territory improvements.
// Linux XP2 RVA 0x2895950
std::int32_t City::GetFoodFromTiles(
    const FoodSources& food, const CityCitizens& citizens) noexcept {
    std::int64_t total = 0;
    for (std::size_t index = 0; index < food.plot_food.size(); ++index) {
        const auto workers = citizens.GetPlotIndexWorkers(static_cast<std::int32_t>(index));
        if (workers > 0) {
            const auto amount = std::int64_t{workers} * food.plot_food[index];
            total += WholeToQ8(static_cast<std::int32_t>(amount));
        }
    }
    return static_cast<std::int32_t>(total);
}

// Partial. Assumes a valid definition and rows selected for food.
// Linux XP2 RVA 0x28969f0
std::int32_t City::CalculateFoodFromBuildingType(
    const BuildingFood& food, bool fully_powered, std::int32_t powered_row_bonus) noexcept {
    std::int64_t total = food.base;
    if (fully_powered) {
        for (const auto change : food.powered_changes) {
            total += std::int64_t{change} + powered_row_bonus;
        }
    }
    return WholeToQ8(static_cast<std::int32_t>(total));
}

// Partial. Food only. Feature and building effects are inputs.
// Linux XP2 RVA 0x2896bb0
std::int32_t City::ApplyBuildingFoodModifiers(
    std::int32_t base_q8, const BuildingFood& food) noexcept {
    auto value = static_cast<std::int32_t>(std::int64_t{base_q8} +
        WholeToQ8(food.adjustment) + WholeToQ8(food.feature));
    if (food.modifier_percent != 0) {
        const auto factor = static_cast<std::int32_t>(std::int64_t{100} + food.modifier_percent);
        const auto product = std::int64_t{value} * WholeToQ8(factor);
        value = static_cast<std::int32_t>(product >> 8) / 100;
    }
    return static_cast<std::int32_t>(std::int64_t{value} + WholeToQ8(food.city_states));
}

// Partial. Valid local buildings only. Omits regional district bonuses.
// Linux XP2 RVA 0x2897020
std::int32_t City::CalculateFoodFromOwnedBuilding(
    const GrowthBuilding& building, const GrowthSources& sources) {
    if (!building.present || building.pillaged) {
        return 0;
    }
    if (building.regional_range > 0) {
        throw std::invalid_argument("regional building food is unsupported");
    }
    const auto& food = building.food;
    const auto base = CalculateFoodFromBuildingType(
        food, sources.amenities.fully_powered, sources.food.powered_row_bonus);
    const auto age = static_cast<std::int32_t>(
        std::int64_t{sources.food.current_era} - food.era_created);
    const auto era_food = std::int64_t{std::max(0, age)} * food.per_era;
    const auto subtotal = std::int64_t{base} + WholeToQ8(static_cast<std::int32_t>(era_food));
    return ApplyBuildingFoodModifiers(static_cast<std::int32_t>(subtotal), food);
}

// Partial. Local food only. Omits regional selection and yield tracking.
// Linux XP2 RVA 0x2895b60
std::int32_t City::CalculateFoodFromBuildings(const GrowthSources& sources) {
    std::int64_t total = 0;
    for (const auto& building : sources.buildings) {
        if (building.regional_range > 0) {
            throw std::invalid_argument("regional building food is unsupported");
        }
        total += CalculateFoodFromOwnedBuilding(building, sources);
    }
    return static_cast<std::int32_t>(total);
}

// Partial. Food only. The extra yield per citizen is an input.
// Linux XP2 RVA 0x2895f50
std::int32_t City::GetFoodFromPopulation(const FoodSources& food) const noexcept {
    return static_cast<std::int32_t>(std::int64_t{food.extra_per_population_q8} * population);
}

// Partial. Uncached food only. Other base and modifier steps are aggregated inputs.
// Linux XP2 RVA 0x2894ee0
std::int32_t City::GetFoodYield(
    const GrowthSources& sources, const CityCitizens& citizens) const {
    const auto& food = sources.food;
    std::int64_t total = GetFoodFromTiles(food, citizens);
    total += CalculateFoodFromBuildings(sources);
    total += GetFoodFromPopulation(food);
    total += food.other_base_q8;
    const auto base = static_cast<std::int32_t>(total);
    const auto modifier = std::max(-100 * q8_scale, food.modifier_percent_q8);
    const auto change = std::int64_t{base} * modifier / (100 * q8_scale);
    return static_cast<std::int32_t>(base + change);
}

GrowthInputs CityGrowth::ResolveInputs(
    const City& city, const GrowthSources& sources, const CityCitizens& citizens,
    const Economic& economic) {
    return {city.GetFoodYield(sources, citizens), GetHousing(sources), GetAmenities(sources, economic)};
}

// Linux XP2 RVA 0x288a790
std::int32_t CityGrowth::GetFoodSurplus(
    const City& city, std::int32_t yield_q8, const Economic& economic) {
    const auto consumption_q8 = WholeToQ8(economic.GetFoodConsumption(city.GetPopulation()));
    return static_cast<std::int32_t>(std::int64_t{yield_q8} - consumption_q8);
}

// Linux XP2 RVA 0x271a210
std::int32_t HousingSources::GetHousingFromCivics() const noexcept { return civics; }

// Linux XP2 RVA 0x271a220
std::int32_t HousingSources::GetHousingFromGreatPeople() const noexcept { return great_people; }

// Linux XP2 RVA 0x271a230
std::int32_t HousingSources::GetHousingFromStartingEra() const noexcept { return starting_era; }

// Linux XP2 RVA 0x271a240
std::int32_t HousingSources::GetHousingFromGreatWorks() const noexcept { return great_works; }

// Linux XP2 RVA 0x288c670
bool HousingSources::GetNoFreshWaterHousing() const noexcept { return no_fresh_water_housing > 0; }

// Linux XP2 RVA 0x24232b0
void HousingSources::ChangeHousingFromWaterModifier(std::int32_t delta) noexcept {
    water_adjustment = AddPoints(water_adjustment, delta);
}

// Linux XP2 RVA 0x241fb10
void HousingSources::ChangeHousingFromBuildingsModifier(std::int32_t delta) noexcept {
    building_adjustment = AddPoints(building_adjustment, delta);
}

// Linux XP2 RVA 0x2421420
void HousingSources::ChangeHousingFromImprovementsModifier(std::int32_t delta) noexcept {
    improvement_adjustment = AddPoints(improvement_adjustment, delta);
}

// Linux XP2 RVA 0x2420df0
void HousingSources::ChangeHousingFromDistrictsModifier(std::int32_t delta) noexcept {
    district_adjustment = AddPoints(district_adjustment, delta);
}

// Linux XP2 RVA 0x24221d0
void HousingSources::ChangeHousingFromCivicsModifier(std::int32_t delta) noexcept {
    civics = AddPoints(civics, delta);
}

// Linux XP2 RVA 0x2420230
void HousingSources::ChangeHousingFromGreatPeopleModifier(std::int32_t delta) noexcept {
    great_people = AddPoints(great_people, delta);
}

// Linux XP2 RVA 0x2420250
void HousingSources::ChangeHousingFromGreatWorksModifier(std::int32_t delta) noexcept {
    great_works = AddPoints(great_works, delta);
}

// XP2 ignores the delta even for removal.
// Linux XP2 RVA 0x24214c0
void HousingSources::ChangeNoFreshWaterHousing(std::int32_t) noexcept {
    no_fresh_water_housing = AddPoints(no_fresh_water_housing, 1);
}

// Linux XP2 RVA 0x288b6c0
bool CityGrowth::HasAqueduct(const HousingSources& sources) noexcept {
    return std::any_of(sources.adjacent.begin(), sources.adjacent.end(), [](const auto& district) {
        return district.complete && !district.pillaged && district.aqueduct;
    });
}

// Linux XP2 RVA 0x288b250
std::int32_t CityGrowth::GetHousingFromWater(const HousingSources& sources) noexcept {
    if (!sources.has_plot) {
        return 0;
    }

    std::int32_t housing = 2;
    if (!sources.GetNoFreshWaterHousing()) {
        if (sources.owner_fresh_water_bonus || sources.fresh_water) {
            housing = 5;
        } else if (sources.coastal_land) {
            housing = 3;
        }
    }
    if (HasAqueduct(sources)) {
        housing = std::max(6, housing + 2);
    }
    return static_cast<std::int32_t>(std::int64_t{housing} + sources.water_adjustment);
}

// Linux XP2 RVA 0x288b340
std::int32_t CityGrowth::GetHousingFromBuildings(const GrowthSources& sources) noexcept {
    std::int64_t total = 0;
    for (const auto& building : sources.buildings) {
        if (building.present && !building.pillaged) {
            total += std::max(0, building.housing);
        }
    }
    return static_cast<std::int32_t>(total + sources.housing.building_adjustment);
}

// The feature modifiers own their storage. The parent pointer is non-owning.
// Linux XP2 RVA 0x288a250
CityGrowth::~CityGrowth() noexcept = default;

// Local City value copies start with no borrowed queries.
CityGrowth::CityGrowth(const CityGrowth& other) : CityGrowth() { *this = other; }

// Linux XP2 RVA 0x28ada90
CityGrowth& CityGrowth::operator=(const CityGrowth& other) {
    parent = other.parent;
    feature_appeal = other.feature_appeal;
    static_cast<HousingModifiers&>(sources.housing) = other.sources.housing;
    static_cast<AmenityModifiers&>(sources.amenities) = other.sources.amenities;
    extra_appeal = other.extra_appeal;
    universal_fresh_water = other.universal_fresh_water;
    food_q8 = other.food_q8;
    other_growth_q8 = other.other_growth_q8;
    last_starving = other.last_starving;
    last_food_focus = other.last_food_focus;
    last_housing = other.last_housing;
    last_low_amenities = other.last_low_amenities;
    return *this;
}

// Linux XP2 RVA 0x288a270
void CityGrowth::Initialize(found_city::Record& city) { parent = &city; }

// Linux XP2 RVA 0x271a250
const found_city::Record& CityGrowth::GetCity() const {
    if (!parent) throw std::logic_error("City growth requires a parent city");
    return *parent;
}

// Linux XP2 RVA 0x288c5d0
found_city::Record& CityGrowth::EditCity() {
    if (!parent) throw std::logic_error("City growth requires a parent city");
    return *parent;
}

// Linux XP2 RVA 0x288c1c0
void CityGrowth::BroadcastPopulationChange() const {
    const auto& record = GetCity();
    const auto target = record.GetComponentID();
    SendPopulationReport(record, target, GetCity().city.GetPopulation());
}

// Linux XP2 RVA 0x288a2a0
void CityGrowth::DoFoundCity() {}

const found_city::Record& GrowthPlots::GetCity() const noexcept { return city.GetGrowth().GetCity(); }

// Linux XP2 RVA 0x2143460
WorkerCityID GrowthPlots::GetWorkingCity(const found_city::Plot& plot) noexcept {
    return {static_cast<std::int8_t>(plot.owner), plot.working ? plot.working->id : UINT32_MAX};
}

// Linux XP2 RVA 0x2a41d20
const plot_yield::CityState* GrowthPlots::GetWorkingCity(PlotCoord location) const {
    const auto* plot = rules.map.GetPlot(location);
    if (!plot) return nullptr;
    if (static_cast<std::size_t>(plot->index) >= plots.size()) {
        throw std::invalid_argument("missing working city plot");
    }
    const auto key = GetWorkingCity(plots[plot->index]);
    return PowerCity::IsValidID(key) ? rules.FindCity(key.owner, key.id) : nullptr;
}

// Linux XP2 RVA 0x21d5ee0
std::int32_t ImprovementHousingRule::GetHousing() const noexcept { return housing; }

// Linux XP2 RVA 0x21d5ef0
std::int32_t ImprovementHousingRule::GetTilesRequired() const noexcept { return tiles_required; }

// Linux XP2 RVA 0x288b3f0
std::int32_t CityGrowth::GetHousingFromImprovements(const HousingSources& sources) {
    std::int64_t total = 0;
    std::int32_t divisor = 1;
    // The last qualifying plot supplies the divisor for the entire sum.
    const auto include = [&](std::int32_t points, std::int32_t tiles) {
        total += points;
        divisor = std::max(1, tiles);
    };
    if (const auto* area = sources.area) {
        using found_city::CityHexspace;
        const auto& city = area->GetCity();
        for (std::uint32_t i = 0; i < CityHexspace::GetNumPlots(); ++i) {
            const auto* plot = CityHexspace::GetPlotFromCityIndex(area->rules.map, city, i);
            if (!plot) continue;
            const auto* working = area->GetWorkingCity(plot->location);
            if (!working || working->key.id != city.key.id || working->key.owner != city.key.owner)
                continue;
            const auto& tile = area->rules.plots.at(plot->index);
            const auto type = tile.GetImprovementType();
            if (type == -1 || tile.IsImprovementPillaged()) continue;
            if (static_cast<std::uint32_t>(type) >= area->improvements.size())
                throw std::invalid_argument("missing improvement housing rule");
            const auto& rule = area->improvements[type];
            if (const auto points = rule.GetHousing(); points > 0)
                include(points, rule.GetTilesRequired());
        }
    } else {
        for (const auto& plot : sources.improvements) {
            if (plot.working_city_matches && !plot.pillaged && plot.housing > 0)
                include(plot.housing, plot.tiles_required);
        }
    }
    const auto housing = static_cast<std::int32_t>(total) / divisor;
    return static_cast<std::int32_t>(std::int64_t{housing} + sources.improvement_adjustment);
}

// Linux XP2 RVA 0x288b7a0
std::int32_t CityGrowth::AdjustHousingForAppeal(const DistrictHousing& district) noexcept {
    for (const auto& band : district.changes) {
        if (district.appeal >= band.minimum) {
            return static_cast<std::int32_t>(std::int64_t{district.housing} + band.change);
        }
    }
    return district.housing;
}

// Linux XP2 RVA 0x288b560
std::int32_t CityGrowth::GetHousingFromDistricts(const HousingSources& sources) noexcept {
    auto total = std::int64_t{sources.housing_per_district} * sources.district_count;
    for (const auto& district : sources.districts) {
        if (district.complete && !district.pillaged && district.housing != 0) {
            total += AdjustHousingForAppeal(district);
        }
    }
    return static_cast<std::int32_t>(total + sources.district_adjustment);
}

// Linux XP2 RVA 0x288af70
std::int32_t CityGrowth::GetHousing(const GrowthSources& sources) {
    const auto& housing = sources.housing;
    std::int64_t total = GetHousingFromWater(housing);
    total += GetHousingFromBuildings(sources);
    total += GetHousingFromImprovements(housing);
    total += GetHousingFromDistricts(housing);
    total += housing.GetHousingFromCivics();
    total += housing.GetHousingFromGreatPeople();
    total += housing.GetHousingFromStartingEra();
    total += housing.GetHousingFromGreatWorks();
    return std::max(0, static_cast<std::int32_t>(total));
}

// Linux XP2 RVA 0x271a260
std::int32_t AmenitySources::GetAmenitiesFromEntertainmentModified() const noexcept {
    return entertainment_adjustment;
}

// Linux XP2 RVA 0x271a270
std::int32_t AmenitySources::GetAmenitiesFromCivics() const noexcept { return civics; }

// Linux XP2 RVA 0x271a280
std::int32_t AmenitySources::GetAmenitiesFromGreatPeople() const noexcept { return great_people; }

// Linux XP2 RVA 0x271a290
std::int32_t AmenitySources::GetAmenitiesFromCityStates() const noexcept { return city_states; }

// Linux XP2 RVA 0x271a2a0
std::int32_t AmenitySources::GetAmenitiesFromStartingEra() const noexcept { return starting_era; }

// Linux XP2 RVA 0x271a2b0
std::int32_t AmenitySources::GetAmenitiesFromImprovements() const noexcept { return improvements; }

// Linux XP2 RVA 0x271a2c0
std::int32_t AmenitySources::GetAmenitiesFromNationalParks() const noexcept { return national_parks; }

// Linux XP2 RVA 0x271a2e0
std::int32_t AmenitySources::GetAmenitiesFromGovernors() const noexcept { return governors; }

// Linux XP2 RVA 0x271a2f0
std::int32_t AmenitySources::GetAmenitiesFromDistricts() const noexcept { return districts; }

// Linux XP2 RVA 0x271a300
std::int32_t AmenitySources::GetAmenitiesFromNaturalWonders() const noexcept { return natural_wonders; }

// Linux XP2 RVA 0x271a310
std::int32_t AmenitySources::GetAmenitiesFromTraits() const noexcept { return traits; }

// Linux XP2 RVA 0x288c720
bool AmenitySources::GetAddAmenityPerAdjacentLuxury() const noexcept {
    return add_per_adjacent_luxury > 0;
}

// Linux XP2 RVA 0x288c730
std::int32_t AmenitySources::GetExtraAmenityModifier() const noexcept { return extra_per_local_luxury; }

// Linux XP2 RVA 0x288c7a0
std::int32_t AmenitySources::GetAmenitiesFromReligionAmenitiesFollowers() const noexcept {
    return per_qualifying_religion;
}

// Linux XP2 RVA 0x288c7b0
std::int32_t AmenitySources::GetAmenitiesFromReligionMinimumFollowers() const noexcept {
    return minimum_followers;
}

// Linux XP2 RVA 0x24200a0
void AmenitySources::ChangeAmenitiesFromEntertainmentModified(std::int32_t delta) noexcept {
    entertainment_adjustment = AddPoints(entertainment_adjustment, delta);
}

// Linux XP2 RVA 0x24221b0
void AmenitySources::ChangeAmenitiesFromCivics(std::int32_t delta) noexcept {
    civics = AddPoints(civics, delta);
}

// Linux XP2 RVA 0x241ffe0
void AmenitySources::ChangeAmenitiesFromGreatPeople(std::int32_t delta) noexcept {
    great_people = AddPoints(great_people, delta);
}

// Linux XP2 RVA 0x241ffc0
void AmenitySources::ChangeAmenitiesFromCityStates(std::int32_t delta) noexcept {
    city_states = AddPoints(city_states, delta);
}

// Linux XP2 RVA 0x2420000
void AmenitySources::ChangeAmenitiesFromReligion(std::int32_t delta) noexcept {
    religion = AddPoints(religion, delta);
}

// Linux XP2 RVA 0x2a092b0
void AmenitySources::ChangeAmenitiesFromNationalParks(std::int32_t delta) noexcept {
    national_parks = AddPoints(national_parks, delta);
}

// Linux XP2 RVA 0x2428990
void AmenitySources::ChangeAmenitiesFromImprovements(std::int32_t delta) noexcept {
    improvements = AddPoints(improvements, delta);
}

// Linux XP2 RVA 0x24284b0
void AmenitySources::ChangeAmenitiesFromGovernors(std::int32_t delta) noexcept {
    governors = AddPoints(governors, delta);
}

// Linux XP2 RVA 0x2420cf0
void AmenitySources::ChangeAmenitiesFromDistricts(std::int32_t delta) noexcept {
    districts = AddPoints(districts, delta);
}

// Linux XP2 RVA 0x242bfb0
void AmenitySources::ChangeAmenitiesFromNaturalWonders(std::int32_t delta) noexcept {
    natural_wonders = AddPoints(natural_wonders, delta);
}

// Linux XP2 RVA 0x2428ee0
void AmenitySources::ChangeAmenitiesFromTraits(std::int32_t delta) noexcept {
    traits = AddPoints(traits, delta);
}

// Linux XP2 RVA 0x241f9b0
void AmenitySources::ChangeAddAmenityPerAdjacentLuxury(std::int32_t delta) noexcept {
    add_per_adjacent_luxury = AddPoints(add_per_adjacent_luxury, delta);
}

// Linux XP2 RVA 0x242b2f0
void AmenitySources::ChangeExtraAmenityModifier(std::int32_t delta) noexcept {
    extra_per_local_luxury = AddPoints(extra_per_local_luxury, delta);
}

// Linux XP2 RVA 0x242cb50
void AmenitySources::ChangeAmenitiesFromReligionAmenitiesFollowers(std::int32_t delta) noexcept {
    per_qualifying_religion = AddPoints(per_qualifying_religion, delta);
}

// Linux XP2 RVA 0x242cb60
void AmenitySources::ChangeAmenitiesFromReligionMinimumFollowers(std::int32_t delta) noexcept {
    minimum_followers = AddPoints(minimum_followers, delta);
}

// Linux XP2 RVA 0x1fcd1a0
std::int32_t GrowthPlots::GetResourceType(const plot_yield::Plot& plot) noexcept {
    return plot.resource;
}

// Linux XP2 RVA 0x20a0de0
std::uint32_t GrowthPlots::GetResourceClassTypeHash(const plot_yield::Resource& row) noexcept {
    return row.class_hash;
}

// Linux XP2 RVA 0x1fe7d80
const plot_yield::Resource* GrowthPlots::FindResource(std::uint32_t key) const {
    const auto& resources = rules.defs.resources;
    if (key < resources.size()) return &resources[key];
    // Keep the same hash tie order as plot yields.
    for (auto it = resources.rbegin(); it != resources.rend(); ++it) {
        if (it->hash == key) return &*it;
    }
    return nullptr;
}

// Linux XP2 RVA 0x288c450
void AdjacentLuxuryVisitor::operator()(const Map::Plot* plot) const {
    if (!plot) return;
    const auto& tile = area.rules.plots.at(plot->index);
    if (area.GetResourceType(tile) == -1) return;
    const auto* row = area.FindResource(area.GetResourceType(tile));
    if (!row) throw std::invalid_argument("missing adjacent resource definition");
    if (area.GetResourceClassTypeHash(*row) == luxury_class) count = AddPoints(count, 1);
}

// Linux XP2 RVA 0x28c68f0
std::int32_t GrowthPlots::CountLocalResourceTypes(std::int32_t type, bool improved) const {
    using found_city::CityHexspace;
    std::int32_t count = 0;
    for (std::uint32_t i = 0; i < CityHexspace::GetNumPlots(); ++i) {
        const auto* plot = CityHexspace::GetPlotFromCityIndex(rules.map, city, i);
        if (!plot) continue;
        const auto* working = GetWorkingCity(plot->location);
        // Unlike housing, this branch only compares city IDs.
        if (!working || working->key.id != city.key.id) continue;
        const auto& tile = rules.plots.at(plot->index);
        const auto visible = rules.GetVisibleResource(city.key.owner, GetResourceType(tile));
        if (visible == -1 || visible != type) continue;
        if (improved && (tile.GetImprovementType() == -1 || tile.IsImprovementPillaged())) continue;
        ++count;
    }
    return count;
}

// Linux XP2 RVA 0x288b850
std::int32_t CityGrowth::GetAmenitiesFromLuxuries(const AmenitySources& sources) {
    auto total = sources.resources ? sources.resources->GetLuxuries(sources.city_id)
                                   : sources.assigned_luxuries;
    const auto* area = sources.area;
    if (sources.GetAddAmenityPerAdjacentLuxury()) {
        if (area) {
            const auto center = area->GetCity().identity.location;
            std::int32_t count = 0;
            area->rules.map.IterateRing(center.x, center.y, 1, AdjacentLuxuryVisitor{count, *area});
            total = AddPoints(total, count);
        } else {
            total = AddPoints(total, sources.adjacent_luxury_plots);
        }
    }
    if (sources.GetExtraAmenityModifier() <= 0) return total;
    if (area) {
        const auto& rows = area->rules.defs.resources;
        for (std::size_t i = 0; i < rows.size(); ++i) {
            if (area->GetResourceClassTypeHash(rows[i]) != luxury_class) continue;
            if (area->CountLocalResourceTypes(static_cast<std::int32_t>(i), true) > 0)
                total = AddPoints(total, sources.GetExtraAmenityModifier());
        }
    } else {
        for (const auto count : sources.local_luxury_counts) {
            if (count > 0) total = AddPoints(total, sources.GetExtraAmenityModifier());
        }
    }
    return total;
}

// Linux XP2 RVA 0x288c740
std::int32_t GrowthBuilding::GetEntertainmentBonusWithPower() const noexcept {
    return power_bonus;
}

// Linux XP2 RVA 0x288c750
std::int32_t RegionalBuilding::GetExtraRegionalRange() const noexcept {
    return instance ? instance->GetExtraRegionalRange() : extra_range;
}

// Linux XP2 RVA 0x288c760
std::int32_t RegionalBuilding::GetExtraRegionalEntertainment() const noexcept {
    return instance ? instance->GetExtraRegionalEntertainment() : extra_entertainment;
}

// Linux XP2 RVA 0x288c770
std::int32_t DistrictEntertainment::GetExtraEntertainment() const noexcept {
    return instance ? instance->GetExtraEntertainment() : extra;
}

// Linux XP2 RVA 0x288c780
std::optional<std::int32_t> ProjectAmenities::GetAmenitiesWhileActive() const noexcept {
    return while_active;
}

// Linux XP2 RVA 0x288b9e0
std::int32_t CityGrowth::GetAmenitiesFromEntertainment(const GrowthSources& sources) noexcept {
    const auto& amenities = sources.amenities;
    std::int32_t total = 0;
    for (const auto& building : sources.buildings) {
        const auto bonus = building.GetEntertainmentBonusWithPower();
        if (building.entertainment <= 0 && bonus <= 0) continue;
        if (building.regional_range <= 0) {
            if (building.present && !building.pillaged) {
                total = AddPoints(total, building.entertainment);
                if (amenities.fully_powered) total = AddPoints(total, bonus);
            }
            continue;
        }

        std::int32_t best = 0;
        for (const auto& copy : building.regional_copies) {
            if (!copy.present || copy.pillaged) continue;
            const auto extra = copy.has_district ? copy.GetExtraRegionalRange() : 0;
            if (copy.distance > AddPoints(building.regional_range, extra)) continue;
            auto value = AddPoints(building.entertainment, copy.fully_powered ? bonus : 0);
            if (copy.has_district) value = AddPoints(value, copy.GetExtraRegionalEntertainment());
            best = std::max(best, value);
        }
        total = AddPoints(total, best);
    }
    for (const auto& district : amenities.district_entertainment) {
        if (district.present && !district.all_pillaged) {
            total = AddPoints(total, district.GetExtraEntertainment());
            total = AddPoints(total, std::max(0, district.entertainment));
        }
    }
    if (amenities.queue) {
        const auto project = amenities.queue->GetCurrentProduction(ProductionKind::project);
        if (project != -1 && static_cast<std::size_t>(project) < amenities.projects.size()) {
            const auto value = amenities.projects[project].GetAmenitiesWhileActive();
            if (value) total = AddPoints(total, *value);
        }
    }
    return total;
}

// Linux XP2 RVA 0x288beb0
std::int32_t CityGrowth::GetAmenitiesFromReligion(const AmenitySources& sources) noexcept {
    const auto base = sources.religion;
    if (sources.GetAmenitiesFromReligionAmenitiesFollowers() <= 0 ||
        sources.GetAmenitiesFromReligionMinimumFollowers() <= 0)
        return base;
    std::int32_t qualifying = 0;
    const auto inspect = [&](std::int32_t count) {
        if (count >= sources.GetAmenitiesFromReligionMinimumFollowers())
            qualifying = AddPoints(qualifying, 1);
    };
    if (sources.faith) {
        for (const auto type : sources.religion_types) inspect(sources.faith->GetNumFollowers(type));
    } else {
        for (const auto count : sources.followers) inspect(count);
    }
    const auto bonus = std::int64_t{qualifying} * sources.GetAmenitiesFromReligionAmenitiesFollowers();
    return static_cast<std::int32_t>(base + bonus);
}

// Linux XP2 RVA 0x2aaebc0
std::int32_t CityWarWeariness::GetCityWarWeariness(std::uint32_t city) const noexcept {
    std::int32_t total = 0;
    for (const auto& row : entries) {
        if (row.city == city) total = AddPoints(total, row.amount);
    }
    return total;
}

// Linux XP2 RVA 0x288bf80
std::int32_t CityGrowth::GetAmenitiesLostFromWarWeariness(const AmenitySources& sources) noexcept {
    return sources.diplomacy ? sources.diplomacy->GetCityWarWeariness(sources.city_id)
                             : sources.war_weariness;
}

// Linux XP2 RVA 0x288ab70
std::int32_t CityGrowth::GetAmenities(
    const GrowthSources& sources, const Economic& economic) {
    if (!economic.AmenitiesEnabled()) {
        return 0;
    }
    const auto& amenities = sources.amenities;
    std::int64_t total = GetAmenitiesFromLuxuries(amenities);
    total += GetAmenitiesFromEntertainment(sources);
    total += amenities.GetAmenitiesFromEntertainmentModified();
    total += amenities.GetAmenitiesFromCivics();
    total += amenities.GetAmenitiesFromGreatPeople();
    total += amenities.GetAmenitiesFromCityStates();
    total += GetAmenitiesFromReligion(amenities);
    total += amenities.GetAmenitiesFromNationalParks();
    total += amenities.GetAmenitiesFromStartingEra();
    total += amenities.GetAmenitiesFromImprovements();
    total += amenities.GetAmenitiesFromGovernors();
    total += amenities.GetAmenitiesFromDistricts();
    total += amenities.GetAmenitiesFromNaturalWonders();
    total += amenities.GetAmenitiesFromTraits();
    total -= GetAmenitiesLostFromWarWeariness(amenities);
    total -= amenities.treasury ? amenities.treasury->GetBankruptcyAmenities() : amenities.bankruptcy;
    return static_cast<std::int32_t>(total);
}

// Linux XP2 RVA 0x288bfe0
std::int32_t CityGrowth::GetAmenitiesNeeded(const City& city, const Economic& economic) {
    return economic.GetAmenitiesNeeded(city.GetPopulation());
}

// Linux XP2 RVA 0x288aff0
Happiness CityGrowth::GetHappiness(
    const City& city, std::int32_t amenities, const Economic& economic) {
    const auto needed = economic.GetAmenitiesNeeded(city.GetPopulation());
    const auto available = economic.AmenitiesEnabled() ? amenities : 0;
    const auto surplus = static_cast<std::int64_t>(available) - needed;
    return economic.GetHappinessFromSurplusAmenities(static_cast<std::int32_t>(surplus));
}

// Linux XP2 RVA 0x288ae70
std::int32_t CityGrowth::GetHappinessGrowthModifier(
    const City& city, std::int32_t amenities, const Economic& economic) {
    return economic.GetHappinessGrowthModifier(GetHappiness(city, amenities, economic));
}

// Linux XP2 RVA 0x288ab20
std::int32_t CityGrowth::GetHousingGrowthModifier(
    const City& city, std::int32_t housing, const Economic& economic) {
    const auto surplus = std::int64_t{std::max(housing, 0)} - city.GetPopulation();
    return economic.GetHousingSurplusReduction(static_cast<std::int32_t>(surplus));
}

// Linux XP2 RVA 0x2874ab0
std::int32_t CityGrowth::GetLoyaltyLevel(std::int32_t loyalty_q8) noexcept {
    const auto loyalty = loyalty_q8 >> 8;
    constexpr std::array minimum{0, 26, 51, 76};
    constexpr std::array maximum{25, 50, 75, 100};
    for (std::size_t i = 0; i < minimum.size(); ++i) {
        if (loyalty <= maximum[i] && loyalty >= minimum[i]) {
            return static_cast<std::int32_t>(i);
        }
    }
    return -1;
}

// Linux XP2 RVA 0x288af10
std::int32_t CityGrowth::GetLoyaltyGrowthModifier(std::int32_t loyalty_q8) noexcept {
    constexpr std::array factors{0, q8_scale / 4, 3 * q8_scale / 4, q8_scale};
    const auto level = GetLoyaltyLevel(loyalty_q8);
    return level == -1 ? q8_scale : factors[level];
}

// Linux XP2 RVA 0x28e5c10
const std::int32_t* GrowthRates::FindStartEra(std::uint32_t key) const {
    const auto& rows = configuration.start_eras;
    std::size_t index = key;
    if (index >= rows.size()) {
        const auto match = std::ranges::find(rows, key, &initialization::StartEra::type);
        if (match == rows.end()) return nullptr;
        index = static_cast<std::size_t>(match - rows.begin());
    }
    if (index >= rates.size()) throw std::invalid_argument("missing start era growth rate");
    return &rates[index];
}

// Linux XP2 RVA 0x2b2be90
std::int32_t GrowthRates::GetGrowthRate() const {
    const auto era = BuildingCosts{configuration, {}}.EraIndex(configuration.start_era);
    const auto* rate = FindStartEra(static_cast<std::uint32_t>(era));
    return rate ? *rate : 1;
}

// Linux XP2 RVA 0x2420100
void CityGrowth::ChangeOtherGrowthModifier(std::int32_t delta_q8) noexcept {
    other_growth_q8 = AddPoints(other_growth_q8, delta_q8);
}

// Linux XP2 RVA 0x288b040
std::int32_t CityGrowth::GetOccupationGrowthModifier(float multiplier) noexcept {
    return FloatToQ8(multiplier);
}

// Linux XP2 RVA 0x288aeb0
std::int32_t CityGrowth::GetOtherGrowthModifier(const GrowthInputs& inputs, std::int32_t stored_q8) {
    const auto percent = inputs.start_era_rates ? inputs.start_era_rates->GetGrowthRate()
                                                : inputs.start_era_growth_percent;
    const auto era_q8 = FloatToQ8(static_cast<float>(percent) * 0.01f);
    return AddPoints(AddPoints(stored_q8, inputs.city_modifier_q8), era_q8);
}

// Linux XP2 RVA 0x288a810
std::int32_t CityGrowth::GetOverallGrowthModifier(
    const City& city, const GrowthInputs& inputs, const Economic& economic) {
    const auto happiness_percent_q8 = GetHappinessGrowthModifier(city, inputs.amenities, economic);
    const auto base = q8_scale + happiness_percent_q8 / 100;
    const auto additive = AddPoints(base, GetOtherGrowthModifier(inputs, city.growth.other_growth_q8));
    if (additive < 0) {
        return 0;
    }
    const auto housed = MultiplyQ8(additive, GetHousingGrowthModifier(city, inputs.housing, economic));
    return MultiplyQ8(housed, GetLoyaltyGrowthModifier(inputs.loyalty_q8));
}

// Linux XP2 RVA 0x288ac90
std::int32_t CityGrowth::GetTurnsUntilGrowth(
    const City& city, const GrowthInputs& inputs, const Economic& economic) {
    const auto change = FoodChange(city, inputs, economic);
    if (change <= 0) {
        return -1;
    }
    const auto threshold_q8 = economic.GetGrowthThreshold(city.population) * q8_scale;
    const auto remaining = static_cast<std::int32_t>(std::int64_t{threshold_q8} - city.growth.GetFood());
    return Turns(remaining, change);
}

// Linux XP2 RVA 0x288ada0
std::int32_t CityGrowth::GetTurnsUntilStarvation(
    const City& city, std::int32_t yield_q8, const Economic& economic) {
    const auto surplus = GetFoodSurplus(city, yield_q8, economic);
    if (surplus >= 0 || city.population < 2) {
        return -1;
    }
    const auto food_q8 = city.growth.GetFood();
    const auto deficit = static_cast<std::int32_t>(-static_cast<std::int64_t>(surplus));
    return food_q8 == 0 ? 1 : Turns(food_q8, deficit);
}

// Linux XP2 RVA 0x288a2b0
void CityGrowth::DoCityGrowth(City& city, const GrowthInputs& inputs, const Economic& economic,
    const PopulationEffects* effects, const GrowthTurn& turn) {
    const auto change = FoodChange(city, inputs, economic);
    AddGrowth(city, change, economic, effects);

    const auto now = turn.turn;
    const auto send = [&](std::int32_t& last, GrowthNotification type) {
        if (now < AddPoints(last, 10)) return;
        last = now;
        if (turn.notify) turn.notify(turn.city, type);
    };
    auto& growth = city.growth;
    if (change < 0) {
        send(growth.last_starving, GrowthNotification::starving);
    } else if (change == 0) {
        bool favored = turn.food_favored;
        if (effects) {
            const auto& workers = effects->workers;
            const auto food = std::ranges::find(workers.yields, workers.food_index, &WorkerYield::index);
            if (food != workers.yields.end()) favored = food->favored;
        }
        if (!favored) send(growth.last_food_focus, GrowthNotification::food_focus);
    }
    const auto housing = turn.housing ? turn.housing() : inputs.housing;
    if (GetHousingGrowthModifier(city, housing, economic) < q8_scale)
        send(growth.last_housing, GrowthNotification::housing);

    const auto amenities = turn.amenities ? turn.amenities() : inputs.amenities;
    const auto available = economic.AmenitiesEnabled() ? amenities : 0;
    if (available < economic.GetAmenitiesNeeded(city.GetPopulation()))
        send(growth.last_low_amenities, GrowthNotification::low_amenities);
}

// Linux XP2 RVA 0x288a900
void CityGrowth::AddGrowth(City& city, std::int32_t delta_q8, const Economic& economic,
    const PopulationEffects* effects) {
    // Standalone calculations have no Record. A bound Growth always reads
    // its parent's population and keeps food in the component itself.
    auto& growth = city.growth;
    const auto population = [&] {
        return (growth.parent ? growth.GetCity().city : city).GetPopulation();
    };
    const auto change = [&](std::int32_t delta) {
        (growth.parent ? growth.EditCity().city : city).ChangePopulation(delta, effects);
    };
    const auto old_threshold_q8 = economic.GetGrowthThreshold(population()) * q8_scale;
    auto& food = growth.food_q8;
    food = AddPoints(food, delta_q8);
    if (food >= old_threshold_q8) {
        food = static_cast<std::int32_t>(std::int64_t{food} - old_threshold_q8);
        change(1);
        const auto limit = economic.GetGrowthThreshold(population()) * q8_scale;
        if (food > limit) {
            food = AddPoints(limit, -q8_scale);
        }
    } else if (food < 0) {
        if (population() >= 2) {
            change(-1);
            const auto limit = economic.GetGrowthThreshold(population()) * q8_scale;
            food = std::max(0, AddPoints(limit, delta_q8));
        } else {
            food = 0;
        }
    }
}

void growth_command(std::istream& input, std::ostream& output) {
    std::string line;
    if (!std::getline(input, line)) {
        throw std::invalid_argument("growth requires population food_q8 speed_percent delta_q8");
    }

    std::istringstream fields(line);
    City city{ReadInteger(fields), ReadInteger(fields)};
    const auto speed_percent = ReadInteger(fields);
    const auto delta_q8 = ReadInteger(fields);
    std::string trailing;
    if (fields >> trailing || input >> trailing) {
        throw std::invalid_argument("unexpected input after growth arguments");
    }

    if (city.population < 1) throw std::invalid_argument("population must be positive");
    if (city.growth.GetFood() < 0) throw std::invalid_argument("stored food must be nonnegative");
    if (std::int64_t{city.growth.GetFood()} + delta_q8 > maximum_int)
        throw std::overflow_error("food exceeds the signed 32-bit Q8 range");
    const Economic economic{speed_percent};
    CityGrowth::AddGrowth(city, delta_q8, economic);
    output << city.population << ' ' << city.growth.GetFood() << '\n';
}

}  // namespace c6

#if 0 // XP2 scaffold
// GameCore::City::Citizens
// XP2 pending 0x286fd20
AutoVariableString c6::CityCitizens::toString() const {
    throw "TODO: reconstruct 0x286fd20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Growth
// XP2 pending 0x288c220
void GameCore::City::Growth::RestoreVisualState() {
    throw "TODO: reconstruct 0x288c220";
}
// XP2 pending 0x288c230
AutoVariableString GameCore::City::Growth::toString() const {
    throw "TODO: reconstruct 0x288c230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Building_XP2
// XP2 pending 0x2227980
c6::GrowthBuilding::GrowthBuilding() {
    throw "TODO: reconstruct 0x2227980";
}
// XP2 pending 0x22796d0
c6::GrowthBuilding::~GrowthBuilding() {
    throw "TODO: reconstruct 0x22796d0";
}
// XP2 pending 0x2279700
c6::GrowthBuilding::~GrowthBuilding() {
    throw "TODO: reconstruct 0x2279700";
}
// XP2 pending 0x2287b70
int32 c6::GrowthBuilding::GetDatabaseRowId() const {
    throw "TODO: reconstruct 0x2287b70";
}
// XP2 pending 0x22279e0
void c6::GrowthBuilding::SetDatabaseRowId(int32 rowId) {
    throw "TODO: reconstruct 0x22279e0";
}
// XP2 pending 0x22b2920
void c6::GrowthBuilding::SetCollectionIndex(uint32 index) {
    throw "TODO: reconstruct 0x22b2920";
}
// XP2 pending 0x20a3030
uint32 c6::GrowthBuilding::GetTypeHash() const {
    throw "TODO: reconstruct 0x20a3030";
}
// XP2 pending 0x231b0b0
const char * c6::GrowthBuilding::GetTypeName() const {
    throw "TODO: reconstruct 0x231b0b0";
}
// XP2 pending 0x21d5410
bool c6::GrowthBuilding::IsBlocksCoastalFlooding() const {
    throw "TODO: reconstruct 0x21d5410";
}
// XP2 pending 0x22279f0
void c6::GrowthBuilding::SetIsBlocksCoastalFlooding(bool blocksCoastalFlooding) {
    throw "TODO: reconstruct 0x22279f0";
}
// XP2 pending 0x28696c0
bool c6::GrowthBuilding::IsBridge() const {
    throw "TODO: reconstruct 0x28696c0";
}
// XP2 pending 0x2227a00
void c6::GrowthBuilding::SetIsBridge(bool bridge) {
    throw "TODO: reconstruct 0x2227a00";
}
// XP2 pending 0x277ebc0
uint32 c6::GrowthBuilding::GetBuildingTypeHash() const {
    throw "TODO: reconstruct 0x277ebc0";
}
// XP2 pending 0x21ee370
void c6::GrowthBuilding::SetBuildingType(const char * buildingType) {
    throw "TODO: reconstruct 0x21ee370";
}
// XP2 pending 0x2a3e3f0
bool c6::GrowthBuilding::IsCanalWonder() const {
    throw "TODO: reconstruct 0x2a3e3f0";
}
// XP2 pending 0x2227a10
void c6::GrowthBuilding::SetIsCanalWonder(bool canalWonder) {
    throw "TODO: reconstruct 0x2227a10";
}
// XP2 pending 0x285f830
int32 c6::GrowthBuilding::GetCostMultiplierPerSeaLevel() const {
    throw "TODO: reconstruct 0x285f830";
}
// XP2 pending 0x2227a20
void c6::GrowthBuilding::SetCostMultiplierPerSeaLevel(int32 costMultiplierPerSeaLevel) {
    throw "TODO: reconstruct 0x2227a20";
}
// XP2 pending 0x285f820
int32 c6::GrowthBuilding::GetCostMultiplierPerTile() const {
    throw "TODO: reconstruct 0x285f820";
}
// XP2 pending 0x2227a30
void c6::GrowthBuilding::SetCostMultiplierPerTile(int32 costMultiplierPerTile) {
    throw "TODO: reconstruct 0x2227a30";
}
// XP2 pending 0x2227a40
void c6::GrowthBuilding::SetEntertainmentBonusWithPower(int32 entertainmentBonusWithPower) {
    throw "TODO: reconstruct 0x2227a40";
}
// XP2 pending 0x242d240
bool c6::GrowthBuilding::IsNuclearReactor() const {
    throw "TODO: reconstruct 0x242d240";
}
// XP2 pending 0x2227a50
void c6::GrowthBuilding::SetIsNuclearReactor(bool nuclearReactor) {
    throw "TODO: reconstruct 0x2227a50";
}
// XP2 pending 0x28e1190
bool c6::GrowthBuilding::IsPillage() const {
    throw "TODO: reconstruct 0x28e1190";
}
// XP2 pending 0x2227a60
void c6::GrowthBuilding::SetIsPillage(bool pillage) {
    throw "TODO: reconstruct 0x2227a60";
}
// XP2 pending 0x2227a70
void c6::GrowthBuilding::SetIsPreventsDrought(bool preventsDrought) {
    throw "TODO: reconstruct 0x2227a70";
}
// XP2 pending 0x2dea3d0
bool c6::GrowthBuilding::IsPreventsFloods() const {
    throw "TODO: reconstruct 0x2dea3d0";
}
// XP2 pending 0x2227a80
void c6::GrowthBuilding::SetIsPreventsFloods(bool preventsFloods) {
    throw "TODO: reconstruct 0x2227a80";
}
// XP2 pending 0x21d5400
int32 c6::GrowthBuilding::GetRequiredPower() const {
    throw "TODO: reconstruct 0x21d5400";
}
// XP2 pending 0x2227a90
void c6::GrowthBuilding::SetRequiredPower(int32 requiredPower) {
    throw "TODO: reconstruct 0x2227a90";
}
// XP2 pending 0x21ee3b0
void c6::GrowthBuilding::SetResourceTypeConvertedToPower(const char * resourceTypeConvertedToPower) {
    throw "TODO: reconstruct 0x21ee3b0";
}
// XP2 pending 0x20a12b0
const GameCore::Definition::Building * c6::GrowthBuilding::GetBuildingReference() const {
    throw "TODO: reconstruct 0x20a12b0";
}
// XP2 pending 0x2287b90
void c6::GrowthBuilding::SetBuildingReference(const GameCore::Definition::Building * buildingReference) {
    throw "TODO: reconstruct 0x2287b90";
}
// XP2 pending 0x20a1270
const GameCore::Definition::Resource * c6::GrowthBuilding::GetResourceTypeConvertedToPowerReference() const {
    throw "TODO: reconstruct 0x20a1270";
}
// XP2 pending 0x2287bc0
void c6::GrowthBuilding::SetResourceTypeConvertedToPowerReference(const GameCore::Definition::Resource * resourceTypeConvertedToPowerReference) {
    throw "TODO: reconstruct 0x2287bc0";
}
// XP2 pending 0x231b080
void c6::GrowthBuilding::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    throw "TODO: reconstruct 0x231b080";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>
// XP2 pending 0x2247310
c6::GrowthPlots::DefinitionCollectionWithTypeIndex() {
    throw "TODO: reconstruct 0x2247310";
}
// XP2 pending 0x22481f0
c6::GrowthPlots::~DefinitionCollectionWithTypeIndex() {
    throw "TODO: reconstruct 0x22481f0";
}
// XP2 pending 0x22a4500
void c6::GrowthPlots::clear() {
    throw "TODO: reconstruct 0x22a4500";
}
// XP2 pending 0x22fcc80
void c6::GrowthPlots::reserve(uint32_t count) {
    throw "TODO: reconstruct 0x22fcc80";
}
// XP2 pending 0x22fccc0
void c6::GrowthPlots::push_back(GameCore::Definition::Resource * value) {
    throw "TODO: reconstruct 0x22fccc0";
}
// XP2 pending 0x231dd60
c6::GrowthPlots::iterator c6::GrowthPlots::begin() {
    throw "TODO: reconstruct 0x231dd60";
}
// XP2 pending 0x1ffc5e0
c6::GrowthPlots::const_iterator c6::GrowthPlots::begin() const {
    throw "TODO: reconstruct 0x1ffc5e0";
}
// XP2 pending 0x231dd70
c6::GrowthPlots::iterator c6::GrowthPlots::end() {
    throw "TODO: reconstruct 0x231dd70";
}
// XP2 pending 0x1ffc5f0
c6::GrowthPlots::const_iterator c6::GrowthPlots::end() const {
    throw "TODO: reconstruct 0x1ffc5f0";
}
// XP2 pending 0x1fe6ab0
const GameCore::Definition::Resource * c6::GrowthPlots::At(uint32_t index) const {
    throw "TODO: reconstruct 0x1fe6ab0";
}
// XP2 pending 0x2283720
const GameCore::Definition::Resource * c6::GrowthPlots::AtRow(int32_t rowid) const {
    throw "TODO: reconstruct 0x2283720";
}
// XP2 pending 0x2b74a20
int32_t c6::GrowthPlots::FindIndex(uint32_t uiHashOrIndex) const {
    throw "TODO: reconstruct 0x2b74a20";
}
// XP2 pending 0x1ff90b0
uint32_t c6::GrowthPlots::size() const {
    throw "TODO: reconstruct 0x1ff90b0";
}
// XP2 pending 0x1fe3fa0
uint32_t c6::GrowthPlots::GetCount() const {
    throw "TODO: reconstruct 0x1fe3fa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra>
// XP2 pending 0x22474c0
c6::GrowthRates::DefinitionCollectionWithTypeIndex() {
    throw "TODO: reconstruct 0x22474c0";
}
// XP2 pending 0x2247e90
c6::GrowthRates::~DefinitionCollectionWithTypeIndex() {
    throw "TODO: reconstruct 0x2247e90";
}
// XP2 pending 0x22a50d0
void c6::GrowthRates::clear() {
    throw "TODO: reconstruct 0x22a50d0";
}
// XP2 pending 0x23065c0
void c6::GrowthRates::reserve(uint32_t count) {
    throw "TODO: reconstruct 0x23065c0";
}
// XP2 pending 0x2306610
void c6::GrowthRates::push_back(GameCore::Definition::StartEra * value) {
    throw "TODO: reconstruct 0x2306610";
}
// XP2 pending 0x231e520
c6::GrowthRates::iterator c6::GrowthRates::begin() {
    throw "TODO: reconstruct 0x231e520";
}
// XP2 pending 0x2965050
c6::GrowthRates::const_iterator c6::GrowthRates::begin() const {
    throw "TODO: reconstruct 0x2965050";
}
// XP2 pending 0x231e530
c6::GrowthRates::iterator c6::GrowthRates::end() {
    throw "TODO: reconstruct 0x231e530";
}
// XP2 pending 0x2965060
c6::GrowthRates::const_iterator c6::GrowthRates::end() const {
    throw "TODO: reconstruct 0x2965060";
}
// XP2 pending 0x29d4460
const GameCore::Definition::StartEra * c6::GrowthRates::At(uint32_t index) const {
    throw "TODO: reconstruct 0x29d4460";
}
// XP2 pending 0x2291a60
const GameCore::Definition::StartEra * c6::GrowthRates::AtRow(int32_t rowid) const {
    throw "TODO: reconstruct 0x2291a60";
}
// XP2 pending 0x2306600
uint32_t c6::GrowthRates::size() const {
    throw "TODO: reconstruct 0x2306600";
}
// XP2 pending 0x29fb720
uint32_t c6::GrowthRates::GetCount() const {
    throw "TODO: reconstruct 0x29fb720";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Project
// XP2 pending 0x2241fc0
c6::ProjectAmenities::ProjectAmenities() {
    throw "TODO: reconstruct 0x2241fc0";
}
// XP2 pending 0x227eac0
c6::ProjectAmenities::~ProjectAmenities() {
    throw "TODO: reconstruct 0x227eac0";
}
// XP2 pending 0x227eba0
c6::ProjectAmenities::~ProjectAmenities() {
    throw "TODO: reconstruct 0x227eba0";
}
// XP2 pending 0x210e3b0
int32 c6::ProjectAmenities::GetDatabaseRowId() const {
    throw "TODO: reconstruct 0x210e3b0";
}
// XP2 pending 0x22421d0
void c6::ProjectAmenities::SetDatabaseRowId(int32 rowId) {
    throw "TODO: reconstruct 0x22421d0";
}
// XP2 pending 0x1fe2770
uint32 c6::ProjectAmenities::GetCollectionIndex() const {
    throw "TODO: reconstruct 0x1fe2770";
}
// XP2 pending 0x22f1150
void c6::ProjectAmenities::SetCollectionIndex(uint32 index) {
    throw "TODO: reconstruct 0x22f1150";
}
// XP2 pending 0x1fe2840
uint32 c6::ProjectAmenities::GetTypeHash() const {
    throw "TODO: reconstruct 0x1fe2840";
}
// XP2 pending 0x20e2c50
const char * c6::ProjectAmenities::GetTypeName() const {
    throw "TODO: reconstruct 0x20e2c50";
}
// XP2 pending 0x2205d80
void c6::ProjectAmenities::SetAdvisorType(const char * advisorType) {
    throw "TODO: reconstruct 0x2205d80";
}
// XP2 pending 0x22421e0
void c6::ProjectAmenities::SetAmenitiesWhileActive(const GameCore::Optional<int> & amenitiesWhileActive) {
    throw "TODO: reconstruct 0x22421e0";
}
// XP2 pending 0x20a0f90
int32 c6::ProjectAmenities::GetCost() const {
    throw "TODO: reconstruct 0x20a0f90";
}
// XP2 pending 0x22421f0
void c6::ProjectAmenities::SetCost(int32 cost) {
    throw "TODO: reconstruct 0x22421f0";
}
// XP2 pending 0x285f860
uint32 c6::ProjectAmenities::GetCostProgressionModelHash() const {
    throw "TODO: reconstruct 0x285f860";
}
// XP2 pending 0x2205de0
void c6::ProjectAmenities::SetCostProgressionModel(const char * costProgressionModel) {
    throw "TODO: reconstruct 0x2205de0";
}
// XP2 pending 0x285f870
int32 c6::ProjectAmenities::GetCostProgressionParam1() const {
    throw "TODO: reconstruct 0x285f870";
}
// XP2 pending 0x2242200
void c6::ProjectAmenities::SetCostProgressionParam1(int32 costProgressionParam1) {
    throw "TODO: reconstruct 0x2242200";
}
// XP2 pending 0x2205e20
void c6::ProjectAmenities::SetDescription(const char * description) {
    throw "TODO: reconstruct 0x2205e20";
}
// XP2 pending 0x1fe2780
GameCore::Optional<int> c6::ProjectAmenities::GetMaxPlayerInstances() const {
    throw "TODO: reconstruct 0x1fe2780";
}
// XP2 pending 0x2242210
void c6::ProjectAmenities::SetMaxPlayerInstances(const GameCore::Optional<int> & maxPlayerInstances) {
    throw "TODO: reconstruct 0x2242210";
}
// XP2 pending 0x277ea20
const char * c6::ProjectAmenities::GetName() const {
    throw "TODO: reconstruct 0x277ea20";
}
// XP2 pending 0x2205e80
void c6::ProjectAmenities::SetName(const char * name) {
    throw "TODO: reconstruct 0x2205e80";
}
// XP2 pending 0x21d60e0
bool c6::ProjectAmenities::IsOuterDefenseRepair() const {
    throw "TODO: reconstruct 0x21d60e0";
}
// XP2 pending 0x2242220
void c6::ProjectAmenities::SetIsOuterDefenseRepair(bool outerDefenseRepair) {
    throw "TODO: reconstruct 0x2242220";
}
// XP2 pending 0x2205ea0
void c6::ProjectAmenities::SetPopupText(const char * popupText) {
    throw "TODO: reconstruct 0x2205ea0";
}
// XP2 pending 0x2205f00
void c6::ProjectAmenities::SetPrereqCivic(const char * prereqCivic) {
    throw "TODO: reconstruct 0x2205f00";
}
// XP2 pending 0x2205f70
void c6::ProjectAmenities::SetPrereqDistrict(const char * prereqDistrict) {
    throw "TODO: reconstruct 0x2205f70";
}
// XP2 pending 0x2205fe0
void c6::ProjectAmenities::SetPrereqResource(const char * prereqResource) {
    throw "TODO: reconstruct 0x2205fe0";
}
// XP2 pending 0x2206050
void c6::ProjectAmenities::SetPrereqTech(const char * prereqTech) {
    throw "TODO: reconstruct 0x2206050";
}
// XP2 pending 0x1fe4b30
const char * c6::ProjectAmenities::GetProjectType() const {
    throw "TODO: reconstruct 0x1fe4b30";
}
// XP2 pending 0x21d5fc0
uint32 c6::ProjectAmenities::GetProjectTypeHash() const {
    throw "TODO: reconstruct 0x21d5fc0";
}
// XP2 pending 0x22060c0
void c6::ProjectAmenities::SetProjectType(const char * projectType) {
    throw "TODO: reconstruct 0x22060c0";
}
// XP2 pending 0x2206100
void c6::ProjectAmenities::SetRequiredBuilding(const char * requiredBuilding) {
    throw "TODO: reconstruct 0x2206100";
}
// XP2 pending 0x29e1310
const char * c6::ProjectAmenities::GetShortName() const {
    throw "TODO: reconstruct 0x29e1310";
}
// XP2 pending 0x2206170
void c6::ProjectAmenities::SetShortName(const char * shortName) {
    throw "TODO: reconstruct 0x2206170";
}
// XP2 pending 0x20a0f80
bool c6::ProjectAmenities::IsSpaceRace() const {
    throw "TODO: reconstruct 0x20a0f80";
}
// XP2 pending 0x2242240
void c6::ProjectAmenities::SetIsSpaceRace(bool spaceRace) {
    throw "TODO: reconstruct 0x2242240";
}
// XP2 pending 0x1fe2850
bool c6::ProjectAmenities::IsUnlocksFromEffect() const {
    throw "TODO: reconstruct 0x1fe2850";
}
// XP2 pending 0x2242260
void c6::ProjectAmenities::SetIsUnlocksFromEffect(bool unlocksFromEffect) {
    throw "TODO: reconstruct 0x2242260";
}
// XP2 pending 0x2206190
void c6::ProjectAmenities::SetVisualBuildingType(const char * visualBuildingType) {
    throw "TODO: reconstruct 0x2206190";
}
// XP2 pending 0x20a0fa0
bool c6::ProjectAmenities::IsWMD() const {
    throw "TODO: reconstruct 0x20a0fa0";
}
// XP2 pending 0x2242280
void c6::ProjectAmenities::SetIsWMD(bool wMD) {
    throw "TODO: reconstruct 0x2242280";
}
// XP2 pending 0x21d5fd0
const GameCore::Definition::ProjectPrereqReferenceCollection & c6::ProjectAmenities::GetAntecedantProjectCollectionReference() const {
    throw "TODO: reconstruct 0x21d5fd0";
}
// XP2 pending 0x229aee0
void c6::ProjectAmenities::SetAntecedantProjectCollectionReference(GameCore::Definition::ProjectPrereqReferenceCollection && antecedantProjectCollectionReference) {
    throw "TODO: reconstruct 0x229aee0";
}
// XP2 pending 0x21d6080
const GameCore::Definition::Project_GreatPersonPointReferenceCollection & c6::ProjectAmenities::GetGreatPersonPointsReference() const {
    throw "TODO: reconstruct 0x21d6080";
}
// XP2 pending 0x229b260
void c6::ProjectAmenities::SetGreatPersonPointsReference(GameCore::Definition::Project_GreatPersonPointReferenceCollection && greatPersonPointsReference) {
    throw "TODO: reconstruct 0x229b260";
}
// XP2 pending 0x1fe28a0
const GameCore::Definition::Civic * c6::ProjectAmenities::GetPrereqCivicReference() const {
    throw "TODO: reconstruct 0x1fe28a0";
}
// XP2 pending 0x229b320
void c6::ProjectAmenities::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) {
    throw "TODO: reconstruct 0x229b320";
}
// XP2 pending 0x1fe28d0
const GameCore::Definition::District * c6::ProjectAmenities::GetPrereqDistrictReference() const {
    throw "TODO: reconstruct 0x1fe28d0";
}
// XP2 pending 0x229b350
void c6::ProjectAmenities::SetPrereqDistrictReference(const GameCore::Definition::District * prereqDistrictReference) {
    throw "TODO: reconstruct 0x229b350";
}
// XP2 pending 0x1fe28f0
const GameCore::Definition::ProjectPrereqReferenceCollection & c6::ProjectAmenities::GetPrereqProjectCollectionReference() const {
    throw "TODO: reconstruct 0x1fe28f0";
}
// XP2 pending 0x229b380
void c6::ProjectAmenities::SetPrereqProjectCollectionReference(GameCore::Definition::ProjectPrereqReferenceCollection && prereqProjectCollectionReference) {
    throw "TODO: reconstruct 0x229b380";
}
// XP2 pending 0x21d5ff0
const GameCore::Definition::Resource * c6::ProjectAmenities::GetPrereqResourceReference() const {
    throw "TODO: reconstruct 0x21d5ff0";
}
// XP2 pending 0x229b3b0
void c6::ProjectAmenities::SetPrereqResourceReference(const GameCore::Definition::Resource * prereqResourceReference) {
    throw "TODO: reconstruct 0x229b3b0";
}
// XP2 pending 0x1fe28c0
const GameCore::Definition::Technology * c6::ProjectAmenities::GetPrereqTechReference() const {
    throw "TODO: reconstruct 0x1fe28c0";
}
// XP2 pending 0x229b3e0
void c6::ProjectAmenities::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) {
    throw "TODO: reconstruct 0x229b3e0";
}
// XP2 pending 0x1fe28e0
const GameCore::Definition::Building * c6::ProjectAmenities::GetRequiredBuildingReference() const {
    throw "TODO: reconstruct 0x1fe28e0";
}
// XP2 pending 0x229b410
void c6::ProjectAmenities::SetRequiredBuildingReference(const GameCore::Definition::Building * requiredBuildingReference) {
    throw "TODO: reconstruct 0x229b410";
}
// XP2 pending 0x285f7a0
const GameCore::Definition::Building * c6::ProjectAmenities::GetVisualBuildingReference() const {
    throw "TODO: reconstruct 0x285f7a0";
}
// XP2 pending 0x229b440
void c6::ProjectAmenities::SetVisualBuildingReference(const GameCore::Definition::Building * visualBuildingReference) {
    throw "TODO: reconstruct 0x229b440";
}
// XP2 pending 0x285f750
const GameCore::Definition::Project_YieldConversionReferenceCollection & c6::ProjectAmenities::GetYieldConversionsCollectionReference() const {
    throw "TODO: reconstruct 0x285f750";
}
// XP2 pending 0x229b730
void c6::ProjectAmenities::SetYieldConversionsCollectionReference(GameCore::Definition::Project_YieldConversionReferenceCollection && yieldConversionsCollectionReference) {
    throw "TODO: reconstruct 0x229b730";
}
// XP2 pending 0x231d560
void c6::ProjectAmenities::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    throw "TODO: reconstruct 0x231d560";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Economic::Instance
// XP2 pending 0x2be5c70
GameCore::Rules::Economic::Instance::~Instance() {
    throw "TODO: reconstruct 0x2be5c70";
}
// XP2 pending 0x2be2e10
GameCore::Rules::Economic::Instance::Instance() {
    throw "TODO: reconstruct 0x2be2e10";
}
// XP2 pending 0x2be2de0
bool GameCore::Rules::Economic::Instance::IsKindOf(uint uiType) const {
    throw "TODO: reconstruct 0x2be2de0";
}
// XP2 pending 0x2be2e00
bool GameCore::Rules::Economic::Instance::IsFinalKindOf(uint uiType) const {
    throw "TODO: reconstruct 0x2be2e00";
}
// XP2 pending 0x2be5c90
uint GameCore::Rules::Economic::Instance::GetID() const {
    throw "TODO: reconstruct 0x2be5c90";
}
// XP2 pending 0x2be2e70
void GameCore::Rules::Economic::Instance::Uninitialize() {
    throw "TODO: reconstruct 0x2be2e70";
}
// XP2 pending 0x2be2e30
void GameCore::Rules::Economic::Instance::Read(Serialization::IStream & stream) {
    throw "TODO: reconstruct 0x2be2e30";
}
// XP2 pending 0x2be2e40
void GameCore::Rules::Economic::Instance::Write(Serialization::OStream & stream) {
    throw "TODO: reconstruct 0x2be2e40";
}
// XP2 pending 0x2be36f0
bool GameCore::Rules::Economic::Instance::IsPopulationDistrict(GameCore::DistrictTypes eDistrict) {
    throw "TODO: reconstruct 0x2be36f0";
}
// XP2 pending 0x2be3930
int GameCore::Rules::Economic::Instance::AdjustForGameSpeedInverted(int iStandardSpeedValue) {
    throw "TODO: reconstruct 0x2be3930";
}
// XP2 pending 0x2be52f0
int GameCore::Rules::Economic::Instance::GetFavorForEmergency() {
    throw "TODO: reconstruct 0x2be52f0";
}
// XP2 pending 0x2be5300
int GameCore::Rules::Economic::Instance::GetPlayerFavorForMemberSucceedEmergency(GameCore::PlayerTypes ePlayer) {
    throw "TODO: reconstruct 0x2be5300";
}
// XP2 pending 0x2be5350
int GameCore::Rules::Economic::Instance::GetPlayerFavorForTargetSucceedEmergency(GameCore::PlayerTypes ePlayer) {
    throw "TODO: reconstruct 0x2be5350";
}
#endif // XP2 scaffold
