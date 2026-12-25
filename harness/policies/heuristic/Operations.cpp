#include <algorithm>
#include <limits>
#include <queue>
#include <tuple>

#include "Strategy.hpp"

// Carrying out a campaign: gather, declare war, wear the city down and take it.
namespace Policies::Heuristic {
namespace {

constexpr int HEALTHY = 65;
constexpr int MARGIN = 12;
constexpr int MAX_RALLY_DISTANCE = 6;
constexpr std::size_t ROUTE_GOALS = 10;

int GetInjury(int health) { return (100 - std::clamp(health, 0, 100)) / 10; }

int GetTerrainDefense(const View& view, int plot) {
    const Tile* tile = FindTile(view, plot);
    return tile ? 3 * (tile->hills + (tile->feature == Feature::WOODS || tile->feature == Feature::RAINFOREST)) : 0;
}

bool IsWalkable(const Tile& tile) { return !tile.IsWater() && tile.terrain != Terrain::MOUNTAIN; }

struct Soldier {
    int id;
    const Unit* unit;
    const UnitType* type;
    // Can take a city. `fire` is how it shoots, if it does.
    bool melee;
    std::optional<Mode> fire;

    int GetRange() const { return fire ? std::max(type->range, 1) : 1; }
    int GetStrength(Mode mode) const {
        const int base = mode == Mode::MELEE ? type->melee : mode == Mode::RANGED ? type->ranged : type->bombard;
        return std::clamp(base, 0, 200) - GetInjury(unit->health);
    }
};

class Expedition {
public:
    Expedition(const View& view, const Campaign& campaign, const Accept& accept)
        : m_view(view), m_facts(view.Known()), m_campaign(campaign), m_board(m_facts), m_accept(accept) {
        const auto found = m_facts.foreign_cities.find(campaign.city);
        if ((m_facts.hostile.count(campaign.owner) > 0) != campaign.at_war || found == m_facts.foreign_cities.end()) return;
        m_city = &found->second;
        if (m_city->owner != campaign.owner || m_city->plot != campaign.plot || m_city->health < 0) return;
        std::vector<int> ids = campaign.troops;
        std::sort(ids.begin(), ids.end());
        for (const int id : ids) AddSoldier(id);
        m_is_ready = std::any_of(m_troops.begin(), m_troops.end(), [](const Soldier& soldier) { return soldier.melee; });
        if (!m_is_ready) return;

        // The city is about as strong as the best unit its owner has.
        int base = 0;
        for (const auto& [id, unit] : m_facts.foreign_units) {
            const UnitType& type = m_facts.unit_types.at(unit.type);
            if (unit.owner == m_city->owner && !unit.embarked && type.domain != Domain::AIR && type.unit_class != UnitClass::CIVILIAN &&
                type.unit_class != UnitClass::RELIGIOUS)
                base = std::max(base, type.melee - (unit.plot == m_city->plot ? GetInjury(unit.health) : 10));
            if (unit.current && unit.health > 0 && m_facts.hostile.count(unit.owner)) m_enemies.push_back({id, &unit, &type});
        }
        m_city_strength = std::clamp(base, 10, 200) + GetTerrainDefense(view, m_city->plot) + m_city->capital * 3 + (m_city->walls > 0) * 7 -
                          (200 - std::clamp(m_city->health, 0, 200)) / 20;
        FindApproaches();
        if (!campaign.at_war) FindRally();
    }

    std::optional<Command> Order() const {
        if (!m_is_ready) return std::nullopt;
        if (!m_campaign.at_war) {
            for (const auto& war : m_view.WarDeclarations(m_campaign.owner)) {
                if (!m_view.Allows(war)) continue;
                return IsAssembled() && IsAllowed(war) ? war : Advance();
            }
            return std::nullopt;
        }
        for (const auto step : {&Expedition::FinishCity, &Expedition::Attack, &Expedition::Recover, &Expedition::Advance})
            if (const auto order = (this->*step)()) return order;
        return std::nullopt;
    }

private:
    struct Enemy {
        int id;
        const ForeignUnit* unit;
        const UnitType* type;
    };

    void AddSoldier(int id) {
        const auto found = m_facts.units.find(id);
        if (found == m_facts.units.end() || (!m_troops.empty() && m_troops.back().id == id)) return;
        const Unit& unit = found->second;
        const UnitType& type = m_facts.unit_types.at(unit.type);
        if (unit.health <= 0 || unit.embarked || type.domain != Domain::LAND || !type.land_combat || type.unit_class == UnitClass::RECON ||
            IsEscort(m_view, id))
            return;
        Soldier soldier{id, &unit, &type, type.attacks_melee && type.melee > 0 && type.can_capture, std::nullopt};
        if (type.attacks_bombard && type.bombard > 0) soldier.fire = Mode::BOMBARD;
        else if (type.attacks_ranged && type.ranged > 0) soldier.fire = Mode::RANGED;
        if (soldier.melee || soldier.fire) m_troops.push_back(soldier);
    }

    // Steps over land to the city from everywhere near it.
    void FindApproaches() {
        std::queue<int> pending;
        pending.push(m_city->plot);
        m_approaches[m_city->plot] = 0;
        int near[6];
        for (; !pending.empty(); pending.pop()) {
            const int plot = pending.front(), depth = m_approaches[plot];
            if (depth >= MAX_RALLY_DISTANCE) continue;
            const int count = m_board.GetNeighbors(plot, near);
            for (int i = 0; i < count; ++i) {
                const Tile* tile = FindTile(m_view, near[i]);
                if (!tile || !IsWalkable(*tile) || (tile->city != NONE && tile->owner != m_facts.player)) continue;
                if (m_approaches.emplace(near[i], depth + 1).second) pending.push(near[i]);
            }
        }
        m_approaches.erase(m_city->plot);
    }

    bool IsRallyTile(int plot) const {
        const Tile* tile = FindTile(m_view, plot);
        return tile && (tile->owner == NONE || tile->owner == m_facts.player);
    }

    void FindRally() {
        std::optional<std::tuple<int, long long, int>> best;
        for (const auto& [plot, depth] : m_approaches) {
            if (!IsRallyTile(plot)) continue;
            long long travel = 0;
            for (const auto& soldier : m_troops)
                if (soldier.unit->health >= HEALTHY) travel += m_board.GetDistance(soldier.unit->plot, plot);
            const std::tuple<int, long long, int> rank(depth, travel, plot);
            if (!best || rank < *best) best = rank;
        }
        if (!best) return;
        m_rally = std::get<2>(*best);
        m_rally_depth = std::clamp(std::get<0>(*best) + 2, 4, MAX_RALLY_DISTANCE);
    }

    bool IsStaged(int plot) const {
        const auto steps = m_approaches.find(plot);
        return m_rally != NONE && IsRallyTile(plot) && steps != m_approaches.end() && steps->second <= m_rally_depth &&
               m_board.GetDistance(plot, m_rally) <= 3;
    }

    bool IsAssembled() const {
        if (m_rally == NONE || !m_city->current) return false;
        std::vector<const Soldier*> staged;
        for (const auto& soldier : m_troops)
            if (soldier.unit->health >= HEALTHY && IsStaged(soldier.unit->plot)) staged.push_back(&soldier);
        if (staged.size() < 3) return false;
        const bool together = std::any_of(staged.begin(), staged.end(), [&](const Soldier* lead) {
            return lead->melee && std::count_if(staged.begin(), staged.end(), [&](const Soldier* peer) {
                                      return m_board.GetDistance(lead->unit->plot, peer->unit->plot) <= 3;
                                  }) >= 3;
        });
        return together && (m_city->walls == 0 ||
                            std::any_of(staged.begin(), staged.end(), [](const Soldier* soldier) { return soldier->fire == Mode::BOMBARD; }));
    }

    bool IsAllowed(const Command& command) const { return m_accept(command) && m_view.Allows(command); }

    static Command Strike(int unit, Mode mode, int plot) {
        Command command;
        command.kind = Command::ATTACK;
        command.actor = unit;
        command.mode = mode;
        command.plot = plot;
        return command;
    }

    bool WouldHitCity(int unit, Mode mode) const {
        const auto target = m_view.AttackTarget(unit, mode, m_city->plot);
        return target && target->is_city;
    }

    // Takes a city without walls that one or two blows can finish.
    std::optional<Command> FinishCity() const {
        if (!m_city->current || m_city->walls != 0) return std::nullopt;
        struct Blow {
            int damage, remaining;
            bool can_prepare;
            Command command;
        };
        std::vector<Blow> blows;
        const auto in_city = [&](const Enemy& enemy) { return enemy.unit->owner == m_city->owner && enemy.unit->plot == m_city->plot; };
        for (const auto& soldier : m_troops) {
            if (!soldier.melee || !soldier.unit->can_attack || !soldier.unit->can_move || m_board.GetDistance(soldier.unit->plot, m_city->plot) != 1) continue;
            // Allow for bonuses the player cannot see, and for bad luck.
            const int advantage = GetCityAdvantage(soldier) - 5;
            const int remaining = soldier.unit->health - CombatDamage(-advantage, 35);
            if (remaining < MARGIN || GetDanger(soldier, m_city->plot, in_city) >= remaining) continue;
            const Command command = Strike(soldier.id, Mode::MELEE, m_city->plot);
            if (m_accept(command) && WouldHitCity(soldier.id, Mode::MELEE))
                blows.push_back({CombatDamage(advantage, 24), remaining, GetDanger(soldier, soldier.unit->plot, in_city) + MARGIN < remaining, command});
        }
        std::stable_sort(blows.begin(), blows.end(), [](const Blow& a, const Blow& b) {
            return std::make_pair(a.remaining, a.damage) > std::make_pair(b.remaining, b.damage);
        });
        for (const auto& blow : blows)
            if (blow.damage >= m_city->health) return blow.command;
        // One soldier can weaken the city for the next.
        const auto first = std::find_if(blows.begin(), blows.end(), [&](const Blow& blow) {
            return blow.can_prepare && std::any_of(blows.begin(), blows.end(), [&](const Blow& other) {
                       return &other != &blow && blow.damage + other.damage >= m_city->health;
                   });
        });
        if (first == blows.end()) return std::nullopt;
        for (const auto& soldier : m_troops) {
            if (!soldier.unit->can_attack || !soldier.unit->can_move || !soldier.fire ||
                m_board.GetDistance(soldier.unit->plot, m_city->plot) > soldier.GetRange() || !ScoreCityAttack(soldier, *soldier.fire))
                continue;
            const Command command = Strike(soldier.id, *soldier.fire, m_city->plot);
            if (m_accept(command) && WouldHitCity(soldier.id, *soldier.fire)) return command;
        }
        return first->command;
    }

    int GetCityAdvantage(const Soldier& soldier) const {
        return soldier.GetStrength(Mode::MELEE) + m_view.CityAttackBonus(soldier.id) - m_city_strength -
               5 * m_view.HasRiver(soldier.unit->plot, m_city->plot);
    }

    std::optional<Command> Attack() const {
        std::optional<Command> best;
        int best_score = 0;
        for (const auto& soldier : m_troops) {
            if (!soldier.unit->can_attack || !soldier.unit->can_move) continue;
            std::vector<Mode> modes;
            if (soldier.fire) modes.push_back(*soldier.fire);
            if (soldier.melee) modes.push_back(Mode::MELEE);
            for (const Mode mode : modes) {
                const int reach = mode == Mode::MELEE ? 1 : soldier.GetRange();
                std::vector<int> places{m_city->plot};
                for (const auto& enemy : m_enemies) places.push_back(enemy.unit->plot);
                std::set<int> visited;
                for (const int plot : places) {
                    if (m_board.GetDistance(soldier.unit->plot, plot) > reach || m_board.GetDistance(plot, m_city->plot) > MAX_RALLY_DISTANCE ||
                        !visited.insert(plot).second)
                        continue;
                    const auto target = m_view.AttackTarget(soldier.id, mode, plot);
                    if (!target) continue;
                    std::optional<int> score;
                    if (target->is_city) {
                        if (plot == m_city->plot && m_city->current) score = ScoreCityAttack(soldier, mode);
                    } else {
                        const auto enemy = std::find_if(m_enemies.begin(), m_enemies.end(), [&](const Enemy& other) { return other.id == target->id; });
                        if (enemy != m_enemies.end() && enemy->type->unit_class != UnitClass::CIVILIAN && enemy->type->unit_class != UnitClass::RELIGIOUS)
                            score = ScoreFieldAttack(soldier, mode, *enemy);
                    }
                    if (!score || (best && *score <= best_score)) continue;
                    const Command command = Strike(soldier.id, mode, plot);
                    if (!m_accept(command)) continue;
                    best = command;
                    best_score = *score;
                }
            }
        }
        return best;
    }

    std::optional<int> ScoreCityAttack(const Soldier& soldier, Mode mode) const {
        const int health = soldier.unit->health;
        if (mode != Mode::MELEE) {
            if ((m_city->health <= 1 && m_city->walls == 0) || GetDanger(soldier, soldier.unit->plot) + MARGIN >= health) return std::nullopt;
            const int defense = m_city_strength + 17 * (mode == Mode::RANGED);
            const int attack = soldier.GetStrength(mode) + m_view.CityAttackBonus(soldier.id);
            return 62 + std::min(CombatDamage(attack - defense, 30), 40);
        }
        const int advantage = GetCityAdvantage(soldier);
        const int retaliation = CombatDamage(5 - advantage, 35);
        const int remaining = health - retaliation;
        const int damage = CombatDamage(advantage, 30);
        // Keep the last healthy soldier back while others can shoot.
        bool reserve = false, fire = false;
        for (const auto& peer : m_troops) {
            if (peer.id == soldier.id || peer.unit->health < HEALTHY || m_board.GetDistance(peer.unit->plot, m_city->plot) > 3) continue;
            reserve |= peer.melee;
            fire |= peer.fire.has_value();
        }
        if (m_city->walls > 0 || remaining < 30 || GetDanger(soldier, soldier.unit->plot) + MARGIN >= remaining ||
            (!reserve && (fire || remaining < HEALTHY)) || damage < retaliation * 3 / 4)
            return std::nullopt;
        return 37 + std::min(damage, 45);
    }

    std::optional<int> ScoreFieldAttack(const Soldier& soldier, Mode mode, const Enemy& enemy) const {
        const bool melee = mode == Mode::MELEE;
        const int strength = soldier.GetStrength(mode) - 5 * (melee && m_view.HasRiver(soldier.unit->plot, enemy.unit->plot)) - 17 * (mode == Mode::BOMBARD);
        const int defense = std::clamp(enemy.type->melee, 0, 200) - GetInjury(enemy.unit->health) + GetTerrainDefense(m_view, enemy.unit->plot) + 6;
        const int retaliation = melee && !enemy.unit->embarked ? CombatDamage(defense - strength, 35) : 0;
        const int damage = CombatDamage(strength - defense, 30);
        const bool kills = CombatDamage(strength - defense, 24) >= enemy.unit->health;
        const int position = melee && kills ? enemy.unit->plot : soldier.unit->plot;
        const int danger = GetDanger(soldier, position, [&](const Enemy& other) { return kills && other.id == enemy.id; });
        if ((melee && !kills && damage < retaliation) || danger + retaliation + MARGIN >= soldier.unit->health) return std::nullopt;
        return 55 + std::min(damage, 45) + 35 * kills + 18 * (m_board.GetDistance(enemy.unit->plot, m_city->plot) <= 2);
    }

    int GetDanger(const Soldier& soldier, int plot) const {
        return GetDanger(soldier, plot, [](const Enemy&) { return false; });
    }

    // Damage from the two worst blows the soldier could take here.
    template<class Ignore>
    int GetDanger(const Soldier& soldier, int plot, const Ignore& ignore) const {
        const int defense = soldier.GetStrength(Mode::MELEE) + GetTerrainDefense(m_view, plot);
        int worst = 0, second = 0;
        const auto add = [&](int damage) {
            if (damage >= worst) second = worst, worst = damage;
            else second = std::max(second, damage);
        };
        for (const auto& enemy : m_enemies) {
            if (ignore(enemy) || enemy.unit->embarked || enemy.type->domain != Domain::LAND) continue;
            const int distance = m_board.GetDistance(enemy.unit->plot, plot);
            int strength = 0;
            if (distance <= std::clamp(enemy.type->movement, 1, 5)) strength = std::max(strength, enemy.type->melee);
            if (distance <= enemy.type->range + 1) strength = std::max(strength, enemy.type->ranged);
            if (distance <= enemy.type->range) strength = std::max(strength, enemy.type->bombard - 17);
            if (strength > 0) add(CombatDamage(std::min(strength, 200) + 4 - GetInjury(enemy.unit->health) - defense, 35));
        }
        if (m_campaign.at_war && m_city->walls > 0 && m_board.GetDistance(m_city->plot, plot) <= 2) add(CombatDamage(m_city_strength + 4 - defense, 35));
        return worst + second;
    }

    std::optional<Command> Recover() const {
        for (const auto& soldier : m_troops) {
            if (!soldier.unit->can_move) continue;
            const int danger = GetDanger(soldier, soldier.unit->plot);
            if (soldier.unit->health >= HEALTHY && danger + MARGIN < soldier.unit->health) continue;
            if (danger == 0) {
                Command command;
                command.kind = Command::HEAL;
                command.actor = soldier.id;
                if (IsAllowed(command)) return command;
                continue;
            }
            std::optional<std::tuple<int, int, int>> best;
            for (const int plot : m_view.Steps(soldier.id)) {
                if (!CanStep(soldier, plot)) continue;
                const int threat = GetDanger(soldier, plot);
                const std::tuple<int, int, int> rank(threat, -m_board.GetDistance(plot, m_city->plot), plot);
                if (threat < danger && (!best || rank < *best)) best = rank;
            }
            if (best) return MoveTo(soldier.id, std::get<2>(*best));
        }
        return std::nullopt;
    }

    std::optional<Command> Advance() const {
        // Those who must stand next to the city choose first.
        std::vector<const Soldier*> movers;
        for (const auto& soldier : m_troops) movers.push_back(&soldier);
        const auto rank = [&](const Soldier* soldier) {
            return std::make_tuple(!soldier->melee, m_board.GetDistance(soldier->unit->plot, m_city->plot), -soldier->unit->health, soldier->id);
        };
        std::sort(movers.begin(), movers.end(), [&](const Soldier* a, const Soldier* b) { return rank(a) < rank(b); });
        for (const auto* soldier : movers) {
            if (soldier->unit->health < HEALTHY || !soldier->unit->can_move) continue;
            if (const auto order = Approach(*soldier)) return order;
        }
        return std::nullopt;
    }

    std::optional<Command> Approach(const Soldier& soldier) const {
        const int here = soldier.unit->plot, health = soldier.unit->health;
        const auto is_good_lane = [&](int plot) {
            const int distance = m_board.GetDistance(plot, m_city->plot);
            return soldier.melee ? distance == 1 : distance > 0 && distance <= soldier.GetRange() && HasClearShot(plot);
        };
        if (m_campaign.at_war) {
            if (is_good_lane(here) && GetDanger(soldier, here) + MARGIN < health) return std::nullopt;
        } else if (IsStaged(here) && m_board.GetDistance(here, m_rally) <= (soldier.melee ? 1 : 2)) {
            return std::nullopt;
        }

        const bool can_attack = m_campaign.at_war && m_city->current && soldier.melee && soldier.unit->can_attack;
        std::vector<std::tuple<int, bool, int, int, int, int>> goals;
        for (const auto& [plot, depth] : m_approaches) {
            if (plot == here || IsOccupied(soldier, plot)) continue;
            const int threat = GetDanger(soldier, plot);
            if (threat + MARGIN >= health) continue;
            int value;
            if (m_campaign.at_war) {
                if (!is_good_lane(plot)) continue;
                value = soldier.melee ? m_view.HasRiver(plot, m_city->plot) : std::max(soldier.GetRange() - m_board.GetDistance(plot, m_city->plot), 0);
            } else {
                if (!IsStaged(plot)) continue;
                value = m_board.GetDistance(plot, m_rally);
            }
            const int distance = m_board.GetDistance(here, plot);
            const bool attacks_now = can_attack && distance == 1 && m_view.HasMovesAfter(soldier.id, plot);
            goals.emplace_back(value, !attacks_now, threat, distance, depth, plot);
        }
        std::sort(goals.begin(), goals.end());
        for (std::size_t i = 0; i < goals.size() && i < ROUTE_GOALS; ++i) {
            int plot = std::get<5>(goals[i]);
            if (std::get<1>(goals[i])) {
                const auto route = m_view.Route(soldier.id, plot);
                if (route.empty()) continue;
                plot = route.front();
            }
            const int threat = GetDanger(soldier, plot);
            const bool covered = std::any_of(m_troops.begin(), m_troops.end(), [&](const Soldier& peer) {
                return peer.id != soldier.id && peer.unit->health >= HEALTHY && m_board.GetDistance(peer.unit->plot, plot) <= 2;
            });
            if (threat + MARGIN < health && (threat == 0 || covered) && CanStep(soldier, plot)) return MoveTo(soldier.id, plot);
        }
        return std::nullopt;
    }

    bool HasClearShot(int plot) const {
        const Tile* tile = FindTile(m_view, plot);
        if (m_board.GetDistance(plot, m_city->plot) != 2 || (tile && tile->hills)) return true;
        int near[6];
        const int count = m_board.GetNeighbors(plot, near);
        return std::any_of(near, near + count, [&](int via) {
            const Tile* between = FindTile(m_view, via);
            return m_board.GetDistance(via, m_city->plot) == 1 && between && between->terrain != Terrain::MOUNTAIN && !between->hills &&
                   between->feature != Feature::WOODS && between->feature != Feature::RAINFOREST;
        });
    }

    bool IsOccupied(const Soldier& soldier, int plot) const {
        return std::any_of(m_facts.units.begin(), m_facts.units.end(), [&](const auto& other) {
                   return other.first != soldier.id && other.second.plot == plot && m_facts.unit_types.at(other.second.type).land_combat;
               }) ||
               std::any_of(m_facts.foreign_units.begin(), m_facts.foreign_units.end(), [&](const auto& other) {
                   return other.second.current && other.second.plot == plot;
               });
    }

    bool CanStep(const Soldier& soldier, int plot) const {
        const Tile* tile = FindTile(m_view, plot);
        return tile && tile->visible && IsWalkable(*tile) && (tile->city == NONE || tile->owner == m_facts.player) &&
               (m_campaign.at_war || tile->owner != m_campaign.owner) && !IsOccupied(soldier, plot) && IsAllowed(MoveTo(soldier.id, plot));
    }

    const View& m_view;
    const Facts& m_facts;
    const Campaign& m_campaign;
    Board m_board;
    const Accept& m_accept;
    const ForeignCity* m_city = nullptr;
    std::vector<Soldier> m_troops;
    std::vector<Enemy> m_enemies;
    std::map<int, int> m_approaches;
    int m_city_strength = 0, m_rally = NONE, m_rally_depth = 0;
    bool m_is_ready = false;
};

} // namespace

std::optional<Command> OrderCampaign(const View& view, const Campaign& campaign, const Accept& accept) {
    return Expedition(view, campaign, accept).Order();
}

} // namespace Policies::Heuristic
