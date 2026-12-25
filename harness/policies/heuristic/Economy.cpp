#include <algorithm>
#include <tuple>

#include "Strategy.hpp"

// What to research, build and improve.
namespace Policies::Heuristic {
namespace {

// A site this good comes before training an army.
constexpr int STRONG_SITE = 90;
constexpr int REINFORCEMENT = 105;

int Weigh(const Yields& y) {
    const long long value = 1LL * y.food + 2LL * y.production + y.gold / 2 + 2LL * y.science + 2LL * y.culture + y.faith / 2;
    return static_cast<int>(std::clamp(value, -10000LL, 10000LL));
}

int RankTechnology(const View& view, const std::string& name, int defense) {
    const auto& facts = view.Known();
    const auto is = [&](const char* other) { return name == other; };
    if (defense >= 50) {
        if (is("TECH_ARCHERY")) return 125;
        if (is("TECH_ANIMAL_HUSBANDRY") && !facts.technologies.count("TECH_ARCHERY")) return 111;
        if (is("TECH_MASONRY")) return 98;
        if (is("TECH_MINING")) return 93;
        if (is("TECH_HORSEBACK_RIDING") || is("TECH_IRON_WORKING")) return 100;
    }
    if (is("TECH_CELESTIAL_NAVIGATION") &&
        std::any_of(facts.cities.begin(), facts.cities.end(), [](const auto& city) { return city.second.on_coast; }))
        return 87;
    static const std::map<std::string, int> RANKS{
        {"TECH_WRITING", 96}, {"TECH_CURRENCY", 89}, {"TECH_ARCHERY", 86}, {"TECH_MINING", 84}, {"TECH_POTTERY", 83},
        {"TECH_BRONZE_WORKING", 81}, {"TECH_MASONRY", 80}, {"TECH_ANIMAL_HUSBANDRY", 79}, {"TECH_HORSEBACK_RIDING", 78},
        {"TECH_IRON_WORKING", 78}, {"TECH_CONSTRUCTION", 72}, {"TECH_ENGINEERING", 72}, {"TECH_IRRIGATION", 66},
        {"TECH_SAILING", 64}, {"TECH_THE_WHEEL", 64},
    };
    const auto found = RANKS.find(name);
    return found == RANKS.end() ? 55 : found->second;
}

int RankCivic(const std::string& name) {
    static const std::map<std::string, int> RANKS{
        {"CIVIC_CODE_OF_LAWS", 120}, {"CIVIC_POLITICAL_PHILOSOPHY", 116}, {"CIVIC_EARLY_EMPIRE", 105}, {"CIVIC_STATE_WORKFORCE", 103},
        {"CIVIC_FOREIGN_TRADE", 99}, {"CIVIC_CRAFTSMANSHIP", 96}, {"CIVIC_DRAMA_POETRY", 88}, {"CIVIC_RECORDED_HISTORY", 84},
        {"CIVIC_GAMES_RECREATION", 82}, {"CIVIC_DEFENSIVE_TACTICS", 79}, {"CIVIC_MILITARY_TRADITION", 78}, {"CIVIC_MYSTICISM", 70},
        {"CIVIC_MILITARY_TRAINING", 70}, {"CIVIC_THEOLOGY", 70},
    };
    const auto found = RANKS.find(name);
    return found == RANKS.end() ? 60 : found->second;
}

// How much each technology would let the player improve.
std::map<int, int> FindUnlocks(const View& view, int mining) {
    const auto& facts = view.Known();
    std::map<int, int> scores;
    for (const auto& [id, city] : facts.cities)
        for (const int plot : city.territory) {
            const Tile* tile = FindTile(view, plot);
            if (!tile || tile->owner != facts.player || tile->improvement != NONE || tile->district || tile->city != NONE || tile->wonder) continue;
            const auto resource = facts.resources.find(tile->resource);
            int technology = NONE;
            if (resource != facts.resources.end()) {
                const auto improvement = facts.improvements.find(resource->second.improvement);
                if (improvement != facts.improvements.end()) technology = improvement->second.technology;
            }
            if (technology != NONE) scores[technology] += resource->second.resource_class == ResourceClass::BONUS ? 9 : 16;
            else if (tile->hills && tile->feature == Feature::NONE) scores[mining] += 5;
        }
    return scores;
}

bool IsDefender(const UnitType& type) {
    switch (type.unit_class) {
    case UnitClass::MELEE:
    case UnitClass::RANGED:
    case UnitClass::ANTI_CAVALRY:
    case UnitClass::LIGHT_CAVALRY:
    case UnitClass::HEAVY_CAVALRY: return type.domain == Domain::LAND;
    default: return false;
    }
}

bool IsTroop(const UnitType& type) { return type.domain == Domain::LAND && type.land_combat && type.unit_class != UnitClass::RECON; }

struct Counts {
    int settlers = 0, charges = 0, scouts = 0, defenders = 0, ranged = 0, traders = 0;

    void Add(const UnitType& type, int unit_charges) {
        if (type.can_found) ++settlers;
        else if (type.name == "UNIT_BUILDER") charges += unit_charges;
        else if (type.can_trade) ++traders;
        else if (type.unit_class == UnitClass::RECON) ++scouts;
        else if (IsDefender(type)) {
            ++defenders;
            ranged += type.unit_class == UnitClass::RANGED;
        }
    }
};

// The unit here that would make a campaign possible. Compares the two best of
// each role.
int FindReinforcement(const View& view, int origin, const std::vector<Item>& items) {
    const auto& facts = view.Known();
    std::vector<std::tuple<int, int, int>> roles[4];
    for (const auto& item : items) {
        if (item.kind != Item::UNIT || item.is_formation || !item.turns) continue;
        const UnitType& type = facts.unit_types.at(item.type);
        if (!IsTroop(type)) continue;
        int role, strength;
        if (type.bombard > 0 && type.attacks_bombard) role = 0, strength = type.bombard;
        else if (type.ranged > 0 && type.attacks_ranged) role = 1, strength = type.ranged;
        else if (type.melee > 0 && type.attacks_melee && type.can_capture) role = type.movement > 2 ? 2 : 3, strength = type.melee;
        else continue;
        if (*item.turns < RECRUITMENT_TURNS) roles[role].emplace_back(-(std::clamp(strength, 0, 200) - 2 * *item.turns), *item.turns, item.type);
    }
    std::vector<std::pair<int, int>> recruits;
    for (auto& role : roles) {
        std::sort(role.begin(), role.end());
        for (std::size_t i = 0; i < role.size() && i < 2; ++i) recruits.emplace_back(std::get<2>(role[i]), std::get<1>(role[i]));
    }
    return recruits.empty() ? NONE : FindRecruit(view, origin, recruits);
}

int RankBuilding(const std::string& name, int defense, bool low_housing) {
    if (name == "BUILDING_WALLS") return defense >= 50 ? 109 : defense > 0 ? 65 : 33;
    if (name == "BUILDING_MONUMENT") return 90;
    if (name == "BUILDING_GRANARY") return low_housing ? 93 : 71;
    for (const char* other : {"BUILDING_WATER_MILL", "BUILDING_LIGHTHOUSE", "BUILDING_LIBRARY", "BUILDING_MARKET", "BUILDING_WORKSHOP"})
        if (name == other) return 89;
    return 52;
}

int RankDistrict(const View& view, const Board& board, const City& city, const std::string& name, int plot) {
    const Tile* tile = FindTile(view, plot);
    if (!tile) return 0;
    int mountains = 0, reefs = 0, districts = 0, sea_resources = 0, near[6];
    bool by_center = false;
    const int count = board.GetNeighbors(plot, near);
    for (int i = 0; i < count; ++i) {
        by_center |= near[i] == city.plot;
        const Tile* next = FindTile(view, near[i]);
        if (!next) continue;
        mountains += next->terrain == Terrain::MOUNTAIN;
        reefs += next->feature == Feature::REEF;
        districts += next->district;
        sea_resources += next->terrain == Terrain::COAST && next->resource != NONE;
    }
    int value = 52;
    if (name == "DISTRICT_CAMPUS") value = 84 + mountains * 7 + reefs * 9;
    else if (name == "DISTRICT_COMMERCIAL_HUB") value = 78 + tile->river * 12;
    else if (name == "DISTRICT_HARBOR") value = 79 + by_center * 10 + sea_resources * 6;
    else if (name == "DISTRICT_GOVERNMENT") value = 87;
    else if (name == "DISTRICT_THEATER" || name == "DISTRICT_INDUSTRIAL_ZONE") value = 80;
    else if (name == "DISTRICT_AQUEDUCT") value = 71;
    else if (name == "DISTRICT_HOLY_SITE") value = 65 + mountains * 5;
    return value + districts * 2 - Weigh(tile->base) / 120 - static_cast<int>(city.worked.count(plot)) * 8 - (tile->resource != NONE) * 5 -
           (tile->improvement != NONE) * 5;
}

int ScoreImprovement(const View& view, const Tile& tile, int improvement) {
    const auto& facts = view.Known();
    const ImprovementType& type = facts.improvements.at(improvement);
    int score = Weigh(type.yields) / 10 + std::clamp(type.housing_hundredths, -1000, 1000) / 10 + std::clamp(type.amenities, -10, 10) * 15;
    const auto resource = facts.resources.find(tile.resource);
    if (resource != facts.resources.end() && resource->second.improvement == improvement)
        switch (resource->second.resource_class) {
        case ResourceClass::LUXURY: score += 41; break;
        case ResourceClass::STRATEGIC: score += 39; break;
        case ResourceClass::BONUS: score += 15; break;
        }
    return score;
}

int RankWorkPlace(const Board& board, const City& city, int plot, const Tile& tile) {
    return static_cast<int>(city.worked.count(plot)) * 16 + (board.GetDistance(city.plot, plot) <= 3 ? Weigh(tile.base) / 30 : 0);
}

// Tiles a builder should work on.
std::map<int, int> FindJobs(const View& view, const Board& board) {
    const auto& facts = view.Known();
    std::map<int, int> jobs;
    for (const auto& [id, city] : facts.cities)
        for (const int plot : city.territory) {
            const Tile* tile = FindTile(view, plot);
            if (!tile || !tile->visible || tile->owner != facts.player) continue;
            std::optional<int> score;
            if (tile->improvement != NONE) {
                if (tile->pillaged) score = 21 + (facts.improvements.count(tile->improvement) ? ScoreImprovement(view, *tile, tile->improvement) : 0);
            } else {
                for (const int improvement : view.Improvements(plot)) {
                    const int value = ScoreImprovement(view, *tile, improvement);
                    if (!score || value > *score) score = value;
                }
            }
            if (score) jobs[plot] = *score + RankWorkPlace(board, city, plot, *tile);
        }
    return jobs;
}

} // namespace

std::optional<Command> ChooseResearch(const View& view, bool civic) {
    const auto options = civic ? view.Civics() : view.Technologies();
    int defense = 0;
    std::map<int, int> unlocks;
    if (!civic) {
        defense = GetDefenseNeed(view);
        const auto mining = std::find_if(options.begin(), options.end(), [](const Research& option) { return option.name == "TECH_MINING"; });
        unlocks = FindUnlocks(view, mining == options.end() ? NONE : mining->id);
    }
    std::optional<std::tuple<int, int, int>> best;
    for (const auto& option : options) {
        int score = civic ? RankCivic(option.name) : RankTechnology(view, option.name, defense) + std::min(unlocks[option.id], 28);
        score -= option.remaining / 1000 + (option.early ? 0 : 8);
        const std::tuple<int, int, int> rank(score, -option.remaining, -option.id);
        if (!best || rank > *best) best = rank;
    }
    if (!best) return std::nullopt;
    Command command;
    command.kind = civic ? Command::CIVIC : Command::RESEARCH;
    command.target = -std::get<2>(*best);
    return command;
}

std::optional<Command> ChooseProduction(const View& view, int id) {
    const auto& facts = view.Known();
    const Board board(facts);
    const City& city = facts.cities.at(id);
    Counts counts;
    int troops = 0;
    bool training_troop = false;
    for (const auto& [unit_id, unit] : facts.units) {
        const UnitType& type = facts.unit_types.at(unit.type);
        counts.Add(type, unit.charges);
        troops += unit.health >= 40 && !unit.embarked && IsTroop(type);
    }
    const auto add_new = [&](int unit) {
        const UnitType& type = facts.unit_types.at(unit);
        counts.Add(type, type.charges);
        training_troop |= IsTroop(type);
    };
    for (const int unit : facts.unplaced) add_new(unit);
    for (const auto& [other_id, other] : facts.cities)
        for (const int unit : other.training) add_new(unit);

    const std::vector<Item> items = view.Production(id);
    const auto can_train = [&](const auto& is_wanted) {
        return std::any_of(items.begin(), items.end(), [&](const Item& item) { return item.kind == Item::UNIT && is_wanted(facts.unit_types.at(item.type)); });
    };
    const int defense = GetDefenseNeed(view);
    const int cities = CountCities(view);
    const int defenders_needed = std::min(cities + 1 + (defense >= 50 ? 2 : 0), 10);
    const bool low_housing = city.housing_room <= 1;
    const bool needs_scout = counts.scouts == 0 && [&] {
        const auto disk = board.GetDisk(city.plot, 6);
        return std::count_if(disk.begin(), disk.end(), [&](int plot) { return !FindTile(view, plot); }) >= 12;
    }();
    std::optional<Site> expansion;
    if (defense < 50 && counts.settlers == 0 && city.population >= 2 && can_train([](const UnitType& type) { return type.can_found; })) {
        const auto sites = RankSites(view, city.plot);
        if (!sites.empty()) expansion = sites.front();
    }
    int recruit = NONE;
    if (defense < 50 && troops >= 2 && !training_troop && !(cities <= 3 && expansion && expansion->score >= STRONG_SITE) && !facts.peers.empty())
        recruit = FindReinforcement(view, city.plot, items);
    int jobs = 0;
    if (can_train([](const UnitType& type) { return type.name == "UNIT_BUILDER"; }))
        for (const auto& [plot, score] : FindJobs(view, board)) jobs += score >= 35;
    const bool needs_builder = jobs >= counts.charges + 2 && counts.charges < cities * 3;

    const auto rank_unit = [&](const Item& item) -> std::optional<int> {
        const UnitType& type = facts.unit_types.at(item.type);
        if (recruit == item.type && !item.is_formation) return REINFORCEMENT;
        if (type.can_found) return expansion ? std::optional<int>(cities <= 3 ? 109 : 93) : std::nullopt;
        if (type.name == "UNIT_BUILDER") return needs_builder ? std::optional<int>(jobs >= 4 ? 90 : 81) : std::nullopt;
        if (type.can_trade) return counts.traders < facts.trade_capacity ? std::optional<int>(86) : std::nullopt;
        if (type.unit_class == UnitClass::RECON) return needs_scout ? std::optional<int>(102) : std::nullopt;
        if (!IsDefender(type)) return 8;
        const bool missing = counts.defenders < defenders_needed;
        const int urgency = defense >= 50 ? (missing ? 115 : 73) : counts.defenders == 0 ? 102 : missing ? 86 : 11;
        return urgency + std::max(type.melee, type.ranged) / 3 + (counts.ranged == 0 && type.unit_class == UnitClass::RANGED ? 7 : 0);
    };
    const Item* best = nullptr;
    std::pair<int, int> best_rank;
    for (const auto& item : items) {
        std::optional<int> base;
        switch (item.kind) {
        case Item::UNIT: base = rank_unit(item); break;
        case Item::BUILDING: base = RankBuilding(item.name, defense, low_housing); break;
        case Item::DISTRICT: base = RankDistrict(view, board, city, item.name, item.plot); break;
        case Item::REPAIR: base = 103; break;
        case Item::PROJECT: base = 28; break;
        case Item::WONDER: break;
        }
        if (!base) continue;
        const int remaining = std::max(item.cost - item.spent, 0);
        const std::pair<int, int> rank(*base - std::min(remaining / 1000, 25), -remaining);
        // The last of equals wins.
        if (best && rank < best_rank) continue;
        best = &item;
        best_rank = rank;
    }
    if (!best) return std::nullopt;
    Command command;
    command.kind = Command::BUILD;
    command.actor = id;
    command.target = static_cast<int>(best - items.data());
    return command;
}

std::optional<Command> OrderBuilder(const View& view) {
    const auto& facts = view.Known();
    const auto is_builder = [&](const Unit& unit) { return facts.unit_types.at(unit.type).name == "UNIT_BUILDER"; };
    std::vector<int> ready;
    for (const auto& [id, unit] : facts.units)
        if (is_builder(unit) && view.IsReadyToWork(id)) ready.push_back(id);
    if (ready.empty()) return std::nullopt;
    const Board board(facts);
    const auto safety = [&](int plot) {
        int nearest = 1000;
        for (const auto& [id, unit] : facts.foreign_units)
            if (unit.current && facts.hostile.count(unit.owner) && facts.unit_types.at(unit.type).Attacks())
                nearest = std::min(nearest, board.GetDistance(unit.plot, plot));
        return nearest;
    };
    const auto jobs = FindJobs(view, board);
    std::optional<Command> best;
    std::tuple<int, int, int> best_rank;
    const auto consider = [&](int score, const Command& command, bool wins_ties) {
        const std::tuple<int, int, int> rank(score, -command.actor, -command.plot);
        if (best && (wins_ties ? rank < best_rank : rank <= best_rank)) return;
        best = command;
        best_rank = rank;
    };

    for (const int id : ready) {
        const int here = facts.units.at(id).plot;
        for (const auto& command : view.Work(id)) {
            int score;
            if (command.kind == Command::REPAIR) {
                const auto job = jobs.find(here);
                score = job == jobs.end() ? 25 : job->second;
            } else {
                const Tile* tile = FindTile(view, command.plot);
                if (!tile || !facts.improvements.count(command.target)) continue;
                score = ScoreImprovement(view, *tile, command.target);
                for (const auto& [city_id, city] : facts.cities) {
                    if (!city.territory.count(command.plot)) continue;
                    score += RankWorkPlace(board, city, command.plot, *tile);
                    break;
                }
            }
            if (score > 0 && safety(here) > 1) consider(score + 12, command, true);
        }
    }

    for (const int id : ready) {
        const int here = facts.units.at(id).plot;
        std::vector<std::pair<int, int>> goals;
        for (const auto& [plot, job] : jobs) {
            const int goal = plot, distance = board.GetDistance(here, plot);
            if (distance == 0 || safety(plot) <= 2 || std::any_of(facts.units.begin(), facts.units.end(), [&](const auto& other) {
                    return other.first != id && other.second.plot == goal && is_builder(other.second);
                }))
                continue;
            const int score = job - 5 * std::min(distance, 100);
            if (score > 0) goals.emplace_back(-score, plot);
        }
        std::sort(goals.begin(), goals.end());
        for (std::size_t i = 0; i < goals.size() && i < 8; ++i) {
            const int score = -goals[i].first;
            if (best && score < std::get<0>(best_rank)) break;
            const auto route = view.Route(id, goals[i].second);
            if (route.empty()) continue;
            const Command command = MoveTo(id, route.front());
            if (safety(command.plot) > 2 && view.Allows(command))
                consider(score - 2 * static_cast<int>(std::min<std::size_t>(route.size(), 100)), command, false);
        }
    }
    return best;
}

} // namespace Policies::Heuristic
