// Lets another program play through the heuristic policy. For each decision it
// sends what the player knows, then answers questions until an order comes back.
// Both ways are lines of words. See Facts and View for their order.
#include <iostream>
#include <memory>
#include <sstream>

#include "policies/heuristic/Heuristic.hpp"

using namespace Policies::Heuristic;

namespace {

template<class T>
T Get(std::istream& in) {
    T value{};
    in >> value;
    return value;
}
int GetInt(std::istream& in) { return Get<int>(in); }
bool GetBool(std::istream& in) { return Get<int>(in) != 0; }

// The arguments of a call are not read in a fixed order, so each value is
// read on its own.
Yields GetYields(std::istream& in) {
    Yields y;
    in >> y.food >> y.production >> y.gold >> y.science >> y.culture >> y.faith;
    return y;
}
std::vector<int> GetInts(std::istream& in) {
    std::vector<int> values(GetInt(in));
    for (int& value : values) in >> value;
    return values;
}
Command GetCommand(std::istream& in) {
    Command c;
    c.kind = static_cast<Command::Kind>(GetInt(in));
    in >> c.actor >> c.plot >> c.target;
    c.mode = static_cast<Mode>(GetInt(in));
    c.cards = GetInts(in);
    return c;
}
std::ostream& operator<<(std::ostream& out, const Command& c) {
    const bool has_actor = c.actor != NONE;
    out << c.kind << ' ' << (has_actor ? c.actor : 0) << ' ' << c.plot << ' ' << c.target << ' ' << static_cast<int>(c.mode) << ' ' << c.cards.size();
    for (const int card : c.cards) out << ' ' << card;
    return out;
}

class RemoteView : public View {
public:
    explicit RemoteView(std::istream& in) {
        Facts& f = m_facts;
        in >> f.turn >> f.player;
        f.can_end_turn = GetBool(in);
        in >> f.width >> f.height;
        f.wraps = GetBool(in);
        f.tiles.resize(f.width * f.height);
        for (auto& t : f.tiles) {
            t.known = GetBool(in);
            if (!t.known) continue;
            t.visible = GetBool(in);
            t.terrain = static_cast<Terrain>(GetInt(in));
            t.feature = static_cast<Feature>(GetInt(in));
            for (bool* flag : {&t.hills, &t.river, &t.road, &t.road_pillaged, &t.village, &t.district, &t.wonder, &t.pillaged}) *flag = GetBool(in);
            in >> t.resource >> t.owner >> t.city >> t.improvement;
            for (bool* flag : {&t.natural_wonder, &t.blocks_movement, &t.fresh_water}) *flag = GetBool(in);
            in >> t.rough;
            t.base = GetYields(in);
        }
        for (int n = GetInt(in); n > 0; --n) {
            UnitType& t = f.unit_types[GetInt(in)];
            in >> t.name;
            t.unit_class = static_cast<UnitClass>(GetInt(in));
            t.domain = static_cast<Domain>(GetInt(in));
            in >> t.melee >> t.ranged >> t.bombard >> t.range >> t.movement >> t.charges >> t.open_ground;
            for (bool* flag : {&t.attacks_melee, &t.attacks_ranged, &t.attacks_bombard, &t.can_found, &t.can_trade, &t.can_capture, &t.fights_embarked, &t.land_combat})
                *flag = GetBool(in);
        }
        for (int n = GetInt(in); n > 0; --n) {
            ResourceType& t = f.resources[GetInt(in)];
            t.resource_class = static_cast<ResourceClass>(GetInt(in));
            in >> t.improvement;
        }
        for (int n = GetInt(in); n > 0; --n) {
            ImprovementType& t = f.improvements[GetInt(in)];
            t.yields = GetYields(in);
            in >> t.housing_hundredths >> t.amenities >> t.technology;
        }
        for (int n = GetInt(in); n > 0; --n) {
            Unit& u = f.units[GetInt(in)];
            in >> u.type >> u.plot >> u.health >> u.charges;
            for (bool* flag : {&u.can_move, &u.can_attack, &u.embarked}) *flag = GetBool(in);
            in >> u.leader;
        }
        f.unplaced = GetInts(in);
        for (int n = GetInt(in); n > 0; --n) {
            City& c = f.cities[GetInt(in)];
            in >> c.plot >> c.population >> c.founded >> c.housing_room;
            c.on_coast = GetBool(in);
            for (auto* plots : {&c.territory, &c.worked})
                for (const int plot : GetInts(in)) plots->insert(plot);
            c.training = GetInts(in);
        }
        for (int n = GetInt(in); n > 0; --n) {
            ForeignUnit& u = f.foreign_units[GetInt(in)];
            in >> u.owner >> u.type >> u.plot >> u.health;
            for (bool* flag : {&u.embarked, &u.patrolling, &u.current}) *flag = GetBool(in);
        }
        for (int n = GetInt(in); n > 0; --n) {
            ForeignCity& c = f.foreign_cities[GetInt(in)];
            in >> c.owner >> c.plot >> c.population >> c.health >> c.walls;
            for (bool* flag : {&c.capital, &c.original_capital, &c.current}) *flag = GetBool(in);
        }
        f.camps = GetInts(in);
        for (int n = GetInt(in); n > 0; --n) {
            Peer& p = f.peers[GetInt(in)];
            p.kind = static_cast<PeerKind>(GetInt(in));
            for (bool* flag : {&p.alive, &p.at_war, &p.open_borders, &p.partner, &p.must_fight, &p.nearly_dominates}) *flag = GetBool(in);
        }
        for (const int player : GetInts(in)) f.hostile.insert(player);
        f.pressure.resize(GetInt(in));
        for (auto& source : f.pressure) in >> source.plot >> source.owner >> source.pressure;
        in >> f.government;
        if (GetBool(in)) f.technologies.insert("TECH_ARCHERY");
        in >> f.trade_capacity >> f.needs.captured_city;
        for (bool* flag : {&f.needs.policies, &f.needs.research, &f.needs.civic, &f.needs.other}) *flag = GetBool(in);
        f.needs.production = GetInts(in);
    }

    bool Allows(const Command& c) const override { return GetBool(Ask("allows", c)); }
    std::vector<int> Steps(int unit) const override { return GetInts(Ask("steps", unit)); }
    std::vector<int> Route(int unit, int plot) const override { return GetInts(Ask("route", unit, plot)); }
    bool HasMovesAfter(int unit, int plot) const override { return GetBool(Ask("moves", unit, plot)); }
    bool HasRiver(int from, int to) const override { return GetBool(Ask("river", from, to)); }
    bool HasCliff(int from, int to) const override { return GetBool(Ask("cliff", from, to)); }
    std::optional<Target> AttackTarget(int unit, Mode mode, int plot) const override {
        auto& in = Ask("target", unit, static_cast<int>(mode), plot);
        if (!GetBool(in)) return std::nullopt;
        Target target;
        target.is_city = GetBool(in);
        target.id = GetInt(in);
        return target;
    }
    std::vector<Command> Attacks(int unit) const override { return GetCommands(Ask("attacks", unit)); }
    std::vector<Command> Captures(int unit) const override { return GetCommands(Ask("captures", unit)); }
    std::vector<Command> Promotions(int unit) const override { return GetCommands(Ask("promotions", unit)); }
    std::vector<Command> CityStrikes() const override { return GetCommands(Ask("strikes")); }
    bool CanEscort(int soldier, int settler) const override { return GetBool(Ask("escort", soldier, settler)); }
    int CityAttackBonus(int unit) const override { return GetInt(Ask("bonus", unit)); }
    std::vector<int> Founders() const override { return GetInts(Ask("founders")); }
    bool CanFoundCities() const override { return GetBool(Ask("canfound")); }
    bool ForbidsFounding(int plot) const override { return GetBool(Ask("forbids", plot)); }
    bool IsReserved(int plot) const override { return GetBool(Ask("reserved", plot)); }
    Yields SiteYields(int plot, bool center) const override { return GetYields(Ask("yields", plot, center)); }
    long long OwnPressure(int plot) const override { return Get<long long>(Ask("pressure", plot)); }
    int LoyaltySupport(int plot) const override { return GetInt(Ask("support", plot)); }
    bool SettlerEmbarks(int plot) const override { return GetBool(Ask("embarks", plot)); }
    bool SettlerSails(int plot) const override { return GetBool(Ask("sails", plot)); }
    std::vector<Research> Technologies() const override { return GetResearch(false); }
    std::vector<Research> Civics() const override { return GetResearch(true); }
    std::vector<Government> Governments() const override {
        auto& in = Ask("governments");
        std::vector<Government> all(GetInt(in));
        for (auto& government : all) in >> government.id >> government.name;
        return all;
    }
    std::optional<PolicyChoice> Policies() const override {
        auto& in = Ask("policies");
        if (!GetBool(in)) return std::nullopt;
        PolicyChoice choice;
        for (int& slots : choice.slots) in >> slots;
        in >> choice.maximum;
        choice.cards.resize(GetInt(in));
        for (auto& card : choice.cards) in >> card.id >> card.name >> card.slot;
        for (const int card : GetInts(in)) choice.current.insert(card);
        return choice;
    }
    bool CanSetPolicies(const std::vector<int>& cards) const override {
        std::ostringstream words;
        words << cards.size();
        for (const int card : cards) words << ' ' << card;
        return GetBool(Ask("canset", words.str()));
    }
    std::vector<Item> Production(int city) const override {
        auto& in = Ask("production", city);
        std::vector<Item> items(GetInt(in));
        for (auto& item : items) {
            item.kind = static_cast<Item::Kind>(GetInt(in));
            in >> item.type >> item.plot >> item.name;
            item.is_formation = GetBool(in);
            in >> item.cost >> item.spent;
            const int turns = GetInt(in);
            if (turns >= 0) item.turns = turns;
        }
        return items;
    }
    std::vector<int> Improvements(int plot) const override { return GetInts(Ask("improvements", plot)); }
    bool IsReadyToWork(int unit) const override { return GetBool(Ask("ready", unit)); }
    std::vector<Command> Work(int unit) const override { return GetCommands(Ask("work", unit)); }
    std::vector<TradeRoute> TradeRoutes() const override {
        auto& in = Ask("routes");
        std::vector<TradeRoute> routes(GetInt(in));
        for (auto& route : routes) {
            in >> route.trader >> route.city;
            route.path = GetInts(in);
            route.income = GetYields(in);
            route.domestic = GetBool(in);
            route.quest = GetBool(in);
        }
        return routes;
    }
    std::vector<TradeOrigin> TradeOrigins() const override {
        auto& in = Ask("origins");
        std::vector<TradeOrigin> origins(GetInt(in));
        for (auto& origin : origins) in >> origin.trader >> origin.city;
        return origins;
    }
    std::vector<Command> WarDeclarations(int player) const override { return GetCommands(Ask("wars", player)); }
    std::vector<Command> PeaceOrders(int player) const override { return GetCommands(Ask("peace", player)); }

private:
    template<class... Words>
    std::istream& Ask(const char* question, const Words&... words) const {
        std::cout << question;
        ((std::cout << ' ' << words), ...);
        std::cout << std::endl;
        return std::cin;
    }
    static std::vector<Command> GetCommands(std::istream& in) {
        std::vector<Command> commands(GetInt(in));
        for (auto& command : commands) command = GetCommand(in);
        return commands;
    }
    std::vector<Research> GetResearch(bool civic) const {
        auto& in = Ask("research", civic);
        std::vector<Research> all(GetInt(in));
        for (auto& option : all) {
            in >> option.id >> option.name >> option.remaining;
            option.early = GetBool(in);
        }
        return all;
    }
};

} // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::unique_ptr<Player> player;
    for (std::string word; std::cin >> word;) {
        if (word != "turn") {
            std::cerr << "expected a turn, not " << word << '\n';
            return 1;
        }
        const auto seed = Get<unsigned long long>(std::cin);
        if (!player) player = std::make_unique<Player>(seed);
        const auto order = player->Choose(RemoteView(std::cin));
        std::cout << "answer ";
        if (order) std::cout << *order;
        else std::cout << "-1 0 -1 -1 0 0";
        std::cout << std::endl;
    }
}
