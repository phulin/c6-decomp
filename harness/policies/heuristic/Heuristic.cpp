#include "Heuristic.hpp"

#include <algorithm>
#include <tuple>

namespace Policies::Heuristic {
namespace {

constexpr std::size_t MAX_ORDERS = 96;
constexpr std::size_t ROUTE_CANDIDATES = 12;
constexpr int MAX_PLANS = 3;
// How much better a site must be to walk away from this one.
constexpr int MIN_IMPROVEMENT = 7;

unsigned long long Mix(unsigned long long value) {
    value = (value ^ (value >> 30)) * 0xbf58476d1ce4e5b9ull;
    value = (value ^ (value >> 27)) * 0x94d049bb133111ebull;
    return value ^ (value >> 31);
}

Command FoundCity(int settler) {
    Command command;
    command.kind = Command::FOUND_CITY;
    command.actor = settler;
    return command;
}

std::optional<Command> EndTurn(const View& view) {
    if (!view.Known().can_end_turn) return std::nullopt;
    Command command;
    command.kind = Command::END_TURN;
    return command;
}

const UnitType& GetType(const View& view, const Unit& unit) { return view.Known().unit_types.at(unit.type); }

// How many unknown tiles are here and around.
int CountUnknown(const View& view, const Board& board, int plot) {
    int near[6];
    const int count = board.GetNeighbors(plot, near);
    return !FindTile(view, plot) + static_cast<int>(std::count_if(near, near + count, [&](int next) { return !FindTile(view, next); }));
}

std::optional<Command> ChooseGovernment(const View& view) {
    static const char* const RANKS[] = {
        "GOVERNMENT_CHIEFDOM", "GOVERNMENT_AUTOCRACY", "GOVERNMENT_OLIGARCHY", "GOVERNMENT_CLASSICAL_REPUBLIC", "GOVERNMENT_MONARCHY",
        "GOVERNMENT_THEOCRACY", "GOVERNMENT_MERCHANT_REPUBLIC", "GOVERNMENT_FASCISM", "GOVERNMENT_COMMUNISM", "GOVERNMENT_DEMOCRACY",
        "GOVERNMENT_CORPORATE_LIBERTARIANISM", "GOVERNMENT_DIGITAL_DEMOCRACY", "GOVERNMENT_SYNTHETIC_TECHNOCRACY",
    };
    const auto rank = [](const std::string& name) {
        const auto found = std::find(std::begin(RANKS), std::end(RANKS), name);
        return found == std::end(RANKS) ? -1 : static_cast<int>(found - std::begin(RANKS));
    };
    int best = rank(view.Known().government);
    std::optional<Command> choice;
    for (const auto& government : view.Governments()) {
        if (rank(government.name) <= best) continue;
        best = rank(government.name);
        choice.emplace();
        choice->kind = Command::GOVERNMENT;
        choice->target = government.id;
    }
    return choice;
}

std::optional<Command> ChoosePolicies(const View& view) {
    auto options = view.Policies();
    if (!options) return std::nullopt;
    const bool expands = CountCities(view) < 5;
    const auto rank = [&](const std::string& name) {
        static const std::map<std::string, int> RANKS{
            {"POLICY_URBAN_PLANNING", 95}, {"POLICY_DISCIPLINE", 90}, {"POLICY_CHARISMATIC_LEADER", 90}, {"POLICY_AGOGE", 85},
            {"POLICY_ILKUM", 85}, {"POLICY_CONSCRIPTION", 80}, {"POLICY_GOD_KING", 65}, {"POLICY_SURVEY", 60},
        };
        if (name == "POLICY_COLONIZATION" && expands) return 100;
        const auto found = RANKS.find(name);
        return found == RANKS.end() ? 0 : found->second;
    };
    const auto order = [&](const PolicyCard& card) { return std::make_tuple(-rank(card.name), !options->current.count(card.id), card.id); };
    std::sort(options->cards.begin(), options->cards.end(), [&](const PolicyCard& a, const PolicyCard& b) { return order(a) < order(b); });
    constexpr int WILDCARD = 3;
    Command command;
    command.kind = Command::POLICIES;
    for (const auto& card : options->cards) {
        const int slot = options->slots[card.slot] > 0 ? card.slot : WILDCARD;
        if (options->slots[slot] > 0) {
            --options->slots[slot];
            command.cards.push_back(card.id);
        }
        if (command.cards.size() == options->maximum) break;
    }
    return view.CanSetPolicies(command.cards) ? std::optional<Command>(command) : std::nullopt;
}

} // namespace

bool Player::CanChoose(const View& view, const Command& command) const {
    if (std::find(m_used.begin(), m_used.end(), command) != m_used.end()) return false;
    if (command.kind == Command::MOVE) {
        const auto departed = m_departed.find(command.actor);
        if (departed != m_departed.end() && departed->second.count(command.plot)) return false;
    }
    return view.Allows(command);
}

bool Player::IsInCampaign(int unit) const {
    return m_campaign && std::find(m_campaign->troops.begin(), m_campaign->troops.end(), unit) != m_campaign->troops.end();
}

void Player::Record(const View& view, const Command& command) {
    if (command.kind == Command::MOVE) m_departed[command.actor].insert(view.Known().units.at(command.actor).plot);
    if (command.kind == Command::FOUND_CITY) m_settling.erase(command.actor);
    m_used.push_back(command);
}

std::optional<Command> Player::Choose(const View& view) {
    if (m_turn != view.Known().turn) {
        m_turn = view.Known().turn;
        m_used.clear();
        m_departed.clear();
        m_settling.clear();
        m_campaign.reset();
        m_plans = 0;
        m_recalled.clear();
    }
    std::optional<Command> command;
    if (!view.Known().needs.IsEmpty()) command = SettleNeeds(view);
    else if (m_used.size() >= MAX_ORDERS) command = EndTurn(view);
    else command = ChooseFreely(view);
    if (command && command->kind != Command::END_TURN) Record(view, *command);
    return command;
}

std::optional<Command> Player::SettleNeeds(const View& view) {
    const Needs& needs = view.Known().needs;
    if (needs.captured_city != NONE) {
        Command keep;
        keep.kind = Command::KEEP_CITY;
        keep.actor = needs.captured_city;
        if (view.Allows(keep)) return keep;
    } else if (needs.policies) {
        for (const auto& command : {ChooseGovernment(view), ChoosePolicies(view)})
            if (command && view.Allows(*command)) return command;
    } else {
        std::optional<Command> command;
        if (needs.research) command = ChooseResearch(view, false);
        if (!command && needs.civic) command = ChooseResearch(view, true);
        for (const int city : needs.production)
            if (!command) command = ChooseProduction(view, city);
        if (command && view.Allows(*command)) return command;
    }
    return Command();
}

void Player::PrepareCampaign(const View& view) {
    const auto& facts = view.Known();
    if (m_campaign) {
        const auto city = facts.foreign_cities.find(m_campaign->city);
        const auto owner = facts.peers.find(m_campaign->owner);
        const Tile* tile = FindTile(view, m_campaign->plot);
        const bool seen_there = city != facts.foreign_cities.end() && city->second.current && city->second.owner == m_campaign->owner;
        const bool invalid = facts.cities.count(m_campaign->city) || (tile && tile->visible && !seen_there) || owner == facts.peers.end() ||
                             !owner->second.alive || (m_campaign->at_war && !owner->second.at_war) ||
                             std::any_of(m_campaign->troops.begin(), m_campaign->troops.end(), [&](int unit) { return !facts.units.count(unit); });
        if (!invalid) {
            m_campaign->at_war = owner->second.at_war;
            return;
        }
        m_campaign.reset();
    } else if (m_plans > 0) {
        return;
    }
    if (m_plans < MAX_PLANS) {
        ++m_plans;
        m_campaign = PlanCampaign(view);
    }
}

std::optional<Command> Player::OrderTroops(const View& view) {
    const Accept accept = [&](const Command& command) {
        // A unit called back to defend stays out of the campaign.
        if (command.kind == Command::DECLARE_WAR ? !m_recalled.empty() : m_recalled.count(command.actor) > 0) return false;
        return CanChoose(view, command);
    };
    if (!m_campaign) return std::nullopt;
    const auto order = OrderCampaign(view, *m_campaign, accept);
    if (!order || order->kind != Command::DECLARE_WAR) return order;
    if (m_plans >= MAX_PLANS) return std::nullopt;
    // The march may have revealed more. Think again before declaring war.
    const int owner = m_campaign->owner, city = m_campaign->city;
    ++m_plans;
    m_campaign = PlanCampaign(view);
    if (!m_campaign || m_campaign->owner != owner || m_campaign->city != city) return std::nullopt;
    return OrderCampaign(view, *m_campaign, accept);
}

std::optional<Command> Player::ChooseFreely(const View& view) {
    const auto is_choice = [&](const std::optional<Command>& command) { return command && CanChoose(view, *command); };
    const Accept accept = [&](const Command& command) { return CanChoose(view, command); };
    const bool opening = view.Known().cities.empty();
    if (opening)
        if (const auto order = OrderSettlers(view, true)) return order;
    if (const auto order = ChooseGovernment(view); is_choice(order)) return order;
    if (opening) m_campaign.reset();
    else PrepareCampaign(view);
    if (const auto order = OrderTactics(view, m_campaign ? m_campaign->troops : std::vector<int>(), accept)) {
        if (order->kind == Command::MOVE && IsInCampaign(order->actor)) m_recalled.insert(order->actor);
        return order;
    }
    if (const auto order = OrderTroops(view)) return order;
    if (const auto order = OrderPeace(view, m_campaign && m_campaign->at_war ? m_campaign->owner : NONE, accept)) return order;
    if (!opening)
        if (const auto order = OrderSettlers(view, false)) return order;
    if (const auto order = OrderBuilder(view); is_choice(order)) return order;
    if (const auto order = OrderTrader(view); is_choice(order)) return order;
    if (const auto order = OrderScouts(view)) return order;
    return EndTurn(view);
}

std::optional<Command> Player::OrderSettlers(const View& view, bool opening) {
    const auto& facts = view.Known();
    const auto founders = view.Founders();
    if (opening && !founders.empty()) return FoundCity(founders.front());
    const Board board(facts);
    for (const auto& entry : facts.units) {
        const int settler = entry.first;
        const Unit& unit = entry.second;
        if (GetType(view, unit).name != "UNIT_SETTLER" || !unit.can_move) continue;
        const auto sites = RankSites(view, unit.plot);
        std::optional<int> score_here;
        if (std::find(founders.begin(), founders.end(), settler) != founders.end())
            for (const auto& site : sites)
                if (site.plot == unit.plot) score_here = site.score;
        std::size_t tried = 0;
        for (const auto& site : sites) {
            if (site.plot == unit.plot || (score_here && site.score < *score_here + MIN_IMPROVEMENT)) continue;
            // Leave room for the other settlers' cities.
            if (std::any_of(m_settling.begin(), m_settling.end(), [&](const auto& other) {
                    return other.first != settler && facts.units.count(other.first) && board.GetDistance(site.plot, other.second) < 4;
                }))
                continue;
            if (tried++ == ROUTE_CANDIDATES) break;
            const auto route = view.Route(settler, site.plot);
            if (route.empty()) continue;
            const int next = route.front();
            const bool safe = IsProtectedStep(view, settler, next);
            std::optional<Command> order;
            if ((!score_here || safe) && (!safe || NeedsEscort(view, route))) {
                order = OrderEscort(view, settler, next, [&](int soldier) { return !IsInCampaign(soldier); });
                if (order && !CanChoose(view, *order)) order.reset();
            }
            if (!order && safe && CanChoose(view, MoveTo(settler, next))) order = MoveTo(settler, next);
            if (!order) continue;
            m_settling[settler] = site.plot;
            return order;
        }
        if (score_here) return FoundCity(settler);
        if (opening)
            if (const auto order = OrderScout(view, settler, [&](int plot) { return IsProtectedStep(view, settler, plot); })) return order;
    }
    return std::nullopt;
}

std::optional<Command> Player::OrderScouts(const View& view) {
    const auto& units = view.Known().units;
    const auto is_scout = [&](const Unit& unit) { return GetType(view, unit).unit_class == UnitClass::RECON; };
    // Without a scout or settler, one early soldier explores.
    int substitute = NONE;
    if (std::none_of(units.begin(), units.end(), [&](const auto& entry) {
            return is_scout(entry.second) || GetType(view, entry.second).name == "UNIT_SETTLER";
        }))
        for (const auto& [id, unit] : units) {
            const std::string& name = GetType(view, unit).name;
            if ((name != "UNIT_WARRIOR" && name != "UNIT_AZTEC_EAGLE_WARRIOR" && name != "UNIT_GAUL_GAESATAE") || IsEscort(view, id) || IsInCampaign(id)) continue;
            substitute = id;
            break;
        }
    for (const auto& entry : units) {
        const int id = entry.first;
        const Unit& unit = entry.second;
        if (!unit.can_move || unit.health < 45 || IsEscort(view, id) || IsInCampaign(id) || !(is_scout(unit) || id == substitute)) continue;
        if (const auto order = OrderScout(view, id, [&](int plot) { return IsSafeScoutStep(view, id, plot); })) return order;
    }
    return std::nullopt;
}

std::optional<Command> Player::OrderScout(const View& view, int id, const std::function<bool(int)>& is_safe) {
    const auto& facts = view.Known();
    const Board board(facts);
    const int here = facts.units.at(id).plot;
    const auto tie = [&](int plot) {
        return Mix(m_seed ^ (static_cast<unsigned long long>(static_cast<unsigned>(id)) << 32) ^ static_cast<unsigned>(plot));
    };
    std::vector<int> nearby;
    // The best step for its own sake: a village, or unknown land.
    std::optional<std::tuple<bool, int, unsigned long long, int>> immediate;
    for (const int plot : view.Steps(id)) {
        if (!CanChoose(view, MoveTo(id, plot)) || !is_safe(plot)) continue;
        nearby.push_back(plot);
        const Tile* tile = FindTile(view, plot);
        const std::tuple<bool, int, unsigned long long, int> rank(tile && tile->village, CountUnknown(view, board, plot), tie(plot), -plot);
        if ((std::get<0>(rank) || std::get<1>(rank) > 0) && (!immediate || rank > *immediate)) immediate = rank;
    }
    if (nearby.empty()) return std::nullopt;
    if (immediate && std::get<0>(*immediate)) return MoveTo(id, -std::get<3>(*immediate));
    std::vector<std::tuple<bool, int, int, unsigned long long, int>> goals;
    for (int plot = 0; plot < static_cast<int>(facts.tiles.size()); ++plot) {
        const Tile& tile = facts.tiles[plot];
        if (!tile.known || tile.IsWater() || tile.terrain == Terrain::MOUNTAIN || plot == here || (!tile.village && immediate)) continue;
        const int unknown = CountUnknown(view, board, plot);
        if (tile.village || unknown > 0) goals.emplace_back(!tile.village, board.GetDistance(here, plot), -unknown, ~tie(plot), plot);
    }
    std::sort(goals.begin(), goals.end());
    for (std::size_t i = 0; i < goals.size() && i < ROUTE_CANDIDATES; ++i) {
        const auto route = view.Route(id, std::get<4>(goals[i]));
        if (!route.empty() && std::find(nearby.begin(), nearby.end(), route.front()) != nearby.end()) return MoveTo(id, route.front());
    }
    if (immediate) return MoveTo(id, -std::get<3>(*immediate));
    return std::nullopt;
}

} // namespace Policies::Heuristic
