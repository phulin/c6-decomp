#include <algorithm>
#include <limits>
#include <queue>
#include <tuple>

#include "Strategy.hpp"

// Whether to attack a city, and with which troops.
namespace Policies::Heuristic {
namespace {

constexpr int MARCH_TURNS = 5;
constexpr int MAX_CITY_DISTANCE = 9;
constexpr int STAGING_DISTANCE = 4;

struct Combat {
    int power = 0, speed = 0, melee = 0;
    bool bombard = false;
};
struct Troop {
    int id, plot, health;
    Combat combat;
};
struct Recruit {
    int type, turns;
    Combat combat;
};
struct Contact {
    int owner, plot, power;
    bool current;
};
struct Candidate {
    Campaign campaign;
    // Set if the campaign first needs this unit type.
    int recruit = NONE;
    int score = 0;
};

std::optional<int> GetLandPower(const UnitType& type, int health) {
    if (type.domain != Domain::LAND || type.melee <= 0 || health <= 0 || type.IsNoncombat()) return std::nullopt;
    const int power = std::min(std::max({type.melee, type.ranged, type.bombard}), 200) * (50 + std::min(health, 100) / 2) / 100;
    return type.unit_class == UnitClass::RECON ? power / 3 : power;
}

std::optional<Combat> GetCombat(const UnitType& type, int health) {
    const auto power = GetLandPower(type, health);
    if (!power || !type.land_combat || type.unit_class == UnitClass::RECON) return std::nullopt;
    Combat combat;
    combat.power = *power;
    combat.speed = std::clamp(type.movement + type.open_ground, 1, 4);
    if (type.can_capture && type.attacks_melee) combat.melee = std::clamp(type.melee, 0, 200);
    combat.bombard = type.bombard > 0 && type.attacks_bombard;
    if (combat.melee <= 0 && !combat.bombard && !(type.ranged > 0 && type.attacks_ranged)) return std::nullopt;
    return combat;
}

class Assessment {
public:
    explicit Assessment(const View& view) : m_view(view), m_facts(view.Known()), m_board(m_facts) {
        for (const auto& [id, unit] : m_facts.units) {
            if (unit.embarked || unit.health < 40 || IsEscort(view, id)) continue;
            if (const auto combat = GetCombat(m_facts.unit_types.at(unit.type), unit.health)) m_troops.push_back({id, unit.plot, unit.health, *combat});
        }
        for (const auto& [id, unit] : m_facts.foreign_units) {
            const auto power = GetLandPower(m_facts.unit_types.at(unit.type), unit.health);
            if (power && !unit.embarked) m_contacts.push_back({unit.owner, unit.plot, *power, unit.current});
        }
        int founded = std::numeric_limits<int>::max();
        for (const auto& [id, city] : m_facts.cities) {
            if (city.founded >= founded) continue;
            founded = city.founded;
            m_first_home = city.plot;
        }
    }

    std::optional<Candidate> Choose(int origin, const std::vector<Recruit>& recruits) const {
        if (m_troops.size() + !recruits.empty() < 3 || m_facts.peers.empty() || m_facts.cities.empty()) return std::nullopt;
        const bool at_war = std::any_of(m_facts.peers.begin(), m_facts.peers.end(), [](const auto& entry) {
            return entry.second.alive && entry.second.at_war && entry.second.kind != PeerKind::OTHER;
        });
        std::map<int, bool> can_declare;
        std::map<int, std::optional<std::set<int>>> reserves;
        struct Plan {
            Candidate candidate;
            bool original_capital;
        };
        std::vector<Plan> plans;
        std::optional<Candidate> recruit;
        for (const auto& [id, city] : m_facts.foreign_cities) {
            const auto found = m_facts.peers.find(city.owner);
            const Tile* tile = FindTile(m_view, city.plot);
            if (found == m_facts.peers.end() || !tile || tile->city != id) continue;
            const Peer& peer = found->second;
            // Finish one war before the next.
            if (!peer.alive || peer.kind != PeerKind::MAJOR || (!peer.at_war && (at_war || peer.partner))) continue;
            auto reserve = reserves.find(city.owner);
            if (reserve == reserves.end()) reserve = reserves.emplace(city.owner, FindReserve(city.owner)).first;
            if (!reserve->second) continue;
            const auto candidate = Evaluate(id, city, *reserve->second, peer.at_war, origin, recruits);
            if (!candidate) continue;
            if (!peer.at_war) {
                if (!can_declare.count(city.owner)) can_declare[city.owner] = !m_view.WarDeclarations(city.owner).empty();
                if (!can_declare[city.owner]) continue;
            }
            if (candidate->recruit == NONE) plans.push_back({*candidate, city.original_capital});
            else if (!recruit || std::make_tuple(candidate->score, -id, -candidate->recruit) > std::make_tuple(recruit->score, -recruit->campaign.city, -recruit->recruit))
                recruit = candidate;
        }
        if (plans.empty()) return recruit;
        // Standings only decide between plans that all work.
        const bool compares = plans.size() > 1;
        const auto value = [&](const Plan& plan) {
            const bool threat = compares && plan.original_capital && m_facts.peers.at(plan.candidate.campaign.owner).nearly_dominates;
            return std::make_pair(plan.candidate.score + 20 * threat, -plan.candidate.campaign.city);
        };
        return std::max_element(plans.begin(), plans.end(), [&](const Plan& a, const Plan& b) { return value(a) < value(b); })->candidate;
    }

private:
    std::optional<Candidate> Evaluate(int id, const ForeignCity& city, const std::set<int>& reserve, bool at_war, int origin,
                                      const std::vector<Recruit>& all_recruits) const {
        int distance = std::numeric_limits<int>::max();
        for (const auto& [own_id, own] : m_facts.cities) distance = std::min(distance, m_board.GetDistance(own.plot, city.plot));
        if (distance > MAX_CITY_DISTANCE) return std::nullopt;
        const int loyalty = GetCaptureLoyalty(city);
        if (loyalty < (at_war ? -12 : -8)) return std::nullopt;

        // Train for a target only while it is in sight. Troops can go and look.
        static const std::vector<Recruit> NOBODY;
        const auto& recruits = city.current ? all_recruits : NOBODY;
        const std::size_t minimum = at_war ? 2 : 3;
        std::vector<const Troop*> available;
        int speed = 0;
        for (const auto& troop : m_troops) {
            if (troop.health < (at_war ? 40 : 65) || reserve.count(troop.id) ||
                m_board.GetDistance(troop.plot, city.plot) > troop.combat.speed * MARCH_TURNS)
                continue;
            available.push_back(&troop);
            speed = std::max(speed, troop.combat.speed);
        }
        if (available.size() + !recruits.empty() < minimum) return std::nullopt;
        for (const auto& recruit : recruits) speed = std::max(speed, recruit.combat.speed);
        const int limit = speed * MARCH_TURNS;
        const auto assault = FindReach({city.plot}, city.owner, limit);
        std::map<int, int> staging;
        if (!at_war) {
            std::vector<int> positions;
            for (const auto& [plot, steps] : assault) {
                const Tile* tile = FindTile(m_view, plot);
                if (steps > 0 && steps <= STAGING_DISTANCE && tile && (tile->owner == NONE || tile->owner == m_facts.player)) positions.push_back(plot);
            }
            staging = FindReach(positions, NONE, std::max(limit - STAGING_DISTANCE, 0));
        }
        // Turns to get there, or none if it takes too long.
        const auto march = [&](int plot, int pace) -> std::optional<int> {
            const auto steps = assault.find(plot);
            if (steps == assault.end()) return std::nullopt;
            if (!at_war) {
                const auto staged = staging.find(plot);
                if (staged == staging.end() || staged->second > std::max(pace * MARCH_TURNS - STAGING_DISTANCE, 0)) return std::nullopt;
            }
            const int turns = (steps->second + pace - 1) / pace;
            return turns <= MARCH_TURNS ? std::optional<int>(turns) : std::nullopt;
        };
        std::vector<std::pair<const Troop*, int>> expedition;
        for (const auto* troop : available)
            if (const auto turns = march(troop->plot, troop->combat.speed)) expedition.emplace_back(troop, *turns);

        const auto [defenders, garrison] = GetDefense(city);
        const int resistance = 12 + (city.current ? std::clamp(city.health, 0, 200) : 200) / 9 + 8 * city.capital + std::clamp(city.walls, 0, 300) / 3;
        const int margin = (at_war ? 4 : 15) + 12 * !city.current;
        const int location = 2 * loyalty + 3 * std::min(city.population, 12) + 12 * city.original_capital - 4 * distance;
        const auto score = [&, defenders = defenders, garrison = garrison](const Combat* arrival, int arrival_turns) -> std::optional<int> {
            std::vector<std::pair<const Combat*, int>> force;
            for (const auto& [troop, turns] : expedition) force.emplace_back(&troop->combat, turns);
            if (arrival) force.emplace_back(arrival, arrival_turns);
            int melee = 0, best_melee = 0, strength = 0, first = 1000, last = 0;
            bool bombard = false;
            for (const auto& [combat, turns] : force) {
                melee += combat->melee > 0;
                bombard |= combat->bombard;
                best_melee = std::max(best_melee, combat->melee);
                strength += std::max(combat->power - 2 * std::max(turns - 2, 0), 1);
                first = std::min(first, turns);
                last = std::max(last, turns);
            }
            if (force.size() < minimum || melee == 0 || (city.walls > 0 && (melee < 2 || !bombard))) return std::nullopt;
            const int opposing = resistance + defenders + std::max(garrison - best_melee, 0);
            if (strength < opposing + margin) return std::nullopt;
            return std::min(strength - opposing, 85) + location - 6 * (last - first);
        };

        Candidate candidate;
        candidate.campaign.owner = city.owner;
        candidate.campaign.city = id;
        candidate.campaign.plot = city.plot;
        candidate.campaign.at_war = at_war;
        if (const auto now = score(nullptr, 0)) {
            std::sort(expedition.begin(), expedition.end(), [](const auto& a, const auto& b) {
                return std::make_tuple(a.second, -a.first->combat.power, a.first->id) < std::make_tuple(b.second, -b.first->combat.power, b.first->id);
            });
            for (const auto& [troop, turns] : expedition) candidate.campaign.troops.push_back(troop->id);
            candidate.score = *now;
            return candidate;
        }
        for (const auto& recruit : recruits) {
            const auto turns = march(origin, recruit.combat.speed);
            if (!turns || *turns + recruit.turns > RECRUITMENT_TURNS) continue;
            const auto later = score(&recruit.combat, *turns);
            if (!later) continue;
            const int value = *later - 4 * (*turns + recruit.turns);
            if (candidate.recruit != NONE && std::make_pair(value, -recruit.type) < std::make_pair(candidate.score, -candidate.recruit)) continue;
            candidate.recruit = recruit.type;
            candidate.score = value;
        }
        return candidate.recruit == NONE ? std::nullopt : std::optional<Candidate>(candidate);
    }

    // The strength near the city, and of the unit inside it.
    std::pair<int, int> GetDefense(const ForeignCity& city) const {
        int strength = 0, garrison = 0;
        for (const auto& contact : m_contacts) {
            if (contact.owner != city.owner) continue;
            const int distance = m_board.GetDistance(city.plot, contact.plot);
            const int share = distance == 0 ? 5 * contact.power / 4 : distance <= 3 ? contact.power : distance <= 6 ? contact.power / 2 : 0;
            strength += contact.current ? share : share / 3;
            if (distance <= 1 && contact.current) garrison = std::max(garrison, contact.power);
        }
        return {strength, garrison};
    }

    // Troops that must stay home while the others attack this rival. Nothing if
    // there are too few.
    std::optional<std::set<int>> FindReserve(int rival) const {
        std::set<int> reserve;
        for (const auto& [id, home] : m_facts.cities) {
            const int place = home.plot;
            int required = 0;
            for (const auto& contact : m_contacts) {
                const int distance = m_board.GetDistance(place, contact.plot);
                if (contact.current && distance <= 4 && (contact.owner == rival || m_facts.hostile.count(contact.owner)))
                    required += contact.power / (distance <= 2 ? 1 : 2);
            }
            const bool exposed = std::any_of(m_facts.pressure.begin(), m_facts.pressure.end(), [&](const PressureSource& city) {
                const auto peer = m_facts.peers.find(city.owner);
                return city.owner != m_facts.player && (city.owner == rival || (peer != m_facts.peers.end() && peer->second.at_war)) &&
                       m_board.GetDistance(place, city.plot) <= 6;
            });
            if (place == m_first_home || exposed) required += 12;
            if (std::any_of(m_facts.camps.begin(), m_facts.camps.end(), [&](int camp) { return m_board.GetDistance(place, camp) <= 4; })) required += 12;
            if (required == 0) continue;
            std::vector<std::tuple<bool, int, int, int>> local;
            for (const auto& troop : m_troops) {
                const int distance = m_board.GetDistance(place, troop.plot);
                if (distance <= 3) local.emplace_back(!reserve.count(troop.id), distance, -(troop.combat.power * (5 - distance) / 5), troop.id);
            }
            std::sort(local.begin(), local.end());
            int cover = 0;
            for (const auto& [is_new, distance, negative_cover, troop] : local) {
                reserve.insert(troop);
                cover -= negative_cover;
                if (cover >= required) break;
            }
            if (cover < required) return std::nullopt;
        }
        return reserve;
    }

    // Loyalty a turn after taking the city, without its old owner's capital.
    int GetCaptureLoyalty(const ForeignCity& city) const {
        constexpr int SCALE = 256;
        long long own = 1LL * std::max(city.population - 1, 1) * SCALE, foreign = 0;
        for (const auto& source : m_facts.pressure) {
            const int distance = m_board.GetDistance(city.plot, source.plot);
            if (source.plot == city.plot || distance > 10) continue;
            (source.owner == m_facts.player ? own : foreign) += source.pressure * DISTANCE_PRESSURE[distance] / SCALE;
        }
        return GetPopulationLoyalty(own, foreign) / SCALE + m_view.LoyaltySupport(city.plot);
    }

    bool CanCross(int plot, int target_owner) const {
        const Tile* tile = FindTile(m_view, plot);
        if (!tile || tile->IsWater() || tile->terrain == Terrain::MOUNTAIN || tile->feature == Feature::ICE || tile->blocks_movement) return false;
        if (tile->owner == NONE || tile->owner == m_facts.player) return true;
        const auto peer = m_facts.peers.find(tile->owner);
        return tile->city == NONE && (tile->owner == target_owner || (peer != m_facts.peers.end() && peer->second.open_borders));
    }

    std::map<int, int> FindReach(const std::vector<int>& origins, int target_owner, int limit) const {
        std::map<int, int> steps;
        std::queue<int> pending;
        for (const int plot : origins)
            if (steps.emplace(plot, 0).second) pending.push(plot);
        int near[6];
        for (; !pending.empty(); pending.pop()) {
            const int plot = pending.front(), next = steps[plot] + 1;
            if (next > limit) continue;
            const int count = m_board.GetNeighbors(plot, near);
            for (int i = 0; i < count; ++i)
                if (!steps.count(near[i]) && CanCross(near[i], target_owner)) {
                    steps[near[i]] = next;
                    pending.push(near[i]);
                }
        }
        return steps;
    }

    const View& m_view;
    const Facts& m_facts;
    Board m_board;
    std::vector<Troop> m_troops;
    std::vector<Contact> m_contacts;
    int m_first_home = NONE;
};

} // namespace

std::optional<Campaign> PlanCampaign(const View& view) {
    const auto candidate = Assessment(view).Choose(0, {});
    return candidate ? std::optional<Campaign>(candidate->campaign) : std::nullopt;
}

int FindRecruit(const View& view, int origin, const std::vector<std::pair<int, int>>& recruits) {
    std::vector<Recruit> choices;
    for (const auto& [type, turns] : recruits) {
        if (turns < 1 || turns >= RECRUITMENT_TURNS) continue;
        if (const auto combat = GetCombat(view.Known().unit_types.at(type), 100)) choices.push_back({type, turns, *combat});
    }
    if (choices.empty()) return NONE;
    const auto candidate = Assessment(view).Choose(origin, choices);
    return candidate ? candidate->recruit : NONE;
}

} // namespace Policies::Heuristic
