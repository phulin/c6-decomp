#include "c6/monopolies.hpp"

#include "c6/builder.hpp"
#include "c6/city_transfer.hpp"
#include "c6/relations.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace c6::monopolies {
namespace {

constexpr Hash economic_mode = 0x10c40410;
constexpr Hash luxury = 0xa9f06a65;

bool valid(const auto& rows, Int index) {
    return static_cast<Hash>(index) < rows.size();
}

Int add(Int a, Int b) {
    return static_cast<Int>(static_cast<Hash>(a) + static_cast<Hash>(b));
}

Int multiply(Int a, Int b) {
    return static_cast<Int>(static_cast<Hash>(a) * static_cast<Hash>(b));
}

// XP2 first converts the floating ratio to Q8, then multiplies by the map count.
bool qualifies(Int total, Int controlled, Int percent, bool round_up) {
    const Int total_q8 = multiply(total, 256);
    if (total_q8 <= 0) return false;
    if (total_q8 == 256) return controlled >= 1;
    const float ratio = static_cast<float>(percent) * 0.01f;
    const float whole = std::floor(ratio);
    const Int fraction = static_cast<Int>((ratio - whole) * 256.0f) & 255;
    const Int ratio_q8 = multiply(static_cast<Int>(whole), 256) | fraction;
    const Int needed_q8 = static_cast<Int>((std::int64_t{total_q8} * ratio_q8) >> 8);
    const Int needed = (needed_q8 >> 8) + (round_up && (needed_q8 & 255));
    return controlled >= needed;
}

const initialization::Initializer& game(const Manager& manager) {
    if (!manager.world) throw std::logic_error("missing economic world");
    return manager.world->game.grants.game;
}

const plot_yield::Plot* site(const builder::World& world, Int player, PlotCoord location) {
    const auto* plot = world.yields.map.GetPlot(location);
    if (player == -1 || !location.IsValid() || !plot) return nullptr;
    const auto& data = world.yields.plots.at(plot->index);
    return data.resource == -1 ? nullptr : &data;
}

void remove_business(std::vector<Business>& businesses, Int player, const plot_yield::Plot* plot) {
    if (!plot) return;
    const auto match = std::ranges::find_if(businesses, [&](const Business& item) {
        return item.player == player && item.resource == plot->resource;
    });
    if (match != businesses.end()) businesses.erase(match);
}

// The native loops work on a copy. Even a matching record stays unchanged.
void toggle_copy(const std::vector<Business>& businesses, Int player,
                 const plot_yield::Plot* plot, bool deactivated) {
    if (!plot || plot->improvement == -1) return;
    for (auto item : businesses) {
        if (item.player == player && item.resource == plot->resource) {
            item.deactivated = deactivated;
            break;
        }
    }
}

} // namespace

// Linux XP2 RVA 0x264f800
ResourceMonopolySummary::ResourceMonopolySummary() : player(-1), count(0) {}

// Linux XP2 RVA 0x2646f40
void Manager::Reset() {
    if (!world) throw std::logic_error("missing economic world");
    const auto size = world->yields.defs.resources.size();
    summaries_.clear();
    summaries_.resize(size);
    map_resources.assign(size, 0);
    controlled_.assign(64, std::vector<Int>(size));
    industries.clear();
    corporations.clear();
}

// Linux XP2 RVA 0x26471c0
bool Manager::IsActive() const {
    return capability && capability(economic_mode);
}

// Linux XP2 RVA 0x264a3e0
bool Manager::IsAllowedToUse(Int player) const {
    if (!IsActive()) return false;
    const auto& live = game(*this);
    if (live.config.IsAnyMultiplayer()) {
        if (!valid(live.processor.players, player) || !live.processor.players[player].valid ||
            !live.config.slots[player].IsHuman()) return true;
        const auto value = allowance(player, economic_mode);
        return value == 1 || value == 2;
    }
    const auto local = live.processor.local_player;
    return local == -1 || allowance(local, economic_mode) == 1;
}

// Linux XP2 RVA 0x26472c0
void Manager::RecalculateValues() {
    if (!IsActive()) return;
    CalculatePlayerControlledResources();
    CalculateResourceMonopolies();
}

// Linux XP2 RVA 0x2b6cc40
bool IsResourceExtractableAt(const builder::World& world, Int player, const Map::Plot* plot) {
    return world.GetResourceExtractableAt(player, plot) != -1;
}

// Linux XP2 RVA 0x26472e0
void Manager::CalculatePlayerControlledResources() {
    const auto& live = game(*this);
    const auto& yields = world->yields;
    auto visit = [&](Int owner, auto apply) {
        for (Int id : live.players.at(owner).city_order) {
            if (!cities || &cities->cities != &world->game)
                throw std::logic_error("missing matching city plots");
            std::vector<Int> purchased;
            cities->GetPurchasedPlots({owner, static_cast<Hash>(id)}, purchased);
            for (Int index : purchased) {
                if (const auto* plot = yields.map.GetPlot(index))
                    apply(plot, yields.plots.at(index).resource);
            }
        }
    };
    for (Int player : live.lists.majors) {
        if (player == -1 || !IsAllowedToUse(player) || !valid(controlled_, player)) continue;
        auto& counts = controlled_[player];
        std::ranges::fill(counts, 0);
        visit(player, [&](const Map::Plot* plot, Int type) {
            if (type != -1 && IsResourceExtractableAt(*world, player, plot) && valid(counts, type))
                counts[type] = add(counts[type], 1);
        });
        for (Int minor : live.lists.minors) {
            const auto* viewer = yields.players.GetValidPlayer(minor);
            if (!viewer || viewer->suzerain == -1 || viewer->suzerain != player) continue;
            visit(minor, [&](const Map::Plot*, Int type) {
                const auto visible = yields.GetPlayerVisibleResource(*viewer, type);
                if (valid(counts, visible) && counts[visible] > 0)
                    counts[visible] = add(counts[visible], 1);
            });
        }
    }
}

// Linux XP2 RVA 0x2647770
void Manager::CalculateResourceMonopolies() {
    for (Int type = 0; valid(summaries_, type); ++type) {
        auto& summary = summaries_[type];
        for (Int player : game(*this).lists.majors) {
            if (player == -1) continue;
            const auto count = controlled_.at(player).at(type);
            if (HasResourceMonopolyOf(player, type)) {
                const auto prior = summary.player;
                if (prior != -1 && prior != player && lost) lost(prior, type);
                summary.player = player;
                summary.count = count;
                if (prior != player && gained) gained(player, type);
            } else if (summary.player == player) {
                summary.player = -1;
                summary.count = 0;
                // The clear branch at 0x2647aab dispatches the same slot as a new gain.
                if (gained) gained(player, type);
            }
        }
    }
}

// Linux XP2 RVA 0x2648c00
void Manager::OnResourceVisibilityChanged(const initialization::Player* player, Int resource) {
    if (player && resource != -1) RecalculateValues();
}

// Linux XP2 RVA 0x2649920
Int Manager::GetNumControlledResources(Int player, Int resource) const {
    return controlled_.at(player).at(resource);
}

// Linux XP2 RVA 0x264ccc0
Int Manager::GetNumResourceType(Int resource) const {
    return map_resources.at(resource);
}

// Linux XP2 RVA 0x264a470
bool Manager::HasResourceMonopoly(Int player) const {
    if (!valid(controlled_, player)) return false;
    const auto& row = controlled_[player];
    for (Int type = 0; valid(row, type); ++type)
        if (valid(map_resources, type) && qualifies(map_resources[type], row[type], parameters.required, false))
            return true;
    return false;
}

// Linux XP2 RVA 0x264a5c0
bool Manager::HasResourceMonopolyOf(Int player, Int resource) const {
    if (player == -1 || !valid(summaries_, resource)) return false;
    const auto& defs = world->yields.defs.resources;
    if (valid(defs, resource) && defs[resource].class_hash != luxury) return false;
    return valid(controlled_, player) && valid(controlled_[player], resource) &&
           qualifies(map_resources.at(resource), controlled_[player][resource], parameters.required, true);
}

// Linux XP2 RVA 0x264b860
bool Manager::IsResourceMonopoly(Int resource) const {
    return valid(summaries_, resource) && summaries_[resource].player != -1;
}

// Linux XP2 RVA 0x264b8a0
Int Manager::GetResourceMonopolyPlayer(Int resource) const {
    return valid(summaries_, resource) ? summaries_[resource].player : -1;
}

// Linux XP2 RVA 0x2649f70
void Manager::GetMapResources(std::vector<Int>& result) const {
    for (Int type = 0; valid(summaries_, type); ++type) result.push_back(map_resources.at(type));
}

// Linux XP2 RVA 0x2649fe0
void Manager::GetResourceMonopolies(std::vector<ResourceMonopolySummary>& result) const {
    result.insert(result.end(), summaries_.begin(), summaries_.end());
}

// Linux XP2 RVA 0x264b680
void Manager::GetPlayerControlledResources(std::vector<std::vector<Int>>& result) const {
    result = controlled_;
}

// Linux XP2 RVA 0x26481c0
void Manager::OnImprovementPillaged(const Map::Plot* plot, Int type) {
    RecalculateValues();
    if (!plot || !valid(world->definitions, type)) return;
    const auto owner = world->yields.plots.at(plot->index).owner;
    const auto mode = world->definitions[type].mode;
    if (mode == builder::Mode::industry) DeactivateIndustry(owner, plot->location);
    else if (mode == builder::Mode::corporation) DeactivateCorporation(owner, plot->location);
}

// Linux XP2 RVA 0x2648290
void Manager::OnImprovementRepaired(const Map::Plot* plot, Int type) {
    RecalculateValues();
    if (!plot || !valid(world->definitions, type)) return;
    const auto owner = world->yields.plots.at(plot->index).owner;
    const auto mode = world->definitions[type].mode;
    if (mode == builder::Mode::industry) ReactivateIndustry(owner, plot->location);
    else if (mode == builder::Mode::corporation) ReactivateCorporation(owner, plot->location);
}

// Linux XP2 RVA 0x2648360
void Manager::OnImprovementDestroyed(const Map::Plot* plot, Int, Int type, bool) {
    RecalculateValues();
    if (!plot || !valid(world->definitions, type)) return;
    const auto owner = world->yields.plots.at(plot->index).owner;
    const auto mode = world->definitions[type].mode;
    if (mode == builder::Mode::industry) RemoveIndustry(owner, plot->location);
    else if (mode == builder::Mode::corporation) RemoveCorporation(owner, plot->location);
}

// Linux XP2 RVA 0x2648c10
void Manager::EstablishIndustry(Int player, PlotCoord location) {
    if (const auto* plot = site(*world, player, location))
        industries.push_back({player, plot->resource});
}

// Linux XP2 RVA 0x2649940
void Manager::DeactivateIndustry(Int player, PlotCoord location) {
    toggle_copy(industries, player, site(*world, player, location), true);
}

// Linux XP2 RVA 0x26499e0
void Manager::DeactivateCorporation(Int player, PlotCoord location) {
    toggle_copy(corporations, player, site(*world, player, location), true);
}

// Linux XP2 RVA 0x2649ad0
void Manager::ReactivateIndustry(Int player, PlotCoord location) {
    toggle_copy(industries, player, site(*world, player, location), false);
}

// Linux XP2 RVA 0x2649b70
void Manager::ReactivateCorporation(Int player, PlotCoord location) {
    toggle_copy(corporations, player, site(*world, player, location), false);
}

// Linux XP2 RVA 0x2649c60
void Manager::RemoveIndustry(Int player, PlotCoord location) {
    remove_business(industries, player, site(*world, player, location));
}

// Linux XP2 RVA 0x2649d20
void Manager::RemoveCorporation(Int player, PlotCoord location) {
    remove_business(corporations, player, site(*world, player, location));
}

// Linux XP2 RVA 0x264abb0
bool Manager::HasIndustry(Int player) const {
    return player != -1 && std::ranges::find(industries, player, &Business::player) != industries.end();
}

// Linux XP2 RVA 0x2649de0
bool Manager::HasIndustryOf(Int player, Int resource) const {
    return player != -1 && std::ranges::any_of(industries, [&](const Business& entry) {
        return entry.player == player && entry.resource == resource;
    });
}

// Linux XP2 RVA 0x264ac00
bool Manager::HasCorporation(Int player) const {
    return player != -1 && std::ranges::find(corporations, player, &Business::player) != corporations.end();
}

// Linux XP2 RVA 0x264ac50
bool Manager::HasCorporationOf(Int player, Int resource) const {
    return player != -1 && std::ranges::any_of(corporations, [&](const Business& entry) {
        return entry.player == player && entry.resource == resource;
    });
}

// Linux XP2 RVA 0x26498a0
Int Manager::GetCorporationPlayer(Int resource) const {
    Int owner = -1;
    for (const auto& item : corporations)
        if (item.resource == resource) owner = item.player;
    return owner;
}

// Linux XP2 RVA 0x264b790
Int Manager::GetNumIndustries(Int player, bool) const {
    return static_cast<Int>(std::ranges::count(industries, player, &Business::player));
}

// Linux XP2 RVA 0x264b7e0
Int Manager::GetNumCorporations(Int player, bool) const {
    return static_cast<Int>(std::ranges::count(corporations, player, &Business::player));
}

// Linux XP2 RVA 0x2c0b8f0
bool HasRouteTo(const trade::Manager& trade, Int player, Int other) {
    return diplomacy::CountOutgoingRoutesTo(trade, player, other) > 0;
}

// Linux XP2 RVA 0x264b8e0
Int Manager::GetGoldFromMonopolies(Int player) const {
    if (player == -1) return 0;
    Int total = 0;
    for (Int type = 0; valid(summaries_, type); ++type) {
        const auto& summary = summaries_[type];
        if (summary.player != player) continue;
        const auto count = GetNumResourceType(type);
        if (count <= 0) continue;
        const auto percent = multiply(summary.count, 100) / count;
        Int gold = parameters.base_gold;
        if (percent >= parameters.medium) gold = parameters.medium_gold;
        if (percent >= parameters.maximum) gold = parameters.maximum_gold;
        total = add(total, gold);
    }
    Int partners = 0;
    for (Int other : game(*this).lists.majors)
        if (other != player && trade && HasRouteTo(*trade, player, other)) ++partners;
    return total > 0 ? add(total, multiply(partners, parameters.foreign_trade_gold)) : total;
}

// Linux XP2 RVA 0x264ba80
Int Manager::GetTourismFromMonopolies(Int player) const {
    if (player == -1) return 0;
    Int total = 0;
    for (Int type = 0; valid(summaries_, type); ++type) {
        const auto& summary = summaries_[type];
        if (summary.player != player) continue;
        Int factor = 1;
        if (HasIndustryOf(player, type)) factor += 2;
        if (HasCorporationOf(player, type)) factor += 2;
        Int without = 0;
        for (Int other : game(*this).lists.majors)
            if (other != player && GetNumControlledResources(other, type) == 0) ++without;
        total = add(total, multiply(multiply(factor, summary.count), without));
    }
    return total;
}

} // namespace c6::monopolies
