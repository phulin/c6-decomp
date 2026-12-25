#include <algorithm>
#include <functional>
#include <queue>

#include "Strategy.hpp"

// Where to found the next city.
namespace Policies::Heuristic {

const int DISTANCE_PRESSURE[11] = {256, 230, 204, 179, 153, 128, 102, 76, 51, 25, 0};

namespace {

// How far a settler may walk, in movement.
constexpr int MAX_TRAVEL = 24;
constexpr int CITY_RADIUS = 3;
constexpr int LOYALTY_SCALE = 256;

bool IsFree(const View& view, const Tile& tile) { return tile.owner == NONE || tile.owner == view.Known().player; }

bool HasUsableRoad(const Tile& tile) { return tile.road && !tile.road_pillaged; }

bool CanFound(const View& view, int plot, const Tile& tile) {
    return !tile.IsWater() && tile.terrain != Terrain::MOUNTAIN && tile.feature != Feature::OASIS && tile.feature != Feature::FIRE &&
           IsFree(view, tile) && tile.city == NONE && !tile.district && !tile.wonder && !tile.natural_wonder && !view.IsReserved(plot);
}

// Movement from here to each place within reach, over what the player knows.
std::map<int, int> FindTravel(const View& view, const Board& board, int origin) {
    const auto& facts = view.Known();
    const bool embarks = view.SettlerEmbarks(origin), sails = view.SettlerSails(origin);
    std::map<int, int> costs{{origin, 0}};
    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<>> pending;
    pending.push({0, origin});
    int near[6];
    while (!pending.empty()) {
        const auto [cost, from] = pending.top();
        pending.pop();
        const Tile* source = FindTile(view, from);
        if (costs[from] != cost || !source) continue;
        const int count = board.GetNeighbors(from, near);
        for (int i = 0; i < count; ++i) {
            const int to = near[i];
            const Tile* tile = FindTile(view, to);
            if (!tile || tile->terrain == Terrain::MOUNTAIN || tile->feature == Feature::ICE || tile->blocks_movement) continue;
            if (tile->IsWater() && (!embarks || (tile->terrain == Terrain::OCEAN && !sails))) continue;
            if (!IsFree(view, *tile)) {
                const auto peer = facts.peers.find(tile->owner);
                if (tile->city != NONE || peer == facts.peers.end() || !(peer->second.open_borders || peer->second.at_war)) continue;
            }
            int step = 1;
            if (source->IsWater() != tile->IsWater()) {
                if (view.HasCliff(from, to)) continue;
                step = 3;
            } else if (!tile->IsWater() && !(HasUsableRoad(*source) && HasUsableRoad(*tile))) {
                const bool plants = tile->feature == Feature::WOODS || tile->feature == Feature::RAINFOREST ||
                                    tile->feature == Feature::MARSH || tile->feature == Feature::FIRE;
                step = 1 + tile->hills + plants + 2 * view.HasRiver(from, to) + tile->rough;
            }
            const auto old = costs.find(to);
            if (cost + step <= MAX_TRAVEL && (old == costs.end() || cost + step < old->second)) {
                costs[to] = cost + step;
                pending.push({cost + step, to});
            }
        }
    }
    return costs;
}

// Tells whether two places are on different land. Cities may then be closer.
class Landmasses {
public:
    Landmasses(const View& view, const Board& board) : m_view(view), m_board(board) {}

    bool AreSeparate(int site, int other) {
        if (!FindTile(m_view, other)) return false;
        const int a = FindMass(site), b = FindMass(other);
        return a != b && !(m_open_ended[a] && m_open_ended[b]);
    }

private:
    int FindMass(int site) {
        const auto found = m_masses.find(site);
        if (found != m_masses.end()) return found->second;
        const int mass = static_cast<int>(m_open_ended.size());
        bool open_ended = false;
        std::vector<int> pending{site};
        m_masses[site] = mass;
        int near[6];
        while (!pending.empty()) {
            const int plot = pending.back();
            pending.pop_back();
            const int count = m_board.GetNeighbors(plot, near);
            for (int i = 0; i < count; ++i) {
                const Tile* tile = FindTile(m_view, near[i]);
                if (!tile) open_ended = true;
                // Mountains count as land here.
                else if (!tile->IsWater() && m_masses.emplace(near[i], mass).second) pending.push_back(near[i]);
            }
        }
        m_open_ended.push_back(open_ended);
        return mass;
    }

    const View& m_view;
    const Board& m_board;
    std::map<int, int> m_masses;
    // Whether the land runs into tiles the player has not seen.
    std::vector<bool> m_open_ended;
};

int ValueYields(const Yields& y) {
    const auto limit = [](int amount) { return std::clamp(amount, -1000, 1000); };
    return (2 * limit(y.food) + 3 * limit(y.production) + limit(y.gold) / 2 + 2 * limit(y.science) + 2 * limit(y.culture) + limit(y.faith)) / 100;
}

int ValueResource(const View& view, int resource) {
    if (resource == NONE) return 0;
    switch (view.Known().resources.at(resource).resource_class) {
    case ResourceClass::LUXURY: return 8;
    case ResourceClass::STRATEGIC: return 6;
    default: return 0;
    }
}

// Whether this water is a lake: at most nine tiles with land all around, even
// if everything unknown is water.
bool IsLake(const View& view, const Board& board, int plot) {
    constexpr std::size_t MAX_LAKE = 9;
    std::vector<int> lake{plot};
    int near[6];
    for (std::size_t i = 0; i < lake.size(); ++i) {
        const int count = board.GetNeighbors(lake[i], near);
        for (int j = 0; j < count; ++j) {
            const Tile* tile = FindTile(view, near[j]);
            if ((tile && !tile->IsWater()) || std::find(lake.begin(), lake.end(), near[j]) != lake.end()) continue;
            if (lake.size() == MAX_LAKE) return false;
            lake.push_back(near[j]);
        }
    }
    return true;
}

int ValueWater(const View& view, const Board& board, int site) {
    if (view.Known().tiles[site].river) return 16;
    bool coast = false;
    int near[6];
    const int count = board.GetNeighbors(site, near);
    for (int i = 0; i < count; ++i) {
        const Tile* tile = FindTile(view, near[i]);
        if (!tile) continue;
        if (tile->feature == Feature::OASIS || tile->fresh_water) return 16;
        if (!tile->IsWater()) continue;
        coast = true;
        if (IsLake(view, board, near[i])) return 16;
    }
    return coast ? 5 : 0;
}

class SiteEconomy {
public:
    SiteEconomy(const View& view, const Board& board) : m_view(view), m_board(board) {}

    int Score(int site) {
        const auto& facts = m_view.Known();
        const int center = facts.tiles[site].resource;
        const int center_value = ValueYields(m_view.SiteYields(site, true));
        std::vector<const PressureSource*> nearby;
        for (const auto& city : facts.pressure)
            if (m_board.GetDistance(site, city.plot) <= 8) nearby.push_back(&city);
        const auto nearest = [&](int plot, bool own) {
            int best = 1000;
            for (const auto* city : nearby)
                if ((city->owner == facts.player) == own) best = std::min(best, m_board.GetDistance(plot, city->plot));
            return best;
        };
        std::vector<int> first, later;
        std::set<int> resources;
        int claims = ValueResource(m_view, center);
        if (center != NONE) resources.insert(center);
        for (const int plot : m_board.GetDisk(site, CITY_RADIUS)) {
            const Tile* tile = FindTile(m_view, plot);
            if (plot == site || !tile || !IsFree(m_view, *tile)) continue;
            if (tile->city != NONE || tile->district || tile->wonder || m_view.IsReserved(plot)) continue;
            const int distance = m_board.GetDistance(site, plot);
            auto known = m_yields.find(plot);
            if (known == m_yields.end()) known = m_yields.emplace(plot, m_view.SiteYields(plot, false)).first;
            const Yields& yields = known->second;
            if (distance == 1) first.push_back(ValueYields(yields) + std::clamp(yields.food / 100, 0, 3));
            else later.push_back(ValueYields(yields) - (distance == 3));

            if (tile->owner != NONE) continue;
            if (!tile->IsWater() && tile->terrain != Terrain::MOUNTAIN) {
                if (nearest(plot, true) > CITY_RADIUS) claims += (distance == 1 ? 3 : 1) + (nearest(plot, false) <= 5 ? 2 : 0);
                else if (distance == 1) claims += 1;
            }
            if (tile->resource != NONE && resources.insert(tile->resource).second) {
                const int value = ValueResource(m_view, tile->resource);
                claims += distance == 1 ? value : value / 2;
            }
        }
        std::sort(first.rbegin(), first.rend());
        std::sort(later.rbegin(), later.rend());
        constexpr int WEIGHTS[] = {4, 2, 1};
        int score = 3 * center_value + claims + ValueWater(m_view, m_board, site);
        for (std::size_t i = 0; i < 3; ++i) {
            if (i < first.size()) score += WEIGHTS[i] * first[i];
            if (i < later.size()) score += later[i];
        }
        return score;
    }

private:
    const View& m_view;
    const Board& m_board;
    std::map<int, Yields> m_yields;
};

// The loyalty a new city would gain or lose each turn, in 1/256.
int GetLoyalty(const View& view, const Board& board, int site) {
    long long own = view.OwnPressure(site), foreign = 0;
    for (const auto& city : view.Known().pressure) {
        const int distance = board.GetDistance(site, city.plot);
        if (distance > 10) continue;
        (city.owner == view.Known().player ? own : foreign) += city.pressure * DISTANCE_PRESSURE[distance] / LOYALTY_SCALE;
    }
    const int population = GetPopulationLoyalty(own, foreign);
    return population >= 0 ? population : population + view.LoyaltySupport(site) * LOYALTY_SCALE;
}

} // namespace

int GetPopulationLoyalty(long long own, long long foreign) {
    if (own == foreign) return 0;
    if (own == 0) return -20 * LOYALTY_SCALE;
    if (foreign == 0) return 20 * LOYALTY_SCALE;
    const long long ratio = std::clamp(std::max(own, foreign) * LOYALTY_SCALE / std::min(own, foreign), 1LL * LOYALTY_SCALE, 3LL * LOYALTY_SCALE);
    return 20 * static_cast<int>((ratio - LOYALTY_SCALE) / 2) * (own > foreign ? 1 : -1);
}

std::vector<Site> RankSites(const View& view, int origin) {
    std::vector<Site> sites;
    if (!view.CanFoundCities()) return sites;
    const auto& facts = view.Known();
    const Board board(facts);
    Landmasses land(view, board);
    SiteEconomy economy(view, board);
    const bool origin_forbidden = view.ForbidsFounding(origin);
    for (const auto& [site, travel] : FindTravel(view, board, origin)) {
        const Tile* tile = FindTile(view, site);
        if (!tile || !CanFound(view, site, *tile) || (site == origin && origin_forbidden)) continue;
        const int plot = site;
        if (std::any_of(facts.pressure.begin(), facts.pressure.end(), [&](const PressureSource& city) {
                const int distance = board.GetDistance(plot, city.plot);
                return distance <= 2 || (distance == 3 && !land.AreSeparate(plot, city.plot));
            }))
            continue;
        const int loyalty = GetLoyalty(view, board, site);
        if (!facts.cities.empty() && loyalty <= -10 * LOYALTY_SCALE) continue;
        sites.push_back({site, economy.Score(site) - travel * 3 - 6 * std::max(0, -loyalty) / LOYALTY_SCALE});
    }
    std::sort(sites.begin(), sites.end(), [origin](const Site& a, const Site& b) {
        if (a.score != b.score) return a.score > b.score;
        if ((a.plot == origin) != (b.plot == origin)) return a.plot == origin;
        return a.plot < b.plot;
    });
    return sites;
}

} // namespace Policies::Heuristic
