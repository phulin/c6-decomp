#include <algorithm>
#include <limits>
#include <tuple>

#include "Strategy.hpp"

// Judging danger, escorting settlers and choosing single attacks.
namespace Policies::Heuristic {
namespace {

struct Force {
    int plot = NONE, power = 0, reach = 0;
    Domain domain = Domain::LAND;
};

std::optional<Force> MakeForce(const UnitType& type, int plot, int health, bool embarked) {
    if (health <= 0 || type.melee <= 0 || type.IsNoncombat()) return std::nullopt;
    const bool recon = type.unit_class == UnitClass::RECON;
    Force force;
    force.plot = plot;
    force.power = std::min(std::max({type.melee, type.ranged, type.bombard}), 200) * (50 + std::min(health, 100) / 2) / 100;
    if (recon || (embarked && !type.fights_embarked)) force.power /= 3;
    force.reach = recon ? 1 : std::max(type.range + 1, std::clamp(type.movement, 1, 4));
    force.domain = embarked ? Domain::SEA : type.domain;
    return force;
}

struct Contact {
    Force force;
    int owner;
    bool hostile, current;
};

struct Risk {
    bool occupied = false;
    int current = 0, ambient = 0, fog = 0;
};

class Military {
public:
    explicit Military(const View& view) : view(view), facts(view.Known()), board(facts) {
        for (const auto& [id, unit] : facts.units)
            if (const auto force = MakeForce(facts.unit_types.at(unit.type), unit.plot, unit.health, unit.embarked)) forces[id] = *force;
        for (const auto& [id, unit] : facts.foreign_units)
            if (const auto force = MakeForce(facts.unit_types.at(unit.type), unit.plot, unit.health, unit.embarked))
                contacts.push_back({*force, unit.owner, facts.hostile.count(unit.owner) > 0, unit.current});
        for (const auto& [id, peer] : facts.peers) wartime |= peer.at_war && peer.alive && peer.kind != PeerKind::OTHER;
    }

    int GetDistance(int from, int to) const { return board.GetDistance(from, to); }

    int GetDistanceToCity(int plot) const {
        int best = std::numeric_limits<int>::max();
        for (const auto& [id, city] : facts.cities) best = std::min(best, GetDistance(plot, city.plot));
        return best;
    }

    int GetFriendlyPower(int plot, int radius, int except = NONE) const {
        int sum = 0;
        for (const auto& [id, force] : forces) {
            const int distance = GetDistance(plot, force.plot);
            if (id != except && distance <= radius && force.domain == Domain::LAND) sum += force.power * (4 - std::min(distance, 3)) / 4;
        }
        return sum;
    }

    // The strongest rival's land army, as far as it is known and near.
    int GetRivalPower() const {
        std::map<int, int> powers;
        for (const auto& contact : contacts) {
            const auto rival = facts.peers.find(contact.owner);
            if (rival == facts.peers.end() || !rival->second.alive || rival->second.kind != PeerKind::MAJOR ||
                contact.force.domain != Domain::LAND || (!contact.hostile && rival->second.partner))
                continue;
            int power = contact.force.power;
            if (!contact.hostile && GetDistanceToCity(contact.force.plot) > 6) power /= 3;
            powers[contact.owner] += contact.current ? power : power / 3;
        }
        int best = 0;
        for (const auto& [owner, power] : powers) best = std::max(best, power);
        return best;
    }

    int GetHomePressure(int center) const {
        int sum = 0;
        for (const auto& contact : contacts) {
            if (!contact.hostile) continue;
            const int distance = GetDistance(center, contact.force.plot);
            const int power = contact.force.power;
            int pressure = distance <= 2 ? 2 * power : distance <= 4 ? power : distance == 5 ? power / 2 : 0;
            if (contact.force.domain != Domain::LAND) pressure /= 3;
            sum += contact.current ? pressure : pressure / 3;
        }
        for (const int camp : facts.camps) {
            const int distance = GetDistance(center, camp);
            sum += distance <= 3 ? 28 : distance <= 5 ? 16 : 0;
        }
        return sum;
    }

    Risk GetRisk(int plot) const {
        const Tile* tile = FindTile(view, plot);
        const bool home = tile && tile->owner == facts.player;
        const bool water = tile && tile->IsWater();
        Risk risk;
        risk.occupied = std::find(facts.camps.begin(), facts.camps.end(), plot) != facts.camps.end();
        if ((tile && facts.hostile.count(tile->owner)) || (wartime && !home && GetDistanceToCity(plot) > 2)) risk.ambient = 22;
        for (const auto& contact : contacts) {
            if (!contact.hostile) continue;
            const auto& force = contact.force;
            const int distance = GetDistance(plot, force.plot);
            if (distance == 0 && contact.current) risk.occupied = true;
            if (distance > force.reach) continue;
            const bool out_of_element = force.domain == (water ? Domain::LAND : Domain::SEA);
            const int power = out_of_element ? force.power / 3 : force.power;
            if (contact.current) risk.current += distance <= 1 ? power + 10 : power * 3 / 4;
            else risk.ambient += power / (distance <= 1 ? 2 : 4);
        }
        int camp = 1000, city = 1000;
        for (const int place : facts.camps) camp = std::min(camp, GetDistance(place, plot));
        for (const auto& [id, foreign] : facts.foreign_cities)
            if (facts.hostile.count(foreign.owner)) city = std::min(city, GetDistance(foreign.plot, plot));
        risk.ambient += camp <= 1 ? 28 : camp == 2 ? 18 : camp == 3 ? 8 : 0;
        risk.ambient += city <= 2 ? 23 : city == 3 ? 10 : 0;
        if (!(tile && tile->visible) && !home) risk.fog = (tile ? 13 : 21) + (GetDistanceToCity(plot) > 3 ? 5 : 0);
        return risk;
    }

    // The soldier leading this settler's formation.
    const Force* FindEscort(int settler) const {
        const int leader = facts.units.at(settler).leader;
        const auto found = forces.find(leader);
        return leader == NONE || found == forces.end() ? nullptr : &found->second;
    }

    bool IsProtectedStep(int settler, int plot) const {
        const auto unit = facts.units.find(settler);
        if (unit == facts.units.end() || !view.Allows(MoveTo(settler, plot))) return false;
        const Risk risk = GetRisk(plot);
        if (risk.occupied) return false;
        const Force* escort = FindEscort(settler);
        if (escort && escort->plot == unit->second.plot)
            return risk.current <= escort->power + 12 && risk.current + risk.ambient <= escort->power + 27;
        // A soldier already there gives cover.
        const int cover = GetFriendlyPower(plot, 0, settler);
        return risk.current <= cover && risk.current + risk.ambient + risk.fog <= 18 + cover;
    }

    const View& view;
    const Facts& facts;
    Board board;
    std::map<int, Force> forces;
    std::vector<Contact> contacts;
    bool wartime = false;
};

// How good an attack on a unit is, if it is worth it at all.
std::optional<int> ScoreAttack(const Military& military, int attacker, const Command& command, bool reserved) {
    const auto& facts = military.facts;
    const auto target = military.view.AttackTarget(attacker, command.mode, command.plot);
    if (!target || target->is_city) return std::nullopt;
    const auto found = facts.foreign_units.find(target->id);
    if (found == facts.foreign_units.end() || !found->second.current) return std::nullopt;
    const ForeignUnit& defender = found->second;
    const Unit& unit = facts.units.at(attacker);
    const bool defending = military.GetDistanceToCity(defender.plot) <= 3;
    if (reserved && !defending) return std::nullopt;
    const UnitType& attack = facts.unit_types.at(unit.type);
    const UnitType& defense = facts.unit_types.at(defender.type);
    const bool melee = command.mode == Mode::MELEE;
    if (melee && defense.unit_class == UnitClass::CIVILIAN) return 108;
    const auto wound = [](int health) { return (100 - std::clamp(health, 0, 100)) / 10; };
    const int strength = std::clamp(melee ? attack.melee : command.mode == Mode::RANGED ? attack.ranged : attack.bombard, 0, 200) -
                         wound(unit.health) - (melee && military.view.HasRiver(unit.plot, defender.plot) ? 5 : 0);
    int terrain = 0;
    if (const Tile* tile = FindTile(military.view, defender.plot))
        terrain = 3 * (tile->hills + (tile->feature == Feature::WOODS || tile->feature == Feature::RAINFOREST));
    const int advantage = strength - (std::clamp(defense.melee, 0, 200) - wound(defender.health) + terrain);
    const int damage = std::min(CombatDamage(advantage, 30), defender.health);
    const int retaliation = melee ? CombatDamage(-advantage, 30) : 0;
    const bool kills = damage >= defender.health;
    if (unit.health <= retaliation + 12 || (!kills && damage < retaliation + (defending ? -2 : 8))) return std::nullopt;
    return 44 + std::clamp(damage - retaliation, -10, 50) / 2 + 30 * kills + 108 * defending;
}

} // namespace

int GetDefenseNeed(const View& view) {
    const Military military(view);
    int army = 0;
    for (const auto& [id, force] : military.forces)
        if (force.domain == Domain::LAND) army += force.power;
    const int reserve = 14 + 6 * std::min(CountCities(view), 8) + (military.wartime ? 25 : 0);
    int local = 0;
    for (const auto& [id, city] : view.Known().cities)
        local = std::max(local, military.GetHomePressure(city.plot) - military.GetFriendlyPower(city.plot, 3));
    return std::clamp(std::max(reserve - army, 0) + std::max(military.GetRivalPower() - army, 0) / 2 + local, 0, 100);
}

bool NeedsEscort(const View& view, const std::vector<int>& route) {
    const Military military(view);
    int uncovered = 0;
    return std::any_of(route.begin(), route.end(), [&](int plot) {
        const Risk risk = military.GetRisk(plot);
        const int cover = military.GetFriendlyPower(plot, 2);
        uncovered += risk.fog > 0 && cover < 12;
        return risk.occupied || risk.current > 0 || risk.ambient + risk.fog - cover >= 22 || uncovered >= 2;
    });
}

bool IsEscort(const View& view, int unit) {
    const auto found = view.Known().units.find(unit);
    return found != view.Known().units.end() && found->second.leader != NONE;
}

bool IsProtectedStep(const View& view, int settler, int plot) { return Military(view).IsProtectedStep(settler, plot); }

std::optional<Command> OrderEscort(const View& view, int settler, int next, const std::function<bool(int)>& is_available) {
    const auto& facts = view.Known();
    const Unit& civilian = facts.units.at(settler);
    const Military military(view);
    if (military.FindEscort(settler)) return std::nullopt;
    // By distance, then strength.
    std::vector<std::tuple<int, int, int>> candidates;
    for (const auto& [id, force] : military.forces) {
        const int distance = military.GetDistance(civilian.plot, force.plot);
        if (distance > 5 || force.power < 12 || !is_available(id) || IsEscort(view, id) || !view.CanEscort(id, settler)) continue;
        if (distance > 0) {
            // Do not take a soldier that a city needs.
            const int soldier = id, place = force.plot;
            if (!facts.units.at(id).can_move || std::any_of(facts.cities.begin(), facts.cities.end(), [&](const auto& entry) {
                    const int city = entry.second.plot;
                    return military.GetDistance(city, place) <= 2 && military.GetDistance(city, civilian.plot) > 2 &&
                           military.GetHomePressure(city) > military.GetFriendlyPower(city, 2, soldier) + 15;
                }))
                continue;
        }
        candidates.emplace_back(distance, -force.power, id);
    }
    std::sort(candidates.begin(), candidates.end());
    for (const auto& [distance, power, id] : candidates) {
        const Force& force = military.forces.at(id);
        if (distance == 0) {
            Command command;
            command.kind = Command::ESCORT;
            command.actor = id;
            command.target = settler;
            if (view.Allows(command)) return command;
            continue;
        }
        if (force.plot == next && military.IsProtectedStep(settler, next)) continue;
        const auto route = view.Route(id, civilian.plot);
        if (route.empty()) continue;
        const Risk risk = military.GetRisk(route.front());
        const Command command = MoveTo(id, route.front());
        if (!risk.occupied && risk.current <= force.power + 10 && view.Allows(command)) return command;
    }
    return std::nullopt;
}

bool IsSafeScoutStep(const View& view, int scout, int plot) {
    if (!view.Allows(MoveTo(scout, plot))) return false;
    const Military military(view);
    const Risk risk = military.GetRisk(plot);
    return !risk.occupied && risk.current + risk.ambient <= 21 + military.GetFriendlyPower(plot, 2, scout);
}

std::optional<Command> OrderTactics(const View& view, const std::vector<int>& campaign, const Accept& accept) {
    const Military military(view);
    const auto& facts = view.Known();
    std::optional<Command> best;
    int best_score = 0;
    const auto consider = [&](int score, const Command& command) {
        if ((best && score <= best_score) || !accept(command) || !view.Allows(command)) return;
        best = command;
        best_score = score;
    };

    for (const auto& strike : view.CityStrikes()) {
        const ForeignUnit* defender = nullptr;
        int strength = 0;
        for (const auto& [id, unit] : facts.foreign_units) {
            const auto& type = facts.unit_types.at(unit.type);
            if (!unit.current || unit.plot != strike.plot || !facts.hostile.count(unit.owner) || type.melee <= 0 || type.IsNoncombat() ||
                (type.domain == Domain::AIR && !unit.patrolling) || (defender && type.melee <= strength))
                continue;
            defender = &unit;
            strength = type.melee;
        }
        if (defender) consider(172 + (100 - std::clamp(defender->health, 0, 100)) / 4, strike);
    }

    // The own city in most trouble.
    int home = NONE, urgency = 0;
    for (const auto& [id, city] : facts.cities) {
        const int need = military.GetHomePressure(city.plot) - military.GetFriendlyPower(city.plot, 2);
        if (need >= 20 && (home == NONE || need > urgency || (need == urgency && city.plot < home))) {
            home = city.plot;
            urgency = need;
        }
    }

    for (const auto& [id, force] : military.forces) {
        const Unit& unit = facts.units.at(id);
        const bool reserved = std::find(campaign.begin(), campaign.end(), id) != campaign.end();
        for (const auto& command : view.Promotions(id)) consider(62 + (100 - std::clamp(unit.health, 0, 100)) / 2, command);
        if (unit.can_attack) {
            for (const auto& command : view.Captures(id)) {
                const auto target = facts.foreign_units.find(command.target);
                if (reserved && (target == facts.foreign_units.end() || !target->second.current || military.GetDistanceToCity(target->second.plot) > 3))
                    continue;
                consider(110, command);
            }
            for (const auto& command : view.Attacks(id))
                if (const auto score = ScoreAttack(military, id, command, reserved)) consider(*score, command);
        }
        if (IsEscort(view, id) || force.domain != Domain::LAND) continue;
        if (!reserved && unit.health <= 74 && military.GetRisk(unit.plot).current == 0) {
            Command command;
            command.kind = Command::HEAL;
            command.actor = id;
            consider(45 + (74 - std::max(unit.health, 0)) / 2, command);
        }
        if (home == NONE || force.power < 12 || !unit.can_move) continue;
        const int distance = military.GetDistance(unit.plot, home);
        if (distance <= 1 || distance > 7) continue;
        // One step closer to it.
        std::optional<std::tuple<int, int, int>> step;
        for (const int plot : view.Steps(id)) {
            const Tile* tile = FindTile(view, plot);
            const Risk risk = military.GetRisk(plot);
            const int left = military.GetDistance(plot, home);
            if (!tile || !tile->visible || risk.occupied || risk.current > force.power + 10 || left >= distance) continue;
            const std::tuple<int, int, int> rank(left, risk.current, plot);
            if (!step || rank < *step) step = rank;
        }
        if (step) consider(136, MoveTo(id, std::get<2>(*step)));
    }
    return best;
}

} // namespace Policies::Heuristic
