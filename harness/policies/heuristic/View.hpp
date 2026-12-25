#pragma once

#include <map>
#include <optional>
#include <set>
#include <string>
#include <vector>

// What the heuristic strategy knows and may ask. It names no GameCore type, so
// the strategy can be tested on its own.
namespace Policies::Heuristic {

// Places are indexes into Facts::tiles, row by row. NONE stands for no place,
// player, city or type.
constexpr int NONE = -1;

enum class Terrain { GRASSLAND, PLAINS, DESERT, TUNDRA, SNOW, COAST, OCEAN, MOUNTAIN };
enum class Feature { NONE, WOODS, RAINFOREST, MARSH, FLOODPLAINS, REEF, OASIS, GEOTHERMAL, FIRE, ICE, OTHER };
enum class ResourceClass { BONUS, LUXURY, STRATEGIC };
enum class Domain { LAND, SEA, AIR };
enum class Mode { MELEE, RANGED, BOMBARD };
enum class UnitClass { MELEE, RANGED, ANTI_CAVALRY, LIGHT_CAVALRY, HEAVY_CAVALRY, SIEGE, RECON, CIVILIAN, RELIGIOUS, SUPPORT, OTHER };
enum class PeerKind { MAJOR, CITY_STATE, OTHER };

// In hundredths.
struct Yields {
    int food = 0, production = 0, gold = 0, science = 0, culture = 0, faith = 0;
};

struct UnitType {
    std::string name;
    UnitClass unit_class = UnitClass::OTHER;
    Domain domain = Domain::LAND;
    int melee = 0, ranged = 0, bombard = 0, range = 0, movement = 0, charges = 0;
    // Extra movement when a turn starts on open ground.
    int open_ground = 0;
    bool attacks_melee = false, attacks_ranged = false, attacks_bombard = false;
    bool can_found = false, can_trade = false, can_capture = false, fights_embarked = false;
    // Fills the place on a tile that one land combat unit can take.
    bool land_combat = false;

    bool IsNoncombat() const {
        return unit_class == UnitClass::CIVILIAN || unit_class == UnitClass::RELIGIOUS || unit_class == UnitClass::SUPPORT;
    }
    bool Attacks() const { return attacks_melee || attacks_ranged || attacks_bombard; }
};

struct ResourceType {
    ResourceClass resource_class = ResourceClass::BONUS;
    int improvement = NONE;
};

struct ImprovementType {
    Yields yields;
    int housing_hundredths = 0, amenities = 0, technology = NONE;
};

struct Tile {
    bool known = false, visible = false;
    Terrain terrain = Terrain::GRASSLAND;
    Feature feature = Feature::NONE;
    bool hills = false, river = false, road = false, road_pillaged = false, village = false;
    bool district = false, wonder = false, pillaged = false;
    int resource = NONE, owner = NONE, city = NONE, improvement = NONE;
    // A natural wonder. `rough` is the movement it adds.
    bool natural_wonder = false, blocks_movement = false, fresh_water = false;
    int rough = 0;
    // From terrain and feature alone.
    Yields base;

    bool IsWater() const { return terrain == Terrain::COAST || terrain == Terrain::OCEAN; }
};

struct Unit {
    int type = NONE, plot = NONE, health = 0, charges = 0;
    bool can_move = false, can_attack = false, embarked = false;
    // The unit that leads its escort formation, or NONE outside one.
    int leader = NONE;
};

struct City {
    int plot = NONE, population = 0, founded = 0, housing_room = 0;
    bool on_coast = false;
    std::set<int> territory, worked;
    // Types of the units it is making or has queued.
    std::vector<int> training;
};

// Another player's unit or city. Not `current` if remembered from earlier, at a
// place now out of sight.
struct ForeignUnit {
    int owner = NONE, type = NONE, plot = NONE, health = 0;
    bool embarked = false, patrolling = false, current = false;
};
struct ForeignCity {
    int owner = NONE, plot = NONE, population = 0, health = 0, walls = 0;
    bool capital = false, original_capital = false, current = false;
};

struct Peer {
    PeerKind kind = PeerKind::OTHER;
    bool alive = false, at_war = false, open_borders = false;
    // A declared friend or ally.
    bool partner = false;
    // An emergency forbids peace.
    bool must_fight = false;
    // One city short of a domination victory, as far as the player knows.
    bool nearly_dominates = false;
};

// Loyalty pressure of a city's citizens on a city next to it, in 1/256.
struct PressureSource {
    int plot = NONE, owner = NONE;
    long long pressure = 0;
};

struct Research {
    int id = NONE;
    std::string name;
    int remaining = 0;
    bool early = false;
};

struct Government {
    int id = NONE;
    std::string name;
};

struct PolicyCard {
    int id = NONE;
    std::string name;
    // 0 military, 1 economic, 2 diplomatic, 3 wildcard.
    int slot = 0;
};
struct PolicyChoice {
    int slots[4] = {};
    std::size_t maximum = 0;
    std::vector<PolicyCard> cards;
    std::set<int> current;
};

struct Item {
    enum Kind { UNIT, BUILDING, DISTRICT, REPAIR, PROJECT, WONDER };
    Kind kind = UNIT;
    int type = NONE, plot = NONE;
    // A building's own name. A district's name without its civilization's variant.
    std::string name;
    bool is_formation = false;
    // Costs in hundredths. `turns` is set for units.
    int cost = 0, spent = 0;
    std::optional<int> turns;
};

struct Command {
    enum Kind {
        // Let other code settle what this strategy does not cover.
        OTHER,
        END_TURN,
        MOVE,
        ATTACK,
        FOUND_CITY,
        HEAL,
        PROMOTE,
        CAPTURE,
        ESCORT,
        CITY_STRIKE,
        IMPROVE,
        REPAIR,
        TRADE,
        CHANGE_ORIGIN,
        DECLARE_WAR,
        MAKE_PEACE,
        RESEARCH,
        CIVIC,
        BUILD,
        GOVERNMENT,
        POLICIES,
        KEEP_CITY,
    };
    Kind kind = OTHER;
    // The unit, city or strike site that acts, and what it acts on.
    int actor = NONE, plot = NONE, target = NONE;
    Mode mode = Mode::MELEE;
    std::vector<int> cards;

    bool operator==(const Command& other) const {
        return kind == other.kind && actor == other.actor && plot == other.plot && target == other.target &&
               mode == other.mode && cards == other.cards;
    }
};

struct TradeRoute {
    int trader = NONE, city = NONE;
    std::vector<int> path;
    Yields income;
    bool domestic = false, quest = false;
};
struct TradeOrigin {
    int trader = NONE, city = NONE;
};

// What must be settled before the turn can end.
struct Needs {
    int captured_city = NONE;
    bool policies = false, research = false, civic = false, other = false;
    std::vector<int> production;

    bool IsEmpty() const { return captured_city == NONE && !policies && !research && !civic && !other && production.empty(); }
};

struct Facts {
    int turn = 0, player = NONE;
    bool can_end_turn = true;
    int width = 0, height = 0;
    bool wraps = false;
    std::vector<Tile> tiles;
    std::map<int, UnitType> unit_types;
    std::map<int, ResourceType> resources;
    std::map<int, ImprovementType> improvements;

    std::map<int, Unit> units;
    // Units owned but not yet on the map.
    std::vector<int> unplaced;
    std::map<int, City> cities;
    std::map<int, ForeignUnit> foreign_units;
    std::map<int, ForeignCity> foreign_cities;
    // Barbarian camps in sight.
    std::vector<int> camps;
    // Players met.
    std::map<int, Peer> peers;
    // Every player at war with this one, met or not.
    std::set<int> hostile;
    std::vector<PressureSource> pressure;

    std::string government;
    std::set<std::string> technologies;
    int trade_capacity = 0;
    Needs needs;
};

// One moment of a player's turn. Asking changes nothing.
class View {
public:
    virtual ~View() = default;
    const Facts& Known() const { return m_facts; }

    virtual bool Allows(const Command& command) const = 0;

    // Places one step away that the unit may try.
    virtual std::vector<int> Steps(int unit) const = 0;
    // The way there without the unit's own place. Empty if there is none.
    virtual std::vector<int> Route(int unit, int plot) const = 0;
    virtual bool HasMovesAfter(int unit, int plot) const = 0;
    virtual bool HasRiver(int from, int to) const = 0;
    virtual bool HasCliff(int from, int to) const = 0;

    // The unit or city that an attack would hit, if it can be made.
    struct Target {
        bool is_city = false;
        int id = NONE;
    };
    virtual std::optional<Target> AttackTarget(int unit, Mode mode, int plot) const = 0;
    virtual std::vector<Command> Attacks(int unit) const = 0;
    virtual std::vector<Command> Captures(int unit) const = 0;
    virtual std::vector<Command> Promotions(int unit) const = 0;
    virtual std::vector<Command> CityStrikes() const = 0;
    virtual bool CanEscort(int soldier, int settler) const = 0;
    // Difficulty and leader bonuses against a city.
    virtual int CityAttackBonus(int unit) const = 0;

    // Settlers that can found where they stand.
    virtual std::vector<int> Founders() const = 0;
    virtual bool CanFoundCities() const = 0;
    // Whether the game's own rules rule out founding here for the settler here.
    virtual bool ForbidsFounding(int plot) const = 0;
    virtual bool IsReserved(int plot) const = 0;
    virtual Yields SiteYields(int plot, bool center) const = 0;
    virtual long long OwnPressure(int plot) const = 0;
    virtual int LoyaltySupport(int plot) const = 0;
    virtual bool SettlerEmbarks(int plot) const = 0;
    virtual bool SettlerSails(int plot) const = 0;

    virtual std::vector<Research> Technologies() const = 0;
    virtual std::vector<Research> Civics() const = 0;
    // Governments that cost nothing to adopt.
    virtual std::vector<Government> Governments() const = 0;
    virtual std::optional<PolicyChoice> Policies() const = 0;
    virtual bool CanSetPolicies(const std::vector<int>& cards) const = 0;
    virtual std::vector<Item> Production(int city) const = 0;

    // Ordinary improvements the player could build here with a builder.
    virtual std::vector<int> Improvements(int plot) const = 0;
    virtual bool IsReadyToWork(int unit) const = 0;
    // Improvements and repairs the builder can start now.
    virtual std::vector<Command> Work(int unit) const = 0;

    virtual std::vector<TradeRoute> TradeRoutes() const = 0;
    virtual std::vector<TradeOrigin> TradeOrigins() const = 0;

    // Tried in order: a formal war, then a surprise war.
    virtual std::vector<Command> WarDeclarations(int player) const = 0;
    // An offer to accept comes before one to make.
    virtual std::vector<Command> PeaceOrders(int player) const = 0;

protected:
    Facts m_facts;
};

} // namespace Policies::Heuristic
