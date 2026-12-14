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

// Linux XP2 RVA 0x1fe6ab0
const GameCore::Definition::Resource* GrowthPlots::At(std::uint32_t index) const noexcept {
    return index < rules.defs.resources.size() ? &rules.defs.resources[index] : nullptr;
}

// Linux XP2 RVA 0x2b74a20
std::int32_t GrowthPlots::FindIndex(std::uint32_t key) const noexcept {
    const auto* row = FindResource(key);
    return row ? static_cast<std::int32_t>(row->GetCollectionIndex()) : -1;
}

// Linux XP2 RVA 0x1ff90b0
std::uint32_t GrowthPlots::size() const noexcept {
    return static_cast<std::uint32_t>(rules.defs.resources.size());
}

// Linux XP2 RVA 0x1fe3fa0
std::uint32_t GrowthPlots::GetCount() const noexcept {
    return size();
}

// Linux XP2 RVA 0x1fe7d80
const plot_yield::Resource* GrowthPlots::FindResource(std::uint32_t key) const noexcept {
    const auto& resources = rules.defs.resources;
    if (const auto* row = At(key)) return row;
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

// Linux XP2 RVA 0x20a3030
std::uint32_t GrowthBuilding::GetTypeHash() const noexcept {
    return building_type_hash;
}

// Linux XP2 RVA 0x21d5410
bool GrowthBuilding::IsBlocksCoastalFlooding() const noexcept {
    return blocks_coastal_flooding;
}

// Linux XP2 RVA 0x28696c0
bool GrowthBuilding::IsBridge() const noexcept {
    return bridge;
}

// Linux XP2 RVA 0x277ebc0
std::uint32_t GrowthBuilding::GetBuildingTypeHash() const noexcept {
    return building_type_hash;
}

// Linux XP2 RVA 0x2a3e3f0
bool GrowthBuilding::IsCanalWonder() const noexcept {
    return canal_wonder;
}

// Linux XP2 RVA 0x285f830
std::int32_t GrowthBuilding::GetCostMultiplierPerSeaLevel() const noexcept {
    return cost_per_sea_level;
}

// Linux XP2 RVA 0x285f820
std::int32_t GrowthBuilding::GetCostMultiplierPerTile() const noexcept {
    return cost_per_tile;
}

// Linux XP2 RVA 0x242d240
bool GrowthBuilding::IsNuclearReactor() const noexcept {
    return nuclear_reactor;
}

// Linux XP2 RVA 0x28e1190
bool GrowthBuilding::IsPillage() const noexcept {
    return pillage;
}

// Linux XP2 RVA 0x2dea3d0
bool GrowthBuilding::IsPreventsFloods() const noexcept {
    return prevents_floods;
}

// Linux XP2 RVA 0x21d5400
std::int32_t GrowthBuilding::GetRequiredPower() const noexcept {
    return required_power;
}

// Linux XP2 RVA 0x20a1270
const GameCore::Definition::Resource* GrowthBuilding::GetResourceTypeConvertedToPowerReference() const noexcept {
    return resource_converted_to_power;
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

// Linux XP2 RVA 0x1fe2770
std::uint32_t ProjectAmenities::GetCollectionIndex() const noexcept {
    return collection_index;
}

// Linux XP2 RVA 0x1fe2840
std::uint32_t ProjectAmenities::GetTypeHash() const noexcept {
    return hash;
}

// Linux XP2 RVA 0x20e2c50
const char* ProjectAmenities::GetTypeName() const noexcept {
    return type.c_str();
}

// Linux XP2 RVA 0x20a0f90
std::int32_t ProjectAmenities::GetCost() const noexcept {
    return cost;
}

// Linux XP2 RVA 0x285f860
std::uint32_t ProjectAmenities::GetCostProgressionModelHash() const noexcept {
    return cost_progression_model_hash;
}

// Linux XP2 RVA 0x285f870
std::int32_t ProjectAmenities::GetCostProgressionParam1() const noexcept {
    return parameter;
}

// Linux XP2 RVA 0x1fe2780
std::optional<std::int32_t> ProjectAmenities::GetMaxPlayerInstances() const noexcept {
    return player_limit;
}

// Linux XP2 RVA 0x21d60e0
bool ProjectAmenities::IsOuterDefenseRepair() const noexcept {
    return outer_repair;
}

// Linux XP2 RVA 0x1fe4b30
const char* ProjectAmenities::GetProjectType() const noexcept {
    return type.c_str();
}

// Linux XP2 RVA 0x21d5fc0
std::uint32_t ProjectAmenities::GetProjectTypeHash() const noexcept {
    return hash;
}

// Linux XP2 RVA 0x29e1310
const char* ProjectAmenities::GetShortName() const noexcept {
    return short_name.c_str();
}

// Linux XP2 RVA 0x20a0f80
bool ProjectAmenities::IsSpaceRace() const noexcept {
    return space_race;
}

// Linux XP2 RVA 0x1fe2850
bool ProjectAmenities::IsUnlocksFromEffect() const noexcept {
    return unlocks_from_effect;
}

// Linux XP2 RVA 0x21d6080
const ProjectAmenities::Points& ProjectAmenities::GetGreatPersonPointsReference() const noexcept {
    return great_person_points;
}

// Linux XP2 RVA 0x1fe28a0
const GameCore::Definition::Civic* ProjectAmenities::GetPrereqCivicReference() const noexcept {
    return prereq_civic;
}

// Linux XP2 RVA 0x1fe28d0
const GameCore::Definition::District* ProjectAmenities::GetPrereqDistrictReference() const noexcept {
    return prereq_district;
}

// Linux XP2 RVA 0x1fe28f0
const ProjectAmenities::Prereqs& ProjectAmenities::GetPrereqProjectCollectionReference() const noexcept {
    return prereq_projects;
}

// Linux XP2 RVA 0x21d5ff0
const GameCore::Definition::Resource* ProjectAmenities::GetPrereqResourceReference() const noexcept {
    return prereq_resource;
}

// Linux XP2 RVA 0x1fe28c0
const GameCore::Definition::Technology* ProjectAmenities::GetPrereqTechReference() const noexcept {
    return prereq_tech;
}

// Linux XP2 RVA 0x1fe28e0
const GameCore::Definition::Building* ProjectAmenities::GetRequiredBuildingReference() const noexcept {
    return required_building_reference;
}

// Linux XP2 RVA 0x285f750
const ProjectAmenities::Conversions& ProjectAmenities::GetYieldConversionsCollectionReference() const noexcept {
    return yield_conversions;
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

// Linux XP2 RVA 0x29d4460
const initialization::StartEra* GrowthRates::At(std::uint32_t index) const noexcept {
    return index < configuration.start_eras.size() ? &configuration.start_eras[index] : nullptr;
}

// Linux XP2 RVA 0x2306600
std::uint32_t GrowthRates::size() const noexcept {
    return static_cast<std::uint32_t>(configuration.start_eras.size());
}

// Linux XP2 RVA 0x29fb720
std::uint32_t GrowthRates::GetCount() const noexcept {
    return size();
}

// Linux XP2 RVA 0x28e5c10
const std::int32_t* GrowthRates::FindStartEra(std::uint32_t key) const {
    const auto& rows = configuration.start_eras;
    std::size_t index = key;
    if (!At(key)) {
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
    /* XP2 assembly
    0x286fd20: push   r14
    0x286fd22: push   rbx
    0x286fd23: push   rax
    0x286fd24: mov    r14,rsi
    0x286fd27: mov    rbx,rdi
    0x286fd2a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x286fd2f: mov    esi,0x40
    0x286fd34: mov    rdi,rbx
    0x286fd37: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x286fd3c: mov    edx,DWORD PTR [r14+0x68]
    0x286fd40: mov    ecx,DWORD PTR [r14+0x6c]
    0x286fd44: lea    rsi,[rip+0x6b176b]        # 2f214b6 <typeinfo name for GameCore::City::Citizens::TryAssignAllWorkers(bool)::$_0+0x36>
    0x286fd4b: xor    eax,eax
    0x286fd4d: mov    rdi,rbx
    0x286fd50: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x286fd55: lea    rsi,[rip+0x6b1795]        # 2f214f1 <typeinfo name for GameCore::City::Citizens::TryAssignAllWorkers(bool)::$_0+0x71>
    0x286fd5c: mov    rdi,rbx
    0x286fd5f: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x286fd64: lea    rsi,[r14+0x8]
    0x286fd68: mov    rdi,rbx
    0x286fd6b: call   1e26ee0 <AutoVariableString& operator<< <int, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x286fd70: lea    rsi,[rip+0x6b178d]        # 2f21504 <typeinfo name for GameCore::City::Citizens::TryAssignAllWorkers(bool)::$_0+0x84>
    0x286fd77: mov    rdi,rbx
    0x286fd7a: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x286fd7f: add    r14,0x20
    0x286fd83: mov    rdi,rbx
    0x286fd86: mov    rsi,r14
    0x286fd89: call   1e26ee0 <AutoVariableString& operator<< <int, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x286fd8e: mov    rax,rbx
    0x286fd91: add    rsp,0x8
    0x286fd95: pop    rbx
    0x286fd96: pop    r14
    0x286fd98: ret
    0x286fd99: mov    r14,rax
    0x286fd9c: mov    rdi,rbx
    0x286fd9f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x286fda4: mov    rdi,r14
    0x286fda7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x286fd20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Growth
// XP2 pending 0x288c220
void c6::CityGrowth::RestoreVisualState() {
    /* XP2 assembly
    0x288c220: jmp    1ebcf60 <GameCore::City::Growth::BroadcastPopulationChange()@plt>
    */
    throw "TODO: reconstruct 0x288c220";
}
// XP2 pending 0x288c230
AutoVariableString c6::CityGrowth::toString() const {
    /* XP2 assembly
    0x288c230: push   rbp
    0x288c231: push   r14
    0x288c233: push   rbx
    0x288c234: sub    rsp,0x10
    0x288c238: mov    rbx,rsi
    0x288c23b: mov    r14,rdi
    0x288c23e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x288c243: mov    esi,0x40
    0x288c248: mov    rdi,r14
    0x288c24b: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x288c250: mov    rdi,rbx
    0x288c253: sub    rdi,0xffffffffffffff80
    0x288c257: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x288c25c: mov    ebp,eax
    0x288c25e: mov    rdi,rsp
    0x288c261: mov    esi,0x64
    0x288c266: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x288c26b: lea    rsi,[rbx+0x84]
    0x288c272: lea    rdi,[rsp+0x8]
    0x288c277: mov    rdx,rsp
    0x288c27a: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x288c27f: lea    rdi,[rsp+0x8]
    0x288c284: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x288c289: mov    ecx,eax
    0x288c28b: lea    rsi,[rip+0x696754]        # 2f229e6 <typeinfo name for GameCore::City::Growth::GetAmenitiesFromLuxuries() const::$_0+0x1b6>
    0x288c292: xor    eax,eax
    0x288c294: mov    rdi,r14
    0x288c297: mov    edx,ebp
    0x288c299: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x288c29e: lea    rsi,[rip+0x696767]        # 2f22a0c <typeinfo name for GameCore::City::Growth::GetAmenitiesFromLuxuries() const::$_0+0x1dc>
    0x288c2a5: mov    rdi,r14
    0x288c2a8: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x288c2ad: add    rbx,0x8
    0x288c2b1: mov    rdi,r14
    0x288c2b4: mov    rsi,rbx
    0x288c2b7: call   1eb2630 <AutoVariableString& operator<< <GameCore::City::FeatureAppealModifier, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<GameCore::City::FeatureAppealModifier, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x288c2bc: mov    rax,r14
    0x288c2bf: add    rsp,0x10
    0x288c2c3: pop    rbx
    0x288c2c4: pop    r14
    0x288c2c6: pop    rbp
    0x288c2c7: ret
    0x288c2c8: jmp    288c2ca
    0x288c2ca: mov    rbx,rax
    0x288c2cd: mov    rdi,r14
    0x288c2d0: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x288c2d5: mov    rdi,rbx
    0x288c2d8: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x288c230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Building_XP2
// XP2 pending 0x2227980
c6::GrowthBuilding::GrowthBuilding() {
    /* XP2 assembly
    0x2227980: push   r15
    0x2227982: push   r14
    0x2227984: push   rbx
    0x2227985: mov    rbx,rdi
    0x2227988: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222798d: mov    rax,QWORD PTR [rip+0x18f12bc]        # 3b18c50 <vtable for GameCore::Definition::Building_XP2+0xf4ea8>
    0x2227994: add    rax,0x10
    0x2227998: mov    QWORD PTR [rbx],rax
    0x222799b: lea    r14,[rbx+0x30]
    0x222799f: mov    rdi,r14
    0x22279a2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22279a7: lea    rdi,[rbx+0x38]
    0x22279ab: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22279b0: pop    rbx
    0x22279b1: pop    r14
    0x22279b3: pop    r15
    0x22279b5: ret
    0x22279b6: mov    r15,rax
    0x22279b9: mov    rdi,r14
    0x22279bc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22279c1: jmp    22279c6
    0x22279c3: mov    r15,rax
    0x22279c6: mov    rdi,rbx
    0x22279c9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22279ce: mov    rdi,r15
    0x22279d1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2227980";
}
// XP2 pending 0x22796d0
c6::GrowthBuilding::~GrowthBuilding() {
    /* XP2 assembly
    0x22796d0: push   rbx
    0x22796d1: mov    rbx,rdi
    0x22796d4: mov    rax,QWORD PTR [rip+0x189f575]        # 3b18c50 <vtable for GameCore::Definition::Building_XP2+0xf4ea8>
    0x22796db: add    rax,0x10
    0x22796df: mov    QWORD PTR [rbx],rax
    0x22796e2: lea    rdi,[rbx+0x38]
    0x22796e6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22796eb: lea    rdi,[rbx+0x30]
    0x22796ef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22796f4: mov    rdi,rbx
    0x22796f7: pop    rbx
    0x22796f8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x22796d0";
}
// XP2 pending 0x2279700
c6::GrowthBuilding::~GrowthBuilding() {
    /* XP2 assembly
    0x2279700: push   rbx
    0x2279701: mov    rbx,rdi
    0x2279704: call   1ef9920 <GameCore::Definition::Building_XP2::~Building_XP2()@plt>
    0x2279709: mov    rdi,rbx
    0x227970c: pop    rbx
    0x227970d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2279700";
}
// XP2 pending 0x2287b70
int32 c6::GrowthBuilding::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2287b70: mov    eax,DWORD PTR [rdi+0x10]
    0x2287b73: ret
    */
    throw "TODO: reconstruct 0x2287b70";
}
// XP2 pending 0x22279e0
void c6::GrowthBuilding::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22279e0: mov    DWORD PTR [rdi+0x10],esi
    0x22279e3: ret
    */
    throw "TODO: reconstruct 0x22279e0";
}
// XP2 pending 0x22b2920
void c6::GrowthBuilding::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22b2920: mov    DWORD PTR [rdi+0x14],esi
    0x22b2923: ret
    */
    throw "TODO: reconstruct 0x22b2920";
}
// XP2 pending 0x231b0b0
const char * c6::GrowthBuilding::GetTypeName() const {
    /* XP2 assembly
    0x231b0b0: add    rdi,0x30
    0x231b0b4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231b0b0";
}
// XP2 pending 0x22279f0
void c6::GrowthBuilding::SetIsBlocksCoastalFlooding(bool blocksCoastalFlooding) {
    /* XP2 assembly
    0x22279f0: mov    al,BYTE PTR [rdi+0x48]
    0x22279f3: and    al,0xfe
    0x22279f5: or     al,sil
    0x22279f8: mov    BYTE PTR [rdi+0x48],al
    0x22279fb: ret
    */
    throw "TODO: reconstruct 0x22279f0";
}
// XP2 pending 0x2227a00
void c6::GrowthBuilding::SetIsBridge(bool bridge) {
    /* XP2 assembly
    0x2227a00: mov    al,BYTE PTR [rdi+0x48]
    0x2227a03: add    sil,sil
    0x2227a06: and    al,0xfd
    0x2227a08: or     al,sil
    0x2227a0b: mov    BYTE PTR [rdi+0x48],al
    0x2227a0e: ret
    */
    throw "TODO: reconstruct 0x2227a00";
}
// XP2 pending 0x21ee370
void c6::GrowthBuilding::SetBuildingType(const char * buildingType) {
    /* XP2 assembly
    0x21ee370: push   r14
    0x21ee372: push   rbx
    0x21ee373: push   rax
    0x21ee374: mov    rbx,rsi
    0x21ee377: mov    r14,rdi
    0x21ee37a: lea    rdi,[r14+0x30]
    0x21ee37e: test   rbx,rbx
    0x21ee381: je     21ee395
    0x21ee383: mov    rsi,rbx
    0x21ee386: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ee38b: mov    rdi,rbx
    0x21ee38e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ee393: jmp    21ee39c
    0x21ee395: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21ee39a: xor    eax,eax
    0x21ee39c: mov    DWORD PTR [r14+0x18],eax
    0x21ee3a0: add    rsp,0x8
    0x21ee3a4: pop    rbx
    0x21ee3a5: pop    r14
    0x21ee3a7: ret
    */
    throw "TODO: reconstruct 0x21ee370";
}
// XP2 pending 0x2227a10
void c6::GrowthBuilding::SetIsCanalWonder(bool canalWonder) {
    /* XP2 assembly
    0x2227a10: mov    al,BYTE PTR [rdi+0x48]
    0x2227a13: shl    sil,0x2
    0x2227a17: and    al,0xfb
    0x2227a19: or     al,sil
    0x2227a1c: mov    BYTE PTR [rdi+0x48],al
    0x2227a1f: ret
    */
    throw "TODO: reconstruct 0x2227a10";
}
// XP2 pending 0x2227a20
void c6::GrowthBuilding::SetCostMultiplierPerSeaLevel(int32 costMultiplierPerSeaLevel) {
    /* XP2 assembly
    0x2227a20: mov    DWORD PTR [rdi+0x1c],esi
    0x2227a23: ret
    */
    throw "TODO: reconstruct 0x2227a20";
}
// XP2 pending 0x2227a30
void c6::GrowthBuilding::SetCostMultiplierPerTile(int32 costMultiplierPerTile) {
    /* XP2 assembly
    0x2227a30: mov    DWORD PTR [rdi+0x20],esi
    0x2227a33: ret
    */
    throw "TODO: reconstruct 0x2227a30";
}
// XP2 pending 0x2227a40
void c6::GrowthBuilding::SetEntertainmentBonusWithPower(int32 entertainmentBonusWithPower) {
    /* XP2 assembly
    0x2227a40: mov    DWORD PTR [rdi+0x24],esi
    0x2227a43: ret
    */
    throw "TODO: reconstruct 0x2227a40";
}
// XP2 pending 0x2227a50
void c6::GrowthBuilding::SetIsNuclearReactor(bool nuclearReactor) {
    /* XP2 assembly
    0x2227a50: mov    al,BYTE PTR [rdi+0x48]
    0x2227a53: shl    sil,0x3
    0x2227a57: and    al,0xf7
    0x2227a59: or     al,sil
    0x2227a5c: mov    BYTE PTR [rdi+0x48],al
    0x2227a5f: ret
    */
    throw "TODO: reconstruct 0x2227a50";
}
// XP2 pending 0x2227a60
void c6::GrowthBuilding::SetIsPillage(bool pillage) {
    /* XP2 assembly
    0x2227a60: mov    al,BYTE PTR [rdi+0x48]
    0x2227a63: shl    sil,0x4
    0x2227a67: and    al,0xef
    0x2227a69: or     al,sil
    0x2227a6c: mov    BYTE PTR [rdi+0x48],al
    0x2227a6f: ret
    */
    throw "TODO: reconstruct 0x2227a60";
}
// XP2 pending 0x2227a70
void c6::GrowthBuilding::SetIsPreventsDrought(bool preventsDrought) {
    /* XP2 assembly
    0x2227a70: mov    al,BYTE PTR [rdi+0x48]
    0x2227a73: shl    sil,0x5
    0x2227a77: and    al,0xdf
    0x2227a79: or     al,sil
    0x2227a7c: mov    BYTE PTR [rdi+0x48],al
    0x2227a7f: ret
    */
    throw "TODO: reconstruct 0x2227a70";
}
// XP2 pending 0x2227a80
void c6::GrowthBuilding::SetIsPreventsFloods(bool preventsFloods) {
    /* XP2 assembly
    0x2227a80: mov    al,BYTE PTR [rdi+0x48]
    0x2227a83: shl    sil,0x6
    0x2227a87: and    al,0xbf
    0x2227a89: or     al,sil
    0x2227a8c: mov    BYTE PTR [rdi+0x48],al
    0x2227a8f: ret
    */
    throw "TODO: reconstruct 0x2227a80";
}
// XP2 pending 0x2227a90
void c6::GrowthBuilding::SetRequiredPower(int32 requiredPower) {
    /* XP2 assembly
    0x2227a90: mov    DWORD PTR [rdi+0x28],esi
    0x2227a93: ret
    */
    throw "TODO: reconstruct 0x2227a90";
}
// XP2 pending 0x21ee3b0
void c6::GrowthBuilding::SetResourceTypeConvertedToPower(const char * resourceTypeConvertedToPower) {
    /* XP2 assembly
    0x21ee3b0: push   r14
    0x21ee3b2: push   rbx
    0x21ee3b3: push   rax
    0x21ee3b4: mov    rbx,rdi
    0x21ee3b7: test   rsi,rsi
    0x21ee3ba: je     21ee3e6
    0x21ee3bc: mov    r14,rsp
    0x21ee3bf: mov    rdi,r14
    0x21ee3c2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ee3c7: add    rbx,0x38
    0x21ee3cb: mov    rdi,rbx
    0x21ee3ce: mov    rsi,r14
    0x21ee3d1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ee3d6: mov    rdi,rsp
    0x21ee3d9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ee3de: add    rsp,0x8
    0x21ee3e2: pop    rbx
    0x21ee3e3: pop    r14
    0x21ee3e5: ret
    0x21ee3e6: add    rbx,0x38
    0x21ee3ea: mov    rdi,rbx
    0x21ee3ed: add    rsp,0x8
    0x21ee3f1: pop    rbx
    0x21ee3f2: pop    r14
    0x21ee3f4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ee3f9: mov    rbx,rax
    0x21ee3fc: mov    rdi,rsp
    0x21ee3ff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ee404: mov    rdi,rbx
    0x21ee407: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21ee3b0";
}
// XP2 pending 0x20a12b0
const GameCore::Definition::Building * c6::GrowthBuilding::GetBuildingReference() const {
    /* XP2 assembly
    0x20a12b0: mov    rax,QWORD PTR [rdi+0x50]
    0x20a12b4: ret
    */
    throw "TODO: reconstruct 0x20a12b0";
}
// XP2 pending 0x2287b90
void c6::GrowthBuilding::SetBuildingReference(const GameCore::Definition::Building * buildingReference) {
    /* XP2 assembly
    0x2287b90: mov    QWORD PTR [rdi+0x50],rsi
    0x2287b94: ret
    */
    throw "TODO: reconstruct 0x2287b90";
}
// XP2 pending 0x2287bc0
void c6::GrowthBuilding::SetResourceTypeConvertedToPowerReference(const GameCore::Definition::Resource * resourceTypeConvertedToPowerReference) {
    /* XP2 assembly
    0x2287bc0: mov    QWORD PTR [rdi+0x58],rsi
    0x2287bc4: ret
    */
    throw "TODO: reconstruct 0x2287bc0";
}
// XP2 pending 0x231b080
void c6::GrowthBuilding::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b080: push   r14
    0x231b082: push   rbx
    0x231b083: push   rax
    0x231b084: mov    r14,rsi
    0x231b087: mov    rbx,rdi
    0x231b08a: call   1f05c30 <GameCore::Definition::Building_XP2::GetTypeName() const@plt>
    0x231b08f: mov    rdi,rbx
    0x231b092: mov    rsi,r14
    0x231b095: mov    rdx,rax
    0x231b098: add    rsp,0x8
    0x231b09c: pop    rbx
    0x231b09d: pop    r14
    0x231b09f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231b080";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>
// XP2 pending 0x2247310
c6::GrowthPlots::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247310: xorps  xmm0,xmm0
    0x2247313: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247317: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224731b: movups XMMWORD PTR [rdi],xmm0
    0x224731e: ret
    */
    throw "TODO: reconstruct 0x2247310";
}
// XP2 pending 0x22481f0
c6::GrowthPlots::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22481f0: push   rbx
    0x22481f1: mov    rbx,rdi
    0x22481f4: call   1ef87c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::clear()@plt>
    0x22481f9: lea    rdi,[rbx+0x18]
    0x22481fd: call   1f4ed40 <std::__1::__vector_base<GameCore::Definition::Resource*, std::__1::allocator<GameCore::Definition::Resource*> >::~__vector_base()@plt>
    0x2248202: mov    rdi,rbx
    0x2248205: pop    rbx
    0x2248206: jmp    1f4ed40 <std::__1::__vector_base<GameCore::Definition::Resource*, std::__1::allocator<GameCore::Definition::Resource*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22481f0";
}
// XP2 pending 0x22a4500
void c6::GrowthPlots::clear() {
    /* XP2 assembly
    0x22a4500: push   r15
    0x22a4502: push   r14
    0x22a4504: push   rbx
    0x22a4505: mov    r14,rdi
    0x22a4508: mov    rbx,QWORD PTR [r14]
    0x22a450b: mov    r15,QWORD PTR [r14+0x8]
    0x22a450f: cmp    rbx,r15
    0x22a4512: je     22a4537
    0x22a4514: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a4520: mov    rdi,QWORD PTR [rbx]
    0x22a4523: test   rdi,rdi
    0x22a4526: je     22a452e
    0x22a4528: mov    rax,QWORD PTR [rdi]
    0x22a452b: call   QWORD PTR [rax+0x8]
    0x22a452e: add    rbx,0x8
    0x22a4532: cmp    r15,rbx
    0x22a4535: jne    22a4520
    0x22a4537: mov    rax,QWORD PTR [r14]
    0x22a453a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a453e: mov    QWORD PTR [r14+0x8],rax
    0x22a4542: mov    QWORD PTR [r14+0x20],rcx
    0x22a4546: pop    rbx
    0x22a4547: pop    r14
    0x22a4549: pop    r15
    0x22a454b: ret
    */
    throw "TODO: reconstruct 0x22a4500";
}
// XP2 pending 0x22fcc80
void c6::GrowthPlots::reserve(uint32_t count) {
    /* XP2 assembly
    0x22fcc80: push   r14
    0x22fcc82: push   rbx
    0x22fcc83: push   rax
    0x22fcc84: mov    rbx,rdi
    0x22fcc87: mov    r14d,esi
    0x22fcc8a: mov    rsi,r14
    0x22fcc8d: call   1f281b0 <std::__1::vector<GameCore::Definition::Resource*, std::__1::allocator<GameCore::Definition::Resource*> >::reserve(unsigned long)@plt>
    0x22fcc92: add    rbx,0x18
    0x22fcc96: mov    rdi,rbx
    0x22fcc99: mov    rsi,r14
    0x22fcc9c: add    rsp,0x8
    0x22fcca0: pop    rbx
    0x22fcca1: pop    r14
    0x22fcca3: jmp    1f281b0 <std::__1::vector<GameCore::Definition::Resource*, std::__1::allocator<GameCore::Definition::Resource*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22fcc80";
}
// XP2 pending 0x22fccc0
void c6::GrowthPlots::push_back(GameCore::Definition::Resource * value) {
    /* XP2 assembly
    0x22fccc0: push   r14
    0x22fccc2: push   rbx
    0x22fccc3: push   rax
    0x22fccc4: mov    rbx,rdi
    0x22fccc7: mov    QWORD PTR [rsp],rsi
    0x22fcccb: test   rsi,rsi
    0x22fccce: je     22fcd18
    0x22fccd0: mov    rax,QWORD PTR [rbx+0x8]
    0x22fccd4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22fccd8: jae    22fcce8
    0x22fccda: mov    rcx,QWORD PTR [rsp]
    0x22fccde: mov    QWORD PTR [rax],rcx
    0x22fcce1: add    QWORD PTR [rbx+0x8],0x8
    0x22fcce6: jmp    22fccf3
    0x22fcce8: mov    rsi,rsp
    0x22fcceb: mov    rdi,rbx
    0x22fccee: call   1eb8280 <void std::__1::vector<GameCore::Definition::Resource*, std::__1::allocator<GameCore::Definition::Resource*> >::__emplace_back_slow_path<GameCore::Definition::Resource*&>(GameCore::Definition::Resource*&)@plt>
    0x22fccf3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22fccf7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22fccfb: lea    rbx,[rbx+0x18]
    0x22fccff: mov    r14,rsp
    0x22fcd02: mov    rdx,r14
    0x22fcd05: call   1f03c90 <std::__1::__wrap_iter<GameCore::Definition::Resource**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Resource**>, GameCore::Definition::Resource*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::push_back(GameCore::Definition::Resource*)::{lambda(GameCore::Definition::Resource const*, GameCore::Definition::Resource const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Resource**>, std::__1::__wrap_iter<GameCore::Definition::Resource**>, GameCore::Definition::Resource* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::push_back(GameCore::Definition::Resource*)::{lambda(GameCore::Definition::Resource const*, GameCore::Definition::Resource const*)#1})@plt>
    0x22fcd0a: mov    rdi,rbx
    0x22fcd0d: mov    rsi,rax
    0x22fcd10: mov    rdx,r14
    0x22fcd13: call   1f36d20 <std::__1::__wrap_iter<GameCore::Definition::Resource**> std::__1::vector<GameCore::Definition::Resource*, std::__1::allocator<GameCore::Definition::Resource*> >::emplace<GameCore::Definition::Resource*&>(std::__1::__wrap_iter<GameCore::Definition::Resource* const*>, GameCore::Definition::Resource*&)@plt>
    0x22fcd18: add    rsp,0x8
    0x22fcd1c: pop    rbx
    0x22fcd1d: pop    r14
    0x22fcd1f: ret
    */
    throw "TODO: reconstruct 0x22fccc0";
}
// XP2 pending 0x231dd60
c6::GrowthPlots::iterator c6::GrowthPlots::begin() {
    /* XP2 assembly
    0x231dd60: mov    rax,QWORD PTR [rdi]
    0x231dd63: ret
    */
    throw "TODO: reconstruct 0x231dd60";
}
// XP2 pending 0x1ffc5e0
c6::GrowthPlots::const_iterator c6::GrowthPlots::begin() const {
    /* XP2 assembly
    0x1ffc5e0: mov    rax,QWORD PTR [rdi]
    0x1ffc5e3: ret
    */
    throw "TODO: reconstruct 0x1ffc5e0";
}
// XP2 pending 0x231dd70
c6::GrowthPlots::iterator c6::GrowthPlots::end() {
    /* XP2 assembly
    0x231dd70: mov    rax,QWORD PTR [rdi+0x8]
    0x231dd74: ret
    */
    throw "TODO: reconstruct 0x231dd70";
}
// XP2 pending 0x1ffc5f0
c6::GrowthPlots::const_iterator c6::GrowthPlots::end() const {
    /* XP2 assembly
    0x1ffc5f0: mov    rax,QWORD PTR [rdi+0x8]
    0x1ffc5f4: ret
    */
    throw "TODO: reconstruct 0x1ffc5f0";
}
// XP2 pending 0x2283720
const GameCore::Definition::Resource * c6::GrowthPlots::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2283720: push   rbp
    0x2283721: push   r15
    0x2283723: push   r14
    0x2283725: push   rbx
    0x2283726: push   rax
    0x2283727: mov    r15d,esi
    0x228372a: mov    rbx,QWORD PTR [rdi]
    0x228372d: mov    rbp,QWORD PTR [rdi+0x8]
    0x2283731: xor    r14d,r14d
    0x2283734: cmp    rbx,rbp
    0x2283737: je     228375b
    0x2283739: nop    DWORD PTR [rax+0x0]
    0x2283740: mov    rdi,QWORD PTR [rbx]
    0x2283743: call   1f23530 <GameCore::Definition::Resource::GetDatabaseRowId() const@plt>
    0x2283748: cmp    eax,r15d
    0x228374b: je     2283758
    0x228374d: add    rbx,0x8
    0x2283751: cmp    rbp,rbx
    0x2283754: jne    2283740
    0x2283756: jmp    228375b
    0x2283758: mov    r14,QWORD PTR [rbx]
    0x228375b: mov    rax,r14
    0x228375e: add    rsp,0x8
    0x2283762: pop    rbx
    0x2283763: pop    r14
    0x2283765: pop    r15
    0x2283767: pop    rbp
    0x2283768: ret
    */
    throw "TODO: reconstruct 0x2283720";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra>
// XP2 pending 0x22474c0
c6::GrowthRates::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22474c0: xorps  xmm0,xmm0
    0x22474c3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22474c7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22474cb: movups XMMWORD PTR [rdi],xmm0
    0x22474ce: ret
    */
    throw "TODO: reconstruct 0x22474c0";
}
// XP2 pending 0x2247e90
c6::GrowthRates::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247e90: push   rbx
    0x2247e91: mov    rbx,rdi
    0x2247e94: call   1e52f50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra>::clear()@plt>
    0x2247e99: lea    rdi,[rbx+0x18]
    0x2247e9d: call   1e63fe0 <std::__1::__vector_base<GameCore::Definition::StartEra*, std::__1::allocator<GameCore::Definition::StartEra*> >::~__vector_base()@plt>
    0x2247ea2: mov    rdi,rbx
    0x2247ea5: pop    rbx
    0x2247ea6: jmp    1e63fe0 <std::__1::__vector_base<GameCore::Definition::StartEra*, std::__1::allocator<GameCore::Definition::StartEra*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247e90";
}
// XP2 pending 0x22a50d0
void c6::GrowthRates::clear() {
    /* XP2 assembly
    0x22a50d0: push   r15
    0x22a50d2: push   r14
    0x22a50d4: push   rbx
    0x22a50d5: mov    r14,rdi
    0x22a50d8: mov    rbx,QWORD PTR [r14]
    0x22a50db: mov    r15,QWORD PTR [r14+0x8]
    0x22a50df: cmp    rbx,r15
    0x22a50e2: je     22a5107
    0x22a50e4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a50f0: mov    rdi,QWORD PTR [rbx]
    0x22a50f3: test   rdi,rdi
    0x22a50f6: je     22a50fe
    0x22a50f8: mov    rax,QWORD PTR [rdi]
    0x22a50fb: call   QWORD PTR [rax+0x8]
    0x22a50fe: add    rbx,0x8
    0x22a5102: cmp    r15,rbx
    0x22a5105: jne    22a50f0
    0x22a5107: mov    rax,QWORD PTR [r14]
    0x22a510a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a510e: mov    QWORD PTR [r14+0x8],rax
    0x22a5112: mov    QWORD PTR [r14+0x20],rcx
    0x22a5116: pop    rbx
    0x22a5117: pop    r14
    0x22a5119: pop    r15
    0x22a511b: ret
    */
    throw "TODO: reconstruct 0x22a50d0";
}
// XP2 pending 0x23065c0
void c6::GrowthRates::reserve(uint32_t count) {
    /* XP2 assembly
    0x23065c0: push   r14
    0x23065c2: push   rbx
    0x23065c3: push   rax
    0x23065c4: mov    rbx,rdi
    0x23065c7: mov    r14d,esi
    0x23065ca: mov    rsi,r14
    0x23065cd: call   1e4c610 <std::__1::vector<GameCore::Definition::StartEra*, std::__1::allocator<GameCore::Definition::StartEra*> >::reserve(unsigned long)@plt>
    0x23065d2: add    rbx,0x18
    0x23065d6: mov    rdi,rbx
    0x23065d9: mov    rsi,r14
    0x23065dc: add    rsp,0x8
    0x23065e0: pop    rbx
    0x23065e1: pop    r14
    0x23065e3: jmp    1e4c610 <std::__1::vector<GameCore::Definition::StartEra*, std::__1::allocator<GameCore::Definition::StartEra*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x23065c0";
}
// XP2 pending 0x2306610
void c6::GrowthRates::push_back(GameCore::Definition::StartEra * value) {
    /* XP2 assembly
    0x2306610: push   r14
    0x2306612: push   rbx
    0x2306613: push   rax
    0x2306614: mov    rbx,rdi
    0x2306617: mov    QWORD PTR [rsp],rsi
    0x230661b: test   rsi,rsi
    0x230661e: je     2306668
    0x2306620: mov    rax,QWORD PTR [rbx+0x8]
    0x2306624: cmp    rax,QWORD PTR [rbx+0x10]
    0x2306628: jae    2306638
    0x230662a: mov    rcx,QWORD PTR [rsp]
    0x230662e: mov    QWORD PTR [rax],rcx
    0x2306631: add    QWORD PTR [rbx+0x8],0x8
    0x2306636: jmp    2306643
    0x2306638: mov    rsi,rsp
    0x230663b: mov    rdi,rbx
    0x230663e: call   1f9de10 <void std::__1::vector<GameCore::Definition::StartEra*, std::__1::allocator<GameCore::Definition::StartEra*> >::__emplace_back_slow_path<GameCore::Definition::StartEra*&>(GameCore::Definition::StartEra*&)@plt>
    0x2306643: mov    rdi,QWORD PTR [rbx+0x18]
    0x2306647: mov    rsi,QWORD PTR [rbx+0x20]
    0x230664b: lea    rbx,[rbx+0x18]
    0x230664f: mov    r14,rsp
    0x2306652: mov    rdx,r14
    0x2306655: call   1f47220 <std::__1::__wrap_iter<GameCore::Definition::StartEra**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::StartEra**>, GameCore::Definition::StartEra*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra>::push_back(GameCore::Definition::StartEra*)::{lambda(GameCore::Definition::StartEra const*, GameCore::Definition::StartEra const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::StartEra**>, std::__1::__wrap_iter<GameCore::Definition::StartEra**>, GameCore::Definition::StartEra* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra>::push_back(GameCore::Definition::StartEra*)::{lambda(GameCore::Definition::StartEra const*, GameCore::Definition::StartEra const*)#1})@plt>
    0x230665a: mov    rdi,rbx
    0x230665d: mov    rsi,rax
    0x2306660: mov    rdx,r14
    0x2306663: call   1e44a10 <std::__1::__wrap_iter<GameCore::Definition::StartEra**> std::__1::vector<GameCore::Definition::StartEra*, std::__1::allocator<GameCore::Definition::StartEra*> >::emplace<GameCore::Definition::StartEra*&>(std::__1::__wrap_iter<GameCore::Definition::StartEra* const*>, GameCore::Definition::StartEra*&)@plt>
    0x2306668: add    rsp,0x8
    0x230666c: pop    rbx
    0x230666d: pop    r14
    0x230666f: ret
    */
    throw "TODO: reconstruct 0x2306610";
}
// XP2 pending 0x231e520
c6::GrowthRates::iterator c6::GrowthRates::begin() {
    /* XP2 assembly
    0x231e520: mov    rax,QWORD PTR [rdi]
    0x231e523: ret
    */
    throw "TODO: reconstruct 0x231e520";
}
// XP2 pending 0x2965050
c6::GrowthRates::const_iterator c6::GrowthRates::begin() const {
    /* XP2 assembly
    0x2965050: mov    rax,QWORD PTR [rdi]
    0x2965053: ret
    */
    throw "TODO: reconstruct 0x2965050";
}
// XP2 pending 0x231e530
c6::GrowthRates::iterator c6::GrowthRates::end() {
    /* XP2 assembly
    0x231e530: mov    rax,QWORD PTR [rdi+0x8]
    0x231e534: ret
    */
    throw "TODO: reconstruct 0x231e530";
}
// XP2 pending 0x2965060
c6::GrowthRates::const_iterator c6::GrowthRates::end() const {
    /* XP2 assembly
    0x2965060: mov    rax,QWORD PTR [rdi+0x8]
    0x2965064: ret
    */
    throw "TODO: reconstruct 0x2965060";
}
// XP2 pending 0x2291a60
const GameCore::Definition::StartEra * c6::GrowthRates::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2291a60: push   rbp
    0x2291a61: push   r15
    0x2291a63: push   r14
    0x2291a65: push   rbx
    0x2291a66: push   rax
    0x2291a67: mov    r15d,esi
    0x2291a6a: mov    rbx,QWORD PTR [rdi]
    0x2291a6d: mov    rbp,QWORD PTR [rdi+0x8]
    0x2291a71: xor    r14d,r14d
    0x2291a74: cmp    rbx,rbp
    0x2291a77: je     2291a9b
    0x2291a79: nop    DWORD PTR [rax+0x0]
    0x2291a80: mov    rdi,QWORD PTR [rbx]
    0x2291a83: call   1ec6c10 <GameCore::Definition::StartEra::GetDatabaseRowId() const@plt>
    0x2291a88: cmp    eax,r15d
    0x2291a8b: je     2291a98
    0x2291a8d: add    rbx,0x8
    0x2291a91: cmp    rbp,rbx
    0x2291a94: jne    2291a80
    0x2291a96: jmp    2291a9b
    0x2291a98: mov    r14,QWORD PTR [rbx]
    0x2291a9b: mov    rax,r14
    0x2291a9e: add    rsp,0x8
    0x2291aa2: pop    rbx
    0x2291aa3: pop    r14
    0x2291aa5: pop    r15
    0x2291aa7: pop    rbp
    0x2291aa8: ret
    */
    throw "TODO: reconstruct 0x2291a60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Project
// XP2 pending 0x2241fc0
c6::ProjectAmenities::ProjectAmenities() {
    /* XP2 assembly
    0x2241fc0: push   rbp
    0x2241fc1: push   r15
    0x2241fc3: push   r14
    0x2241fc5: push   r13
    0x2241fc7: push   r12
    0x2241fc9: push   rbx
    0x2241fca: sub    rsp,0x48
    0x2241fce: mov    rbx,rdi
    0x2241fd1: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2241fd6: mov    rax,QWORD PTR [rip+0x18d617b]        # 3b18158 <vtable for GameCore::Definition::Project+0xf1970>
    0x2241fdd: add    rax,0x10
    0x2241fe1: mov    QWORD PTR [rbx],rax
    0x2241fe4: lea    rdi,[rbx+0x28]
    0x2241fe8: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2241fed: lea    rdi,[rbx+0x30]
    0x2241ff1: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2241ff6: lea    r14,[rbx+0x38]
    0x2241ffa: mov    rdi,r14
    0x2241ffd: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2242002: lea    r12,[rbx+0x40]
    0x2242006: mov    rdi,r12
    0x2242009: mov    QWORD PTR [rsp+0x40],r14
    0x224200e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2242013: lea    r15,[rbx+0x48]
    0x2242017: mov    rdi,r15
    0x224201a: mov    QWORD PTR [rsp+0x38],r12
    0x224201f: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2242024: lea    rbp,[rbx+0x50]
    0x2242028: mov    rdi,rbp
    0x224202b: mov    QWORD PTR [rsp+0x30],r15
    0x2242030: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2242035: lea    r13,[rbx+0x58]
    0x2242039: mov    rdi,r13
    0x224203c: mov    QWORD PTR [rsp+0x28],rbp
    0x2242041: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2242046: lea    rdi,[rbx+0x68]
    0x224204a: mov    QWORD PTR [rsp+0x18],rdi
    0x224204f: mov    QWORD PTR [rsp+0x20],r13
    0x2242054: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2242059: lea    rbp,[rbx+0x78]
    0x224205d: mov    rdi,rbp
    0x2242060: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2242065: lea    rdi,[rbx+0x88]
    0x224206c: mov    QWORD PTR [rsp+0x8],rdi
    0x2242071: mov    QWORD PTR [rsp+0x10],rbp
    0x2242076: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x224207b: lea    r13,[rbx+0x98]
    0x2242082: mov    rdi,r13
    0x2242085: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x224208a: lea    rbp,[rbx+0xa8]
    0x2242091: mov    rdi,rbp
    0x2242094: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2242099: lea    r14,[rbx+0xb8]
    0x22420a0: mov    rdi,r14
    0x22420a3: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22420a8: lea    r15,[rbx+0xc8]
    0x22420af: mov    rdi,r15
    0x22420b2: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22420b7: lea    rdi,[rbx+0xd8]
    0x22420be: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22420c3: lea    rdi,[rbx+0xf0]
    0x22420ca: call   1e80580 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>::DefinitionReferenceCollection()@plt>
    0x22420cf: lea    rdi,[rbx+0x108]
    0x22420d6: call   1f24a10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_GreatPersonPoint>::DefinitionReferenceCollection()@plt>
    0x22420db: lea    rdi,[rbx+0x130]
    0x22420e2: call   1e80580 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>::DefinitionReferenceCollection()@plt>
    0x22420e7: add    rbx,0x168
    0x22420ee: mov    rdi,rbx
    0x22420f1: add    rsp,0x48
    0x22420f5: pop    rbx
    0x22420f6: pop    r12
    0x22420f8: pop    r13
    0x22420fa: pop    r14
    0x22420fc: pop    r15
    0x22420fe: pop    rbp
    0x22420ff: jmp    1eb1a80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_YieldConversion>::DefinitionReferenceCollection()@plt>
    0x2242104: mov    r12,rax
    0x2242107: mov    rdi,r15
    0x224210a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x224210f: jmp    2242114
    0x2242111: mov    r12,rax
    0x2242114: mov    rdi,r14
    0x2242117: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x224211c: jmp    2242121
    0x224211e: mov    r12,rax
    0x2242121: mov    rdi,rbp
    0x2242124: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2242129: jmp    224212e
    0x224212b: mov    r12,rax
    0x224212e: mov    rdi,r13
    0x2242131: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2242136: jmp    224213b
    0x2242138: mov    r12,rax
    0x224213b: mov    rdi,QWORD PTR [rsp+0x8]
    0x2242140: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2242145: mov    rdi,QWORD PTR [rsp+0x10]
    0x224214a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x224214f: mov    rdi,QWORD PTR [rsp+0x18]
    0x2242154: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2242159: mov    rdi,QWORD PTR [rsp+0x20]
    0x224215e: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2242163: mov    rdi,QWORD PTR [rsp+0x28]
    0x2242168: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x224216d: mov    rdi,QWORD PTR [rsp+0x30]
    0x2242172: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2242177: mov    rdi,QWORD PTR [rsp+0x38]
    0x224217c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2242181: mov    rdi,QWORD PTR [rsp+0x40]
    0x2242186: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x224218b: mov    rdi,rbx
    0x224218e: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2242193: mov    rdi,r12
    0x2242196: call   1f76d40 <_Unwind_Resume@plt>
    0x224219b: mov    r12,rax
    0x224219e: jmp    2242145
    0x22421a0: mov    r12,rax
    0x22421a3: jmp    224214f
    0x22421a5: mov    r12,rax
    0x22421a8: jmp    2242159
    0x22421aa: mov    r12,rax
    0x22421ad: jmp    2242163
    0x22421af: mov    r12,rax
    0x22421b2: jmp    224216d
    0x22421b4: mov    r12,rax
    0x22421b7: jmp    2242177
    0x22421b9: mov    r12,rax
    0x22421bc: jmp    2242181
    0x22421be: mov    r12,rax
    0x22421c1: jmp    224218b
    */
    throw "TODO: reconstruct 0x2241fc0";
}
// XP2 pending 0x227eac0
c6::ProjectAmenities::~ProjectAmenities() {
    /* XP2 assembly
    0x227eac0: push   rbx
    0x227eac1: mov    rbx,rdi
    0x227eac4: mov    rax,QWORD PTR [rip+0x189968d]        # 3b18158 <vtable for GameCore::Definition::Project+0xf1970>
    0x227eacb: add    rax,0x10
    0x227eacf: mov    QWORD PTR [rbx],rax
    0x227ead2: lea    rdi,[rbx+0x168]
    0x227ead9: call   1f426a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_YieldConversion>::~DefinitionReferenceCollection()@plt>
    0x227eade: lea    rdi,[rbx+0x130]
    0x227eae5: call   1ee2d70 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>::~DefinitionReferenceCollection()@plt>
    0x227eaea: lea    rdi,[rbx+0x108]
    0x227eaf1: call   1e252e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_GreatPersonPoint>::~DefinitionReferenceCollection()@plt>
    0x227eaf6: lea    rdi,[rbx+0xf0]
    0x227eafd: call   1ee2d70 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>::~DefinitionReferenceCollection()@plt>
    0x227eb02: lea    rdi,[rbx+0xd8]
    0x227eb09: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227eb0e: lea    rdi,[rbx+0xc8]
    0x227eb15: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227eb1a: lea    rdi,[rbx+0xb8]
    0x227eb21: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227eb26: lea    rdi,[rbx+0xa8]
    0x227eb2d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227eb32: lea    rdi,[rbx+0x98]
    0x227eb39: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227eb3e: lea    rdi,[rbx+0x88]
    0x227eb45: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227eb4a: lea    rdi,[rbx+0x78]
    0x227eb4e: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227eb53: lea    rdi,[rbx+0x68]
    0x227eb57: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227eb5c: lea    rdi,[rbx+0x58]
    0x227eb60: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227eb65: lea    rdi,[rbx+0x50]
    0x227eb69: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227eb6e: lea    rdi,[rbx+0x48]
    0x227eb72: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227eb77: lea    rdi,[rbx+0x40]
    0x227eb7b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227eb80: lea    rdi,[rbx+0x38]
    0x227eb84: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227eb89: mov    rdi,rbx
    0x227eb8c: pop    rbx
    0x227eb8d: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227eac0";
}
// XP2 pending 0x227eba0
c6::ProjectAmenities::~ProjectAmenities() {
    /* XP2 assembly
    0x227eba0: push   rbx
    0x227eba1: mov    rbx,rdi
    0x227eba4: call   1f04cc0 <GameCore::Definition::Project::~Project()@plt>
    0x227eba9: mov    rdi,rbx
    0x227ebac: pop    rbx
    0x227ebad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227eba0";
}
// XP2 pending 0x210e3b0
int32 c6::ProjectAmenities::GetDatabaseRowId() const {
    /* XP2 assembly
    0x210e3b0: mov    eax,DWORD PTR [rdi+0x10]
    0x210e3b3: ret
    */
    throw "TODO: reconstruct 0x210e3b0";
}
// XP2 pending 0x22421d0
void c6::ProjectAmenities::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22421d0: mov    DWORD PTR [rdi+0x10],esi
    0x22421d3: ret
    */
    throw "TODO: reconstruct 0x22421d0";
}
// XP2 pending 0x22f1150
void c6::ProjectAmenities::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22f1150: mov    DWORD PTR [rdi+0x14],esi
    0x22f1153: ret
    */
    throw "TODO: reconstruct 0x22f1150";
}
// XP2 pending 0x2205d80
void c6::ProjectAmenities::SetAdvisorType(const char * advisorType) {
    /* XP2 assembly
    0x2205d80: push   r14
    0x2205d82: push   rbx
    0x2205d83: push   rax
    0x2205d84: mov    rbx,rdi
    0x2205d87: test   rsi,rsi
    0x2205d8a: je     2205db6
    0x2205d8c: mov    r14,rsp
    0x2205d8f: mov    rdi,r14
    0x2205d92: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2205d97: add    rbx,0x58
    0x2205d9b: mov    rdi,rbx
    0x2205d9e: mov    rsi,r14
    0x2205da1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2205da6: mov    rdi,rsp
    0x2205da9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2205dae: add    rsp,0x8
    0x2205db2: pop    rbx
    0x2205db3: pop    r14
    0x2205db5: ret
    0x2205db6: add    rbx,0x58
    0x2205dba: mov    rdi,rbx
    0x2205dbd: add    rsp,0x8
    0x2205dc1: pop    rbx
    0x2205dc2: pop    r14
    0x2205dc4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2205dc9: mov    rbx,rax
    0x2205dcc: mov    rdi,rsp
    0x2205dcf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2205dd4: mov    rdi,rbx
    0x2205dd7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2205d80";
}
// XP2 pending 0x22421e0
void c6::ProjectAmenities::SetAmenitiesWhileActive(const GameCore::Optional<int> & amenitiesWhileActive) {
    /* XP2 assembly
    0x22421e0: add    rdi,0x28
    0x22421e4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x22421e0";
}
// XP2 pending 0x22421f0
void c6::ProjectAmenities::SetCost(int32 cost) {
    /* XP2 assembly
    0x22421f0: mov    DWORD PTR [rdi+0x20],esi
    0x22421f3: ret
    */
    throw "TODO: reconstruct 0x22421f0";
}
// XP2 pending 0x2205de0
void c6::ProjectAmenities::SetCostProgressionModel(const char * costProgressionModel) {
    /* XP2 assembly
    0x2205de0: push   r14
    0x2205de2: push   rbx
    0x2205de3: push   rax
    0x2205de4: mov    rbx,rsi
    0x2205de7: mov    r14,rdi
    0x2205dea: lea    rdi,[r14+0x38]
    0x2205dee: test   rbx,rbx
    0x2205df1: je     2205e05
    0x2205df3: mov    rsi,rbx
    0x2205df6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2205dfb: mov    rdi,rbx
    0x2205dfe: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2205e03: jmp    2205e0c
    0x2205e05: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2205e0a: xor    eax,eax
    0x2205e0c: mov    DWORD PTR [r14+0x18],eax
    0x2205e10: add    rsp,0x8
    0x2205e14: pop    rbx
    0x2205e15: pop    r14
    0x2205e17: ret
    */
    throw "TODO: reconstruct 0x2205de0";
}
// XP2 pending 0x2242200
void c6::ProjectAmenities::SetCostProgressionParam1(int32 costProgressionParam1) {
    /* XP2 assembly
    0x2242200: mov    DWORD PTR [rdi+0x24],esi
    0x2242203: ret
    */
    throw "TODO: reconstruct 0x2242200";
}
// XP2 pending 0x2205e20
void c6::ProjectAmenities::SetDescription(const char * description) {
    /* XP2 assembly
    0x2205e20: push   r14
    0x2205e22: push   rbx
    0x2205e23: push   rax
    0x2205e24: mov    rbx,rdi
    0x2205e27: test   rsi,rsi
    0x2205e2a: je     2205e56
    0x2205e2c: mov    r14,rsp
    0x2205e2f: mov    rdi,r14
    0x2205e32: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2205e37: add    rbx,0x68
    0x2205e3b: mov    rdi,rbx
    0x2205e3e: mov    rsi,r14
    0x2205e41: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2205e46: mov    rdi,rsp
    0x2205e49: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2205e4e: add    rsp,0x8
    0x2205e52: pop    rbx
    0x2205e53: pop    r14
    0x2205e55: ret
    0x2205e56: add    rbx,0x68
    0x2205e5a: mov    rdi,rbx
    0x2205e5d: add    rsp,0x8
    0x2205e61: pop    rbx
    0x2205e62: pop    r14
    0x2205e64: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2205e69: mov    rbx,rax
    0x2205e6c: mov    rdi,rsp
    0x2205e6f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2205e74: mov    rdi,rbx
    0x2205e77: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2205e20";
}
// XP2 pending 0x2242210
void c6::ProjectAmenities::SetMaxPlayerInstances(const GameCore::Optional<int> & maxPlayerInstances) {
    /* XP2 assembly
    0x2242210: add    rdi,0x30
    0x2242214: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x2242210";
}
// XP2 pending 0x277ea20
const char * c6::ProjectAmenities::GetName() const {
    /* XP2 assembly
    0x277ea20: add    rdi,0x40
    0x277ea24: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x277ea20";
}
// XP2 pending 0x2205e80
void c6::ProjectAmenities::SetName(const char * name) {
    /* XP2 assembly
    0x2205e80: add    rdi,0x40
    0x2205e84: test   rsi,rsi
    0x2205e87: je     2205e8e
    0x2205e89: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2205e8e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2205e80";
}
// XP2 pending 0x2242220
void c6::ProjectAmenities::SetIsOuterDefenseRepair(bool outerDefenseRepair) {
    /* XP2 assembly
    0x2242220: mov    al,BYTE PTR [rdi+0xe8]
    0x2242226: and    al,0xfe
    0x2242228: or     al,sil
    0x224222b: mov    BYTE PTR [rdi+0xe8],al
    0x2242231: ret
    */
    throw "TODO: reconstruct 0x2242220";
}
// XP2 pending 0x2205ea0
void c6::ProjectAmenities::SetPopupText(const char * popupText) {
    /* XP2 assembly
    0x2205ea0: push   r14
    0x2205ea2: push   rbx
    0x2205ea3: push   rax
    0x2205ea4: mov    rbx,rdi
    0x2205ea7: test   rsi,rsi
    0x2205eaa: je     2205ed6
    0x2205eac: mov    r14,rsp
    0x2205eaf: mov    rdi,r14
    0x2205eb2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2205eb7: add    rbx,0x78
    0x2205ebb: mov    rdi,rbx
    0x2205ebe: mov    rsi,r14
    0x2205ec1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2205ec6: mov    rdi,rsp
    0x2205ec9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2205ece: add    rsp,0x8
    0x2205ed2: pop    rbx
    0x2205ed3: pop    r14
    0x2205ed5: ret
    0x2205ed6: add    rbx,0x78
    0x2205eda: mov    rdi,rbx
    0x2205edd: add    rsp,0x8
    0x2205ee1: pop    rbx
    0x2205ee2: pop    r14
    0x2205ee4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2205ee9: mov    rbx,rax
    0x2205eec: mov    rdi,rsp
    0x2205eef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2205ef4: mov    rdi,rbx
    0x2205ef7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2205ea0";
}
// XP2 pending 0x2205f00
void c6::ProjectAmenities::SetPrereqCivic(const char * prereqCivic) {
    /* XP2 assembly
    0x2205f00: push   r14
    0x2205f02: push   rbx
    0x2205f03: push   rax
    0x2205f04: mov    rbx,rdi
    0x2205f07: test   rsi,rsi
    0x2205f0a: je     2205f39
    0x2205f0c: mov    r14,rsp
    0x2205f0f: mov    rdi,r14
    0x2205f12: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2205f17: add    rbx,0x88
    0x2205f1e: mov    rdi,rbx
    0x2205f21: mov    rsi,r14
    0x2205f24: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2205f29: mov    rdi,rsp
    0x2205f2c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2205f31: add    rsp,0x8
    0x2205f35: pop    rbx
    0x2205f36: pop    r14
    0x2205f38: ret
    0x2205f39: add    rbx,0x88
    0x2205f40: mov    rdi,rbx
    0x2205f43: add    rsp,0x8
    0x2205f47: pop    rbx
    0x2205f48: pop    r14
    0x2205f4a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2205f4f: mov    rbx,rax
    0x2205f52: mov    rdi,rsp
    0x2205f55: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2205f5a: mov    rdi,rbx
    0x2205f5d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2205f00";
}
// XP2 pending 0x2205f70
void c6::ProjectAmenities::SetPrereqDistrict(const char * prereqDistrict) {
    /* XP2 assembly
    0x2205f70: push   r14
    0x2205f72: push   rbx
    0x2205f73: push   rax
    0x2205f74: mov    rbx,rdi
    0x2205f77: test   rsi,rsi
    0x2205f7a: je     2205fa9
    0x2205f7c: mov    r14,rsp
    0x2205f7f: mov    rdi,r14
    0x2205f82: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2205f87: add    rbx,0x98
    0x2205f8e: mov    rdi,rbx
    0x2205f91: mov    rsi,r14
    0x2205f94: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2205f99: mov    rdi,rsp
    0x2205f9c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2205fa1: add    rsp,0x8
    0x2205fa5: pop    rbx
    0x2205fa6: pop    r14
    0x2205fa8: ret
    0x2205fa9: add    rbx,0x98
    0x2205fb0: mov    rdi,rbx
    0x2205fb3: add    rsp,0x8
    0x2205fb7: pop    rbx
    0x2205fb8: pop    r14
    0x2205fba: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2205fbf: mov    rbx,rax
    0x2205fc2: mov    rdi,rsp
    0x2205fc5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2205fca: mov    rdi,rbx
    0x2205fcd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2205f70";
}
// XP2 pending 0x2205fe0
void c6::ProjectAmenities::SetPrereqResource(const char * prereqResource) {
    /* XP2 assembly
    0x2205fe0: push   r14
    0x2205fe2: push   rbx
    0x2205fe3: push   rax
    0x2205fe4: mov    rbx,rdi
    0x2205fe7: test   rsi,rsi
    0x2205fea: je     2206019
    0x2205fec: mov    r14,rsp
    0x2205fef: mov    rdi,r14
    0x2205ff2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2205ff7: add    rbx,0xa8
    0x2205ffe: mov    rdi,rbx
    0x2206001: mov    rsi,r14
    0x2206004: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2206009: mov    rdi,rsp
    0x220600c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2206011: add    rsp,0x8
    0x2206015: pop    rbx
    0x2206016: pop    r14
    0x2206018: ret
    0x2206019: add    rbx,0xa8
    0x2206020: mov    rdi,rbx
    0x2206023: add    rsp,0x8
    0x2206027: pop    rbx
    0x2206028: pop    r14
    0x220602a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x220602f: mov    rbx,rax
    0x2206032: mov    rdi,rsp
    0x2206035: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220603a: mov    rdi,rbx
    0x220603d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2205fe0";
}
// XP2 pending 0x2206050
void c6::ProjectAmenities::SetPrereqTech(const char * prereqTech) {
    /* XP2 assembly
    0x2206050: push   r14
    0x2206052: push   rbx
    0x2206053: push   rax
    0x2206054: mov    rbx,rdi
    0x2206057: test   rsi,rsi
    0x220605a: je     2206089
    0x220605c: mov    r14,rsp
    0x220605f: mov    rdi,r14
    0x2206062: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2206067: add    rbx,0xb8
    0x220606e: mov    rdi,rbx
    0x2206071: mov    rsi,r14
    0x2206074: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2206079: mov    rdi,rsp
    0x220607c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2206081: add    rsp,0x8
    0x2206085: pop    rbx
    0x2206086: pop    r14
    0x2206088: ret
    0x2206089: add    rbx,0xb8
    0x2206090: mov    rdi,rbx
    0x2206093: add    rsp,0x8
    0x2206097: pop    rbx
    0x2206098: pop    r14
    0x220609a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x220609f: mov    rbx,rax
    0x22060a2: mov    rdi,rsp
    0x22060a5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22060aa: mov    rdi,rbx
    0x22060ad: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2206050";
}
// XP2 pending 0x22060c0
void c6::ProjectAmenities::SetProjectType(const char * projectType) {
    /* XP2 assembly
    0x22060c0: push   r14
    0x22060c2: push   rbx
    0x22060c3: push   rax
    0x22060c4: mov    rbx,rsi
    0x22060c7: mov    r14,rdi
    0x22060ca: lea    rdi,[r14+0x48]
    0x22060ce: test   rbx,rbx
    0x22060d1: je     22060e5
    0x22060d3: mov    rsi,rbx
    0x22060d6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22060db: mov    rdi,rbx
    0x22060de: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22060e3: jmp    22060ec
    0x22060e5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x22060ea: xor    eax,eax
    0x22060ec: mov    DWORD PTR [r14+0x1c],eax
    0x22060f0: add    rsp,0x8
    0x22060f4: pop    rbx
    0x22060f5: pop    r14
    0x22060f7: ret
    */
    throw "TODO: reconstruct 0x22060c0";
}
// XP2 pending 0x2206100
void c6::ProjectAmenities::SetRequiredBuilding(const char * requiredBuilding) {
    /* XP2 assembly
    0x2206100: push   r14
    0x2206102: push   rbx
    0x2206103: push   rax
    0x2206104: mov    rbx,rdi
    0x2206107: test   rsi,rsi
    0x220610a: je     2206139
    0x220610c: mov    r14,rsp
    0x220610f: mov    rdi,r14
    0x2206112: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2206117: add    rbx,0xc8
    0x220611e: mov    rdi,rbx
    0x2206121: mov    rsi,r14
    0x2206124: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2206129: mov    rdi,rsp
    0x220612c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2206131: add    rsp,0x8
    0x2206135: pop    rbx
    0x2206136: pop    r14
    0x2206138: ret
    0x2206139: add    rbx,0xc8
    0x2206140: mov    rdi,rbx
    0x2206143: add    rsp,0x8
    0x2206147: pop    rbx
    0x2206148: pop    r14
    0x220614a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x220614f: mov    rbx,rax
    0x2206152: mov    rdi,rsp
    0x2206155: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220615a: mov    rdi,rbx
    0x220615d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2206100";
}
// XP2 pending 0x2206170
void c6::ProjectAmenities::SetShortName(const char * shortName) {
    /* XP2 assembly
    0x2206170: add    rdi,0x50
    0x2206174: test   rsi,rsi
    0x2206177: je     220617e
    0x2206179: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220617e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2206170";
}
// XP2 pending 0x2242240
void c6::ProjectAmenities::SetIsSpaceRace(bool spaceRace) {
    /* XP2 assembly
    0x2242240: mov    al,BYTE PTR [rdi+0xe8]
    0x2242246: add    sil,sil
    0x2242249: and    al,0xfd
    0x224224b: or     al,sil
    0x224224e: mov    BYTE PTR [rdi+0xe8],al
    0x2242254: ret
    */
    throw "TODO: reconstruct 0x2242240";
}
// XP2 pending 0x2242260
void c6::ProjectAmenities::SetIsUnlocksFromEffect(bool unlocksFromEffect) {
    /* XP2 assembly
    0x2242260: mov    al,BYTE PTR [rdi+0xe8]
    0x2242266: shl    sil,0x2
    0x224226a: and    al,0xfb
    0x224226c: or     al,sil
    0x224226f: mov    BYTE PTR [rdi+0xe8],al
    0x2242275: ret
    */
    throw "TODO: reconstruct 0x2242260";
}
// XP2 pending 0x2206190
void c6::ProjectAmenities::SetVisualBuildingType(const char * visualBuildingType) {
    /* XP2 assembly
    0x2206190: push   r14
    0x2206192: push   rbx
    0x2206193: push   rax
    0x2206194: mov    rbx,rdi
    0x2206197: test   rsi,rsi
    0x220619a: je     22061c9
    0x220619c: mov    r14,rsp
    0x220619f: mov    rdi,r14
    0x22061a2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x22061a7: add    rbx,0xd8
    0x22061ae: mov    rdi,rbx
    0x22061b1: mov    rsi,r14
    0x22061b4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x22061b9: mov    rdi,rsp
    0x22061bc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22061c1: add    rsp,0x8
    0x22061c5: pop    rbx
    0x22061c6: pop    r14
    0x22061c8: ret
    0x22061c9: add    rbx,0xd8
    0x22061d0: mov    rdi,rbx
    0x22061d3: add    rsp,0x8
    0x22061d7: pop    rbx
    0x22061d8: pop    r14
    0x22061da: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x22061df: mov    rbx,rax
    0x22061e2: mov    rdi,rsp
    0x22061e5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22061ea: mov    rdi,rbx
    0x22061ed: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2206190";
}
// XP2 pending 0x20a0fa0
bool c6::ProjectAmenities::IsWMD() const {
    /* XP2 assembly
    0x20a0fa0: mov    al,BYTE PTR [rdi+0xe8]
    0x20a0fa6: and    al,0x8
    0x20a0fa8: shr    al,0x3
    0x20a0fab: ret
    */
    throw "TODO: reconstruct 0x20a0fa0";
}
// XP2 pending 0x2242280
void c6::ProjectAmenities::SetIsWMD(bool wMD) {
    /* XP2 assembly
    0x2242280: mov    al,BYTE PTR [rdi+0xe8]
    0x2242286: shl    sil,0x3
    0x224228a: and    al,0xf7
    0x224228c: or     al,sil
    0x224228f: mov    BYTE PTR [rdi+0xe8],al
    0x2242295: ret
    */
    throw "TODO: reconstruct 0x2242280";
}
// XP2 pending 0x21d5fd0
const GameCore::Definition::ProjectPrereqReferenceCollection & c6::ProjectAmenities::GetAntecedantProjectCollectionReference() const {
    /* XP2 assembly
    0x21d5fd0: lea    rax,[rdi+0xf0]
    0x21d5fd7: ret
    */
    throw "TODO: reconstruct 0x21d5fd0";
}
// XP2 pending 0x229aee0
void c6::ProjectAmenities::SetAntecedantProjectCollectionReference(GameCore::Definition::ProjectPrereqReferenceCollection && antecedantProjectCollectionReference) {
    /* XP2 assembly
    0x229aee0: add    rdi,0xf0
    0x229aee7: jmp    1ed0a10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>&&)@plt>
    */
    throw "TODO: reconstruct 0x229aee0";
}
// XP2 pending 0x229b260
void c6::ProjectAmenities::SetGreatPersonPointsReference(GameCore::Definition::Project_GreatPersonPointReferenceCollection && greatPersonPointsReference) {
    /* XP2 assembly
    0x229b260: add    rdi,0x108
    0x229b267: jmp    1e2bbc0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_GreatPersonPoint>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_GreatPersonPoint>&&)@plt>
    */
    throw "TODO: reconstruct 0x229b260";
}
// XP2 pending 0x229b320
void c6::ProjectAmenities::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x229b320: mov    QWORD PTR [rdi+0x120],rsi
    0x229b327: ret
    */
    throw "TODO: reconstruct 0x229b320";
}
// XP2 pending 0x229b350
void c6::ProjectAmenities::SetPrereqDistrictReference(const GameCore::Definition::District * prereqDistrictReference) {
    /* XP2 assembly
    0x229b350: mov    QWORD PTR [rdi+0x128],rsi
    0x229b357: ret
    */
    throw "TODO: reconstruct 0x229b350";
}
// XP2 pending 0x229b380
void c6::ProjectAmenities::SetPrereqProjectCollectionReference(GameCore::Definition::ProjectPrereqReferenceCollection && prereqProjectCollectionReference) {
    /* XP2 assembly
    0x229b380: add    rdi,0x130
    0x229b387: jmp    1ed0a10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>&&)@plt>
    */
    throw "TODO: reconstruct 0x229b380";
}
// XP2 pending 0x229b3b0
void c6::ProjectAmenities::SetPrereqResourceReference(const GameCore::Definition::Resource * prereqResourceReference) {
    /* XP2 assembly
    0x229b3b0: mov    QWORD PTR [rdi+0x148],rsi
    0x229b3b7: ret
    */
    throw "TODO: reconstruct 0x229b3b0";
}
// XP2 pending 0x229b3e0
void c6::ProjectAmenities::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x229b3e0: mov    QWORD PTR [rdi+0x150],rsi
    0x229b3e7: ret
    */
    throw "TODO: reconstruct 0x229b3e0";
}
// XP2 pending 0x229b410
void c6::ProjectAmenities::SetRequiredBuildingReference(const GameCore::Definition::Building * requiredBuildingReference) {
    /* XP2 assembly
    0x229b410: mov    QWORD PTR [rdi+0x158],rsi
    0x229b417: ret
    */
    throw "TODO: reconstruct 0x229b410";
}
// XP2 pending 0x285f7a0
const GameCore::Definition::Building * c6::ProjectAmenities::GetVisualBuildingReference() const {
    /* XP2 assembly
    0x285f7a0: mov    rax,QWORD PTR [rdi+0x160]
    0x285f7a7: ret
    */
    throw "TODO: reconstruct 0x285f7a0";
}
// XP2 pending 0x229b440
void c6::ProjectAmenities::SetVisualBuildingReference(const GameCore::Definition::Building * visualBuildingReference) {
    /* XP2 assembly
    0x229b440: mov    QWORD PTR [rdi+0x160],rsi
    0x229b447: ret
    */
    throw "TODO: reconstruct 0x229b440";
}
// XP2 pending 0x229b730
void c6::ProjectAmenities::SetYieldConversionsCollectionReference(GameCore::Definition::Project_YieldConversionReferenceCollection && yieldConversionsCollectionReference) {
    /* XP2 assembly
    0x229b730: add    rdi,0x168
    0x229b737: jmp    1ec7e50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_YieldConversion>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_YieldConversion>&&)@plt>
    */
    throw "TODO: reconstruct 0x229b730";
}
// XP2 pending 0x231d560
void c6::ProjectAmenities::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d560: push   r14
    0x231d562: push   rbx
    0x231d563: push   rax
    0x231d564: mov    r14,rsi
    0x231d567: mov    rbx,rdi
    0x231d56a: call   1f625a0 <GameCore::Definition::Project::GetTypeName() const@plt>
    0x231d56f: mov    rdi,rbx
    0x231d572: mov    rsi,r14
    0x231d575: mov    rdx,rax
    0x231d578: add    rsp,0x8
    0x231d57c: pop    rbx
    0x231d57d: pop    r14
    0x231d57f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231d560";
}
#endif // XP2 scaffold
