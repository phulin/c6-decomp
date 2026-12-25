#include "HeuristicView.hpp"

#include <memory>
#include <algorithm>
#include <array>
#include <string>

#include "FixedPointT.inl"
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/BuildQueueNode.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Commands/Request.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Operations/Build.hpp"
#include "GameCore/City/Operations/Request.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/DefenseTypes.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/DistrictReplace.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Feature_YieldChange.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_ValidResource.hpp"
#include "GameCore/Definition/Improvement_YieldChange.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Terrain_YieldChange.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Diplomacy/Action/SetDenounced.hpp"
#include "GameCore/Diplomacy/Action/SetWarState.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Resource/Manager.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Messages/CityCommand.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Messages/CivicsCommand.hpp"
#include "GameCore/Messages/DiplomacyAction.hpp"
#include "GameCore/Messages/UnitCommand.hpp"
#include "GameCore/Messages/UnitOperation.hpp"
#include "GameCore/Pathfinder/ResultNode.hpp"
#include "GameCore/Pathfinder/ResultNodeArray.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Initializer.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/PlayerCulture/Reflection/SlotValuePair.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Unit/Commands/EnterFormation.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/MoveTo.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "Orders.hpp"
#include "Play.hpp"

namespace Play {

using namespace GameCore;
using GameCore::Types::GetName;
using Policies::Heuristic::Domain;
using Policies::Heuristic::Feature;
using Policies::Heuristic::ForeignCity;
using Policies::Heuristic::ForeignUnit;
using Policies::Heuristic::Government;
using Policies::Heuristic::ImprovementType;
using Policies::Heuristic::Item;
using Policies::Heuristic::Mode;
using Policies::Heuristic::Needs;
using Policies::Heuristic::NONE;
using Policies::Heuristic::Peer;
using Policies::Heuristic::PeerKind;
using Policies::Heuristic::PolicyChoice;
using Policies::Heuristic::Research;
using Policies::Heuristic::ResourceClass;
using Policies::Heuristic::ResourceType;
using Policies::Heuristic::Terrain;
using Policies::Heuristic::Tile;
using Policies::Heuristic::TradeOrigin;
using Policies::Heuristic::TradeRoute;
using Policies::Heuristic::UnitClass;
using Policies::Heuristic::UnitType;
using Policies::Heuristic::View;
using Policies::Heuristic::Yields;
using Unit::Operations::Types::TypeHash;

namespace {

// Tells a move to attack what is there.
constexpr unsigned ATTACK_THERE = 0x10;
// Makes the path finder plan as the game does for a player.
constexpr unsigned PLAN_FOR_PLAYER = 0x4000;
constexpr int CITY_REACH = 3;
// Names what to do with a captured city, and the hash of KEEP.
constexpr Key DIRECTIVE = static_cast<Key>(0xc65a8ea6u);
constexpr int KEEP = 0x029a5a40;
// Loyalty pressure is in 1/256.
constexpr long long PRESSURE = 256;
// What a command's target says about a war, and about what strikes. A city is
// known by its name and another district by its place.
enum War { FORMAL, SURPRISE };
enum Site { CENTER, DISTRICT };

const Map::Instance& World() { return *Context::Globals::GetMap(); }
const Map::Plot::Instance& PlotAt(int plot) { return *World().GetPlot(plot); }
int PlaceOf(const PlotCoord& place) { return World().GetPlotIndex(place); }
PlotCoord WhereIs(int plot) { return PlotAt(plot).GetLocation(); }
bool Contains(const std::string& text, const char* part) { return text.find(part) != std::string::npos; }
template<class Type>
int CountOf(const Type& definitions) { return static_cast<int>(definitions.GetCount()); }
template<class Number>
int Hundredths(const Number& value) { return static_cast<int>(value.AsFloat() * 100); }

template<class Visit>
void Around(const PlotCoord& center, int reach, Visit visit) {
    for (int y = center.y - reach; y <= center.y + reach; ++y)
        for (int x = center.x - reach; x <= center.x + reach; ++x)
            if (World().IsPlot(x, y) && PlotCoord(x, y) != center && World().GetPlotDistance(center, PlotCoord(x, y)) <= reach)
                visit(PlaceOf(World().GetPlot(x, y)->GetLocation()));
}

void AddYield(Yields& yields, int type, int hundredths) {
    int* const all[] = {&yields.food, &yields.production, &yields.gold, &yields.science, &yields.culture, &yields.faith};
    if (type >= 0 && type < static_cast<int>(std::size(all))) *all[type] += hundredths;
}

template<class Changes>
void AddYields(Yields& yields, const Changes& changes, int sign = 1) {
    for (const auto& change : changes)
        AddYield(yields, static_cast<int>(change->GetYieldReference()->GetCollectionIndex()), sign * 100 * change->GetYieldChange());
}

Terrain ReadTerrain(TerrainTypes type) {
    const std::string name = GetName(type);
    if (Contains(name, "MOUNTAIN")) return Terrain::MOUNTAIN;
    constexpr std::pair<const char*, Terrain> NAMES[] = {
        {"PLAINS", Terrain::PLAINS}, {"DESERT", Terrain::DESERT}, {"TUNDRA", Terrain::TUNDRA},
        {"SNOW", Terrain::SNOW}, {"COAST", Terrain::COAST}, {"OCEAN", Terrain::OCEAN},
    };
    for (const auto& entry : NAMES)
        if (Contains(name, entry.first)) return entry.second;
    return Terrain::GRASSLAND;
}

Feature ReadFeature(const std::string& name) {
    if (Contains(name, "BURN")) return Feature::FIRE;
    constexpr std::pair<const char*, Feature> NAMES[] = {
        {"FOREST", Feature::WOODS}, {"JUNGLE", Feature::RAINFOREST}, {"MARSH", Feature::MARSH},
        {"FLOODPLAINS", Feature::FLOODPLAINS}, {"REEF", Feature::REEF}, {"OASIS", Feature::OASIS},
        {"GEOTHERMAL", Feature::GEOTHERMAL}, {"ICE", Feature::ICE},
    };
    for (const auto& entry : NAMES)
        if (Contains(name, entry.first)) return entry.second;
    return Feature::OTHER;
}

UnitClass ReadClass(const Definition::Unit& type) {
    const std::string formation = type.GetFormationClass();
    if (formation == "FORMATION_CLASS_SUPPORT") return UnitClass::SUPPORT;
    if (formation == "FORMATION_CLASS_CIVILIAN")
        return type.GetReligiousStrength() > 0 || type.GetSpreadCharges() > 0 ? UnitClass::RELIGIOUS : UnitClass::CIVILIAN;
    const char* const text = type.GetPromotionClass();
    const std::string name = text ? text : "";
    constexpr std::pair<const char*, UnitClass> NAMES[] = {
        {"PROMOTION_CLASS_MELEE", UnitClass::MELEE}, {"PROMOTION_CLASS_RANGED", UnitClass::RANGED},
        {"PROMOTION_CLASS_ANTI_CAVALRY", UnitClass::ANTI_CAVALRY}, {"PROMOTION_CLASS_LIGHT_CAVALRY", UnitClass::LIGHT_CAVALRY},
        {"PROMOTION_CLASS_HEAVY_CAVALRY", UnitClass::HEAVY_CAVALRY}, {"PROMOTION_CLASS_SIEGE", UnitClass::SIEGE},
        {"PROMOTION_CLASS_RECON", UnitClass::RECON},
    };
    for (const auto& entry : NAMES)
        if (name == entry.first) return entry.second;
    return UnitClass::OTHER;
}

UnitType ReadUnit(const Definition::Unit& type) {
    UnitType unit;
    unit.name = type.GetUnitType();
    unit.unit_class = ReadClass(type);
    const std::string domain = type.GetDomain();
    unit.domain = domain == "DOMAIN_SEA" ? Domain::SEA : domain == "DOMAIN_AIR" ? Domain::AIR : Domain::LAND;
    unit.melee = type.GetCombat();
    unit.ranged = type.GetRangedCombat();
    unit.bombard = type.GetBombard();
    unit.range = type.GetRange();
    unit.movement = type.GetBaseMoves();
    unit.charges = type.GetBuildCharges();
    unit.open_ground = unit.name == "UNIT_HEAVY_CHARIOT" ? 1 : 0;
    unit.attacks_ranged = unit.ranged > 0;
    unit.attacks_bombard = unit.bombard > 0;
    unit.attacks_melee = unit.melee > 0 && !unit.attacks_ranged && !unit.attacks_bombard;
    unit.can_found = type.IsFoundCity();
    unit.can_trade = type.IsMakeTradeRoute();
    unit.can_capture = type.IsCanCapture();
    unit.land_combat = std::string(type.GetFormationClass()) == "FORMATION_CLASS_LAND_COMBAT";
    return unit;
}

void ReadRules(Memory& memory) {
    const auto& units = Definitions::GetUnitDefinitions();
    for (int i = 0; i < CountOf(units); ++i) memory.unit_types.emplace(i, ReadUnit(*units.At(static_cast<unsigned>(i))));

    const auto& resources = Definitions::GetResourceDefinitions();
    for (int i = 0; i < CountOf(resources); ++i) {
        const auto& type = *resources.At(static_cast<unsigned>(i));
        const std::string name = type.GetResourceClassType();
        ResourceType resource;
        resource.resource_class = name == "RESOURCECLASS_LUXURY"      ? ResourceClass::LUXURY
                                  : name == "RESOURCECLASS_STRATEGIC" ? ResourceClass::STRATEGIC
                                                                      : ResourceClass::BONUS;
        for (const auto& valid : type.GetImprovementCollection()) {
            const auto* improvement = valid->GetImprovementReference();
            if (improvement && improvement->IsBuildable() && !improvement->GetTraitReference()) {
                resource.improvement = static_cast<int>(improvement->GetCollectionIndex());
                break;
            }
        }
        memory.resources.emplace(i, resource);
    }

    const auto& improvements = Definitions::GetImprovementDefinitions();
    for (int i = 0; i < CountOf(improvements); ++i) {
        const auto& type = *improvements.At(static_cast<unsigned>(i));
        ImprovementType improvement;
        AddYields(improvement.yields, type.GetYieldChanges());
        improvement.housing_hundredths = 100 * type.GetHousing() / std::max(1, static_cast<int>(type.GetTilesRequired()));
        if (const auto* tech = type.GetPrereqTechReference()) improvement.technology = static_cast<int>(tech->GetCollectionIndex());
        memory.improvements.emplace(i, improvement);
    }
}

// What the player sees at a place in sight, or saw there last.
Tile ReadTile(const Player::Instance& player, const Map::Plot::Instance& plot) {
    Tile tile;
    tile.known = true;
    tile.terrain = ReadTerrain(plot.GetTerrainType());
    tile.hills = plot.IsHills();
    tile.river = plot.IsRiver();
    tile.road = plot.IsRoute();
    tile.road_pillaged = plot.IsRoute() && plot.IsRoutePillaged();
    const unsigned terrain = Definitions::GetTerrainDefinitions().At(static_cast<unsigned>(plot.GetTerrainType()))->GetTypeHash();
    for (const auto* change : Definitions::GetTerrain_YieldChangeDefinitions())
        for (unsigned type = 0; type < Definitions::GetYieldDefinitions().GetCount(); ++type)
            if (change->GetTerrainTypeHash() == terrain && change->GetYieldTypeHash() == Definitions::GetYieldDefinitions().At(type)->GetTypeHash())
                AddYield(tile.base, static_cast<int>(type), 100 * change->GetYieldChange());
    if (plot.GetFeatureType() != FeatureTypes(-1)) {
        const auto& feature = *Definitions::GetFeatureDefinitions().At(static_cast<unsigned>(plot.GetFeatureType()));
        AddYields(tile.base, feature.GetYieldChanges());
        if (feature.IsNaturalWonder()) {
            tile.natural_wonder = true;
            tile.blocks_movement = feature.IsImpassable();
            tile.fresh_water = feature.IsAddsFreshWater();
            tile.rough = std::max(0, static_cast<int>(feature.GetMovementChange()));
        } else {
            tile.feature = ReadFeature(GetName(plot.GetFeatureType()));
        }
    }
    const auto resource = Map::Resource::Manager::GetVisibleResource(player, plot.GetResourceType());
    if (resource != ResourceTypes(-1)) tile.resource = static_cast<int>(resource);
    if (plot.GetOwner() != PlayerTypes(-1)) tile.owner = static_cast<int>(plot.GetOwner());
    const auto& attributes = plot.GetCityAttributes();
    tile.wonder = attributes.GetWonderType() != BuildingTypes(-1);
    tile.district = !attributes.IsCity() && !tile.wonder && attributes.GetDistrictType() != DistrictTypes::NO_DISTRICT;
    if (plot.GetImprovementType() != ImprovementTypes(-1)) {
        const auto& improvement = *Definitions::GetImprovementDefinitions().At(static_cast<unsigned>(plot.GetImprovementType()));
        tile.village = improvement.IsGoody();
        if (!improvement.IsGoody() && !improvement.IsBarbarianCamp()) {
            tile.improvement = static_cast<int>(plot.GetImprovementType());
            tile.pillaged = plot.IsImprovementPillaged();
        }
    }
    return tile;
}

bool IsReal(const Unit::Instance& unit) { return !unit.IsDead() && !unit.IsDelayedDeath(); }

// 0 military, 1 economic, 2 diplomatic, 3 any.
int ReadSlot(const char* name) {
    const std::string text = name ? name : "";
    return text == "SLOT_MILITARY" ? 0 : text == "SLOT_ECONOMIC" ? 1 : text == "SLOT_DIPLOMATIC" ? 2 : 3;
}

int SlotKind(const Player::Culture& culture, int slot) {
    return ReadSlot(Definitions::GetGovernmentSlotDefinitions().At(static_cast<unsigned>(culture.GetSlotType(slot)))->GetTypeName());
}

using Command = Policies::Heuristic::Command;

void Act(Player::Instance& player, Diplomacy::Action::Instance* action) {
    const std::unique_ptr<Diplomacy::Action::Instance> owned(action);
    Send(player, Messages::DiplomacyAction(*owned));
}

Command MakeCommand(Command::Kind kind, int actor, int plot = NONE, int target = NONE) {
    Command command;
    command.kind = kind;
    command.actor = actor;
    command.plot = plot;
    command.target = target;
    return command;
}

// The loyalty pressure of one citizen. A Golden Age makes citizens press half as
// hard again, and a Dark Age half as hard.
long long AgePressure(PlayerTypes player) {
    const auto& eras = Game::Eras::Get();
    return PRESSURE * (eras.HasGoldenAge(player) ? 3 : eras.HasDarkAge(player) ? 1 : 2) / 2;
}

bool IsEarly(const char* era) { return std::string(era) == "ERA_ANCIENT" || std::string(era) == "ERA_CLASSICAL"; }

} // namespace

int Memory::Name(int owner, unsigned id) {
    const std::pair<int, unsigned> name(owner, id);
    const auto found = std::find(names.begin(), names.end(), name);
    if (found != names.end()) return static_cast<int>(found - names.begin());
    names.push_back(name);
    return static_cast<int>(names.size()) - 1;
}

HeuristicView::HeuristicView(Player::Instance& player, Memory& memory, PeaceOffers& offers)
    : m_player(player), m_memory(memory), m_offers(offers) {
    if (m_memory.unit_types.empty()) ReadRules(m_memory);
    m_facts.turn = Context::Globals::GetGame()->GetCurrentGameTurn();
    m_facts.player = static_cast<int>(player.GetID());
    m_facts.unit_types = m_memory.unit_types;
    m_facts.resources = m_memory.resources;
    m_facts.improvements = m_memory.improvements;
    SeeMap();
    SeePlayers();
    SeeUnits();
    SeeCities();
    SeeNeeds();
}

void HeuristicView::SeeMap() {
    const auto& world = World();
    const auto& sight = Context::Globals::GetPlayerVisibility(m_player.GetID());
    m_facts.width = world.GetGridWidth();
    m_facts.height = world.GetGridHeight();
    m_facts.wraps = world.IsWrapX();
    m_memory.tiles.resize(static_cast<std::size_t>(m_facts.width * m_facts.height));
    for (std::size_t i = 0; i < m_memory.tiles.size(); ++i) {
        Tile& tile = m_memory.tiles[i];
        const auto plot = static_cast<unsigned>(i);
        const bool visible = sight.IsVisible(plot);
        if (visible || (!tile.known && sight.IsRevealed(plot))) {
            tile = ReadTile(m_player, PlotAt(static_cast<int>(i)));
            const auto city = PlotAt(static_cast<int>(i)).GetCityAttributes().GetOwningCity();
            if (PlotAt(static_cast<int>(i)).IsCity()) tile.city = m_memory.Name(static_cast<int>(city.GetOwner()), city.GetID());
        }
        tile.visible = visible;
    }
    m_facts.tiles = m_memory.tiles;
    for (const auto& tribe : Barbarian::Manager::Get().GetTribes()) {
        const PlotCoord camp = tribe.GetCampLocation();
        if (camp.IsValid() && sight.IsVisible(camp)) m_facts.camps.push_back(PlaceOf(camp));
    }
}

void HeuristicView::SeePlayers() {
    const auto& diplomacy = m_player.GetDiplomacy();
    for (const auto* other : Context::Globals::GetPlayerManager().GetAlive()) {
        const int id = static_cast<int>(other->GetID());
        if (id == m_facts.player) continue;
        const bool at_war = diplomacy.IsAtWarWith(other->GetID());
        if (at_war) m_facts.hostile.insert(id);
        if (!diplomacy.HasMet(other->GetID())) continue;
        Peer peer;
        peer.kind = other->IsMajor() ? PeerKind::MAJOR : other->IsMinor() ? PeerKind::CITY_STATE : PeerKind::OTHER;
        peer.alive = true;
        peer.at_war = at_war;
        peer.open_borders = diplomacy.HasOpenBordersFrom(other->GetID());
        peer.partner = diplomacy.HasDeclaredFriendship(other->GetID()) || diplomacy.HasAllied(other->GetID());
        m_facts.peers.emplace(id, peer);
    }

    const auto& culture = m_player.GetCulture();
    if (culture.GetCurrentGovernment() != GovernmentTypes(-1)) m_facts.government = GetName(culture.GetCurrentGovernment());
    const int techs = CountOf(Definitions::GetTechnologyDefinitions());
    for (int i = 0; i < techs; ++i)
        if (m_player.GetTechs().HasTech(TechTypes(i))) m_facts.technologies.insert(GetName(TechTypes(i)));
    m_facts.trade_capacity = m_player.GetTrade().GetOutgoingRouteCapacity();
}

void HeuristicView::SeeUnits() {
    for (const auto& unit : m_player.GetUnits()) {
        if (!IsReal(unit)) continue;
        const int type = static_cast<int>(unit.GetType());
        if (!unit.GetLocation().IsValid()) {
            m_facts.unplaced.push_back(type);
            continue;
        }
        Policies::Heuristic::Unit view;
        view.type = type;
        view.plot = PlaceOf(unit.GetLocation());
        view.health = unit.GetMaxDamage() - unit.GetDamage();
        view.charges = unit.GetBuildCharges();
        view.can_move = unit.CanMove();
        view.can_attack = unit.GetAttacksRemaining() > 0;
        const auto* formation = unit.GetFormation();
        view.embarked = formation && formation->IsEmbarked();
        if (formation && formation->GetUnitCount() > 1 && formation->GetCombatUnit())
            view.leader = m_memory.Name(m_facts.player, formation->GetCombatUnit()->GetID());
        m_facts.units.emplace(m_memory.Name(m_facts.player, unit.GetID()), view);
    }

    const auto& sight = Context::Globals::GetPlayerVisibility(m_player.GetID());
    auto& seen = m_memory.units;
    for (auto entry = seen.begin(); entry != seen.end();) {
        entry->second.current = false;
        entry = m_facts.tiles[static_cast<std::size_t>(entry->second.plot)].visible ? seen.erase(entry) : std::next(entry);
    }
    for (const auto* other : Context::Globals::GetPlayerManager().GetAlive()) {
        if (other->GetID() == m_player.GetID()) continue;
        for (const auto& unit : other->GetUnits()) {
            if (!IsReal(unit) || !unit.GetLocation().IsValid() || !sight.IsVisible(unit.GetLocation()) || !sight.IsVisible(&unit)) continue;
            ForeignUnit view;
            view.owner = static_cast<int>(other->GetID());
            view.type = static_cast<int>(unit.GetType());
            view.plot = PlaceOf(unit.GetLocation());
            view.health = unit.GetMaxDamage() - unit.GetDamage();
            view.embarked = unit.GetFormation() && unit.GetFormation()->IsEmbarked();
            view.current = true;
            seen[m_memory.Name(view.owner, unit.GetID())] = view;
        }
    }
    m_facts.foreign_units = seen;
}

void HeuristicView::SeeCities() {
    const long long age = AgePressure(m_player.GetID());
    std::map<int, int> capitals;
    for (const auto& city : m_player.GetCities()) {
        Policies::Heuristic::City view;
        view.plot = PlaceOf(city.GetLocation());
        view.population = city.GetPopulation();
        view.founded = city.GetTurnCityFounded();
        view.housing_room = city.GetGrowth().GetHousing() - city.GetPopulation();
        view.on_coast = PlotAt(view.plot).IsCoastalLand(-1);
        Map::CityPlotArray plots;
        World().GetCityPlots().GetPurchasedPlots(Player::CityID(m_player.GetID(), city.GetID()), plots);
        view.territory.insert(plots.begin(), plots.end());
        for (const int plot : plots)
            if (city.GetCitizens().IsPlotWorked(&PlotAt(plot))) view.worked.insert(plot);
        const auto& queue = city.GetBuildQueue();
        for (unsigned i = 0; i < queue.GetSize(); ++i) {
            const auto* node = queue.GetAt(i);
            if (node && node->GetOrderType() == OrderTypes::ORDER_TRAIN) view.training.push_back(static_cast<int>(node->eUnitType));
        }
        m_facts.cities.emplace(m_memory.Name(m_facts.player, city.GetID()), view);
        m_facts.pressure.push_back({view.plot, m_facts.player, view.population * (age + PRESSURE * city.IsCapital())});
        capitals[m_facts.player] += city.IsOriginalCapital();
    }

    auto& seen = m_memory.cities;
    for (auto entry = seen.begin(); entry != seen.end();) {
        entry->second.current = false;
        entry = m_facts.tiles[static_cast<std::size_t>(entry->second.plot)].visible ? seen.erase(entry) : std::next(entry);
    }
    int majors = 0;
    for (const auto* other : Context::Globals::GetPlayerManager().GetAlive()) {
        majors += other->IsMajor();
        if (other->GetID() == m_player.GetID()) continue;
        for (const auto& city : other->GetCities()) {
            ForeignCity view;
            view.plot = PlaceOf(city.GetLocation());
            if (!m_facts.tiles[static_cast<std::size_t>(view.plot)].visible) continue;
            const auto& center = city.GetDistrict();
            view.owner = static_cast<int>(other->GetID());
            view.population = city.GetPopulation();
            view.health = center.GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON) - center.GetDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON);
            view.walls = center.GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_OUTER) - center.GetDamage(DefenseTypes::DISTRICT_DEFENSE_OUTER);
            view.capital = city.IsCapital();
            view.original_capital = city.IsOriginalCapital();
            view.current = true;
            seen[m_memory.Name(view.owner, city.GetID())] = view;
        }
    }
    m_facts.foreign_cities = seen;
    for (const auto& entry : seen) {
        const ForeignCity& city = entry.second;
        capitals[city.owner] += city.original_capital;
        const auto peer = m_facts.peers.find(city.owner);
        const bool presses = peer != m_facts.peers.end() && peer->second.kind == PeerKind::MAJOR &&
                             !m_player.GetDiplomacy().HasAllied(PlayerTypes(city.owner));
        m_facts.pressure.push_back({city.plot, city.owner, presses ? city.population * PRESSURE * (1 + city.capital) : 0});
    }
    for (auto& peer : m_facts.peers) peer.second.nearly_dominates = capitals[peer.first] >= 2 && capitals[peer.first] + 1 >= majors;
}

void HeuristicView::SeeNeeds() {
    Needs& needs = m_facts.needs;
    for (const auto& city : m_player.GetCities()) {
        const int name = m_memory.Name(m_facts.player, city.GetID());
        if (city.GetJustConqueredFrom() != PlayerTypes(-1) && needs.captured_city == NONE) needs.captured_city = name;
        if (city.GetBuildQueue().IsEmpty()) needs.production.push_back(name);
    }
    const auto& culture = m_player.GetCulture();
    const int policies = CountOf(Definitions::GetPolicyDefinitions());
    for (int slot = 0; slot < culture.GetNumPolicySlots() && !needs.policies; ++slot) {
        if (culture.GetSlotPolicy(slot) != PolicyTypes(-1)) continue;
        for (int i = 0; i < policies && !needs.policies; ++i)
            needs.policies = culture.IsPolicyUnlocked(PolicyTypes(i)) && culture.CanSlotPolicy(PolicyTypes(i), slot);
    }
    needs.policies = needs.policies || (m_facts.government.empty() && !Governments().empty());
    needs.research = m_player.GetTechs().GetResearchingTech() == TechTypes(-1) && !Technologies().empty();
    needs.civic = culture.GetProgressingCivic() == CivicTypes(-1) && !Civics().empty();
}

const Unit::Instance* HeuristicView::FindUnit(int name) const {
    const auto& entry = m_memory.names.at(static_cast<std::size_t>(name));
    const auto* unit = Context::Globals::GetPlayer(PlayerTypes(entry.first)).GetUnits().Find(IDType(entry.second));
    return unit && IsReal(*unit) ? unit : nullptr;
}

const City::Instance* HeuristicView::FindCity(int name) const {
    const auto& entry = m_memory.names.at(static_cast<std::size_t>(name));
    return Context::Globals::GetPlayer(PlayerTypes(entry.first)).GetCities().Find(IDType(entry.second));
}

const HeuristicView::Path& HeuristicView::FindPath(const Unit::Instance& unit, int plot, bool attack) const {
    const auto added = m_paths.try_emplace({static_cast<unsigned>(unit.GetID()), plot, attack});
    Path& path = added.first->second;
    // The path finder searches the whole map before it gives up, so skip places nothing can enter.
    if (!added.second || !unit.GetFormation() || (m_facts.tiles[static_cast<std::size_t>(plot)].known && PlotAt(plot).IsImpassable())) return path;
    Pathfinder::ResultNodeArray nodes;
    path.turns = std::max(0, Formation::Movement::TestMoveTo(nodes, unit.GetFormation(), WhereIs(plot), PLAN_FOR_PLAYER | (attack ? ATTACK_THERE : 0)));
    const int here = PlaceOf(unit.GetLocation());
    // The destination comes first.
    for (auto i = static_cast<unsigned>(nodes.size()); path.turns > 0 && i-- > 0;) {
        const int place = PlaceOf(nodes[i].GetLocation());
        if (place != here) path.places.push_back(place);
    }
    path.has_moves_left = path.turns == 1 && nodes.size() > 0 && nodes[0].m_xData1.AsFloat() > 0;
    return path;
}

int HeuristicView::FindDefender(int plot, bool civilian) const {
    int found = NONE, best = 0;
    for (const auto& entry : m_facts.foreign_units) {
        const ForeignUnit& unit = entry.second;
        const UnitType& type = m_facts.unit_types.at(unit.type);
        if (!unit.current || unit.plot != plot || !m_facts.hostile.count(unit.owner) || type.IsNoncombat() != civilian) continue;
        const int strength = 1 + std::max({type.melee, type.ranged, type.bombard});
        if (strength > best) best = strength, found = entry.first;
    }
    return found;
}

HeuristicView::Action HeuristicView::PrepareUnit(const Command& command, const Unit::Instance& unit) const {
    auto& player = m_player;
    const auto name = Player::ComponentID(player.GetID(), unit.GetID(), Player::ComponentID::UNIT);
    const PlotCoord here = unit.GetLocation();
    const int place = PlaceOf(here);
    const auto operate = [&player, name](const Unit::Operations::Request& request) -> Action {
        return [&player, name, request] {
            Messages::UnitOperation message;
            message.Init(name, request, Unit::Operations::CLEAR);
            Send(player, message);
        };
    };
    const auto order = [&](TypeHash type, const Values& values) -> Action {
        Unit::Operations::Request request;
        return MakeOrder(unit, type, values, request) ? operate(request) : Action();
    };
    const auto start = [&](const Unit::Commands::Request& request) -> Action {
        if (!Unit::Commands::Manager::Edit().CanStart(&unit, request, false, nullptr)) return nullptr;
        return [&player, name, request] {
            Messages::UnitCommand message;
            message.Init(name, request);
            Send(player, message);
        };
    };
    const auto attack = [&](int plot) -> Action {
        const PlotCoord there = WhereIs(plot);
        if (unit.GetAttacksRemaining() <= 0 || World().GetPlotDistance(here, there) != 1 || FindPath(unit, plot, true).turns == 0) return nullptr;
        const auto request = Unit::Operations::MoveTo::MakeRequest(there.x, there.y, static_cast<int>(ATTACK_THERE));
        return Unit::Operations::Manager::Get().CanStart(&unit, request, nullptr, false, nullptr) ? operate(request) : Action();
    };

    switch (command.kind) {
    case Command::MOVE: {
        const PlotCoord there = WhereIs(command.plot);
        if (!unit.CanMove() || command.plot == place || FindDefender(command.plot, false) != NONE || FindDefender(command.plot, true) != NONE)
            return nullptr;
        return FindPath(unit, command.plot, false).turns > 0 ? order(TypeHash::MOVE_TO, {{X, there.x}, {Y, there.y}}) : Action();
    }
    case Command::ATTACK: {
        if (!AttackTarget(command.actor, command.mode, command.plot)) return nullptr;
        const PlotCoord there = WhereIs(command.plot);
        return command.mode == Mode::MELEE ? attack(command.plot) : order(TypeHash::RANGE_ATTACK, {{X, there.x}, {Y, there.y}});
    }
    case Command::CAPTURE: {
        const auto target = m_facts.foreign_units.find(command.target);
        if (target == m_facts.foreign_units.end() || !target->second.current || FindDefender(target->second.plot, false) != NONE) return nullptr;
        return m_facts.unit_types.at(static_cast<int>(unit.GetType())).can_capture ? attack(target->second.plot) : Action();
    }
    case Command::FOUND_CITY: return order(TypeHash::FOUND_CITY, {{X, here.x}, {Y, here.y}});
    case Command::HEAL: return unit.GetDamage() > 0 ? order(TypeHash::HEAL, {{X, here.x}, {Y, here.y}}) : Action();
    case Command::PROMOTE: {
        Unit::Commands::Request request;
        const bool made = Unit::Commands::Manager::Edit().MakeRequest(UnitCommands::PROMOTE, Settings({{PROMOTION, command.target}}), &request);
        return made ? start(request) : Action();
    }
    case Command::ESCORT: {
        const auto* other = FindUnit(command.target);
        if (!other || !other->GetFormation() || !other->GetFormation()->CanAddUnit(&unit)) return nullptr;
        Unit::Commands::Request request;
        Unit::Commands::EnterFormation::MakeRequests(Player::UnitID(player.GetID(), other->GetID()), &request);
        return start(request);
    }
    case Command::IMPROVE: {
        if (command.plot != place) return nullptr;
        const auto& type = *Definitions::GetImprovementDefinitions().At(static_cast<unsigned>(command.target));
        return order(TypeHash::BUILD_IMPROVEMENT, {{X, here.x}, {Y, here.y}, {IMPROVEMENT, static_cast<int>(type.GetTypeHash())}});
    }
    case Command::REPAIR: {
        const Action repair = order(TypeHash::REPAIR, {{X, here.x}, {Y, here.y}});
        return repair ? repair : order(TypeHash::REPAIR_ROUTE, {{X, here.x}, {Y, here.y}});
    }
    case Command::TRADE:
    case Command::CHANGE_ORIGIN: {
        const auto* city = FindCity(command.target);
        if (!city) return nullptr;
        if (command.kind == Command::CHANGE_ORIGIN) return order(TypeHash::TELEPORT_TO_CITY, {{X, city->GetX()}, {Y, city->GetY()}});
        return order(TypeHash::MAKE_TRADE_ROUTE, {{X, city->GetX()}, {Y, city->GetY()}, {X1, here.x}, {Y1, here.y}});
    }
    default: return nullptr;
    }
}

HeuristicView::Action HeuristicView::Prepare(const Command& command) const {
    using Messages::CivicsCommand;
    auto& player = m_player;
    const auto& culture = player.GetCulture();
    const int self = m_facts.player, target = command.target;
    switch (command.kind) {
    case Command::OTHER: return nullptr;
    case Command::END_TURN: return [] {};
    case Command::RESEARCH:
        if (!player.GetTechs().CanResearch(TechTypes(target))) return nullptr;
        return [&player, target] { Operate(player, PlayerOperations::RESEARCH, {{TECH, target}}); };
    case Command::CIVIC:
        if (!culture.CanProgress(CivicTypes(target))) return nullptr;
        return [&player, target] { Operate(player, PlayerOperations::PROGRESS_CIVIC, {{CIVIC, target}}); };
    case Command::BUILD: {
        const auto& choices = Choices(command.actor);
        return target >= 0 && static_cast<std::size_t>(target) < choices.size() ? choices[static_cast<std::size_t>(target)].act : Action();
    }
    case Command::GOVERNMENT: {
        const auto government = GovernmentTypes(target);
        if (government == culture.GetCurrentGovernment() || !culture.CanChangeGovernmentAtAll() || !culture.IsGovernmentUnlocked(government) ||
            !culture.CanChangeGovernment(government))
            return nullptr;
        return [&player, target] { Send(player, CivicsCommand(player.GetID(), CivicsCommand::CHANGE_GOVERNMENT, target, -1)); };
    }
    case Command::POLICIES: {
        const auto slots = culture.GetCostToUnlockPolicies() == 0 ? FitCards(command.cards) : std::nullopt;
        if (!slots) return nullptr;
        const auto cards = command.cards;
        return [&player, slots, cards] {
            PlayerCulture::Reflection::SlotArray clear;
            PlayerCulture::Reflection::SlotValueArray add;
            for (int slot = 0; slot < player.GetCulture().GetNumPolicySlots(); ++slot) clear.push_back(slot);
            const auto& policies = Definitions::GetPolicyDefinitions();
            for (std::size_t i = 0; i < cards.size(); ++i)
                add.push_back({policies.At(static_cast<unsigned>(cards[i]))->GetTypeHash(), (*slots)[i]});
            Send(player, CivicsCommand(player.GetID(), CivicsCommand::MULTI_POLICY_CHANGE, clear, add));
        };
    }
    case Command::DECLARE_WAR: {
        const auto enemy = PlayerTypes(command.actor);
        const bool formal = target == FORMAL;
        const auto type = formal ? WarTypes::FORMAL_WAR : WarTypes::SURPRISE_WAR;
        if (!player.GetDiplomacy().CanDeclareWarOn(enemy, type, false, false, -1, nullptr)) return nullptr;
        // The player operation only makes surprise wars.
        if (!formal)
            return [&player, self, enemy = command.actor] {
                Operate(player, PlayerOperations::DECLARE_WAR, {{PLAYER, self}, {PLAYER_TWO, enemy}});
            };
        return [&player, enemy, type] { Act(player, Diplomacy::Action::SetWarState::Create(player.GetID(), enemy, type, false)); };
    }
    case Command::MAKE_PEACE: {
        const int enemy = command.actor;
        if (!player.GetDiplomacy().CanMakePeaceWith(PlayerTypes(enemy), false, nullptr)) return nullptr;
        // Another civilization must agree first.
        if (target == NONE && Context::Globals::GetPlayer(PlayerTypes(enemy)).IsMajor())
            return [&offers = m_offers, self, enemy] { offers.emplace(self, enemy); };
        return [&player, &offers = m_offers, self, enemy] {
            offers.erase({self, enemy});
            offers.erase({enemy, self});
            Operate(player, PlayerOperations::MAKE_PEACE, {{PLAYER, self}, {PLAYER_TWO, enemy}});
        };
    }
    case Command::KEEP_CITY:
    case Command::CITY_STRIKE: {
        const bool strike = command.kind == Command::CITY_STRIKE;
        const auto* district = strike && target == DISTRICT ? FindDistrict(command.actor) : nullptr;
        if (strike && target == DISTRICT && !district) return nullptr;
        const auto* city = district ? player.GetCities().Find(district->GetCityID()) : FindCity(command.actor);
        if (!city || city->GetOwner() != player.GetID()) return nullptr;
        const auto name = district ? Player::ComponentID(player.GetID(), district->GetID(), Player::ComponentID::DISTRICT) : CityName(player, *city);
        const PlotCoord there = strike ? WhereIs(command.plot) : PlotCoord();
        City::Commands::Request request;
        auto& manager = City::Commands::Manager::Edit();
        const bool made = strike ? manager.MakeRequest(CityCommands::RANGE_ATTACK, Settings({{X, there.x}, {Y, there.y}}), &request)
                                 : manager.MakeRequest(CityCommands::DESTROY, Settings({{DIRECTIVE, KEEP}}), &request);
        if (!made || !manager.CanStart(city, district, request, false, nullptr)) return nullptr;
        return [&player, name, request] { Send(player, Messages::CityCommand(name, request)); };
    }
    default: {
        const auto* unit = FindUnit(command.actor);
        return unit && unit->GetOwner() == player.GetID() ? PrepareUnit(command, *unit) : Action();
    }
    }
}

bool HeuristicView::Give(const Command& command) const {
    const Action act = Prepare(command);
    if (act) act();
    return static_cast<bool>(act);
}

bool HeuristicView::Allows(const Command& command) const { return static_cast<bool>(Prepare(command)); }

std::vector<int> HeuristicView::Steps(int unit) const {
    std::vector<int> steps;
    const auto* found = FindUnit(unit);
    if (!found || !found->CanMove()) return steps;
    Around(found->GetLocation(), 1, [&](int plot) {
        if (Allows(MakeCommand(Command::MOVE, unit, plot))) steps.push_back(plot);
    });
    return steps;
}

std::vector<int> HeuristicView::Route(int unit, int plot) const {
    const auto* found = FindUnit(unit);
    return found ? FindPath(*found, plot, false).places : std::vector<int>{};
}

bool HeuristicView::HasMovesAfter(int unit, int plot) const {
    const auto* found = FindUnit(unit);
    return found && FindPath(*found, plot, false).has_moves_left;
}

bool HeuristicView::HasRiver(int from, int to) const {
    const auto direction = World().GetDirectionToPlot(from, to);
    return World().GetPlotDistance(from, to) == 1 && PlotAt(from).IsRiverCrossing(direction);
}

bool HeuristicView::HasCliff(int from, int to) const {
    const auto& tiles = m_facts.tiles;
    const auto direction = World().GetDirectionToPlot(from, to);
    return tiles[static_cast<std::size_t>(from)].known && tiles[static_cast<std::size_t>(to)].known && World().GetPlotDistance(from, to) == 1 &&
           PlotAt(from).IsCliffCrossing(direction);
}

std::optional<View::Target> HeuristicView::AttackTarget(int unit, Mode mode, int plot) const {
    const auto own = m_facts.units.find(unit);
    if (own == m_facts.units.end() || !m_facts.tiles[static_cast<std::size_t>(plot)].visible) return std::nullopt;
    const UnitType& type = m_facts.unit_types.at(own->second.type);
    if (!(mode == Mode::MELEE ? type.attacks_melee : mode == Mode::RANGED ? type.attacks_ranged : type.attacks_bombard)) return std::nullopt;
    const int distance = World().GetPlotDistance(own->second.plot, plot);
    if (distance == 0 || distance > (mode == Mode::MELEE ? 1 : type.range)) return std::nullopt;
    for (const auto& city : m_facts.foreign_cities)
        if (city.second.current && city.second.plot == plot && m_facts.hostile.count(city.second.owner)) return Target{true, city.first};
    const int defender = FindDefender(plot, false);
    if (defender == NONE) return std::nullopt;
    return Target{false, defender};
}

std::vector<HeuristicView::Command> HeuristicView::Attacks(int unit) const {
    std::vector<Command> attacks;
    const auto own = m_facts.units.find(unit);
    if (own == m_facts.units.end() || !own->second.can_attack) return attacks;
    const UnitType& type = m_facts.unit_types.at(own->second.type);
    Around(WhereIs(own->second.plot), std::max(1, type.range), [&](int plot) {
        for (const Mode mode : {Mode::MELEE, Mode::RANGED, Mode::BOMBARD}) {
            Command attack = MakeCommand(Command::ATTACK, unit, plot);
            attack.mode = mode;
            if (AttackTarget(unit, mode, plot) && Allows(attack)) attacks.push_back(attack);
        }
    });
    return attacks;
}

std::vector<HeuristicView::Command> HeuristicView::Captures(int unit) const {
    std::vector<Command> captures;
    const auto own = m_facts.units.find(unit);
    if (own == m_facts.units.end()) return captures;
    Around(WhereIs(own->second.plot), 1, [&](int plot) {
        const int target = FindDefender(plot, true);
        const Command capture = MakeCommand(Command::CAPTURE, unit, NONE, target);
        if (target != NONE && Allows(capture)) captures.push_back(capture);
    });
    return captures;
}

std::vector<HeuristicView::Command> HeuristicView::Promotions(int unit) const {
    std::vector<Command> promotions;
    const auto* found = FindUnit(unit);
    if (!found || !found->GetExperience().CanPromote()) return promotions;
    const int count = CountOf(Definitions::GetUnitPromotionDefinitions());
    for (int i = 0; i < count; ++i) {
        const Command promote = MakeCommand(Command::PROMOTE, unit, NONE, i);
        if (Allows(promote)) promotions.push_back(promote);
    }
    return promotions;
}

const District::Instance* HeuristicView::FindDistrict(int plot) const {
    for (const auto& district : m_player.GetDistricts())
        if (PlaceOf(district.GetLocation()) == plot) return &district;
    return nullptr;
}

std::vector<HeuristicView::Command> HeuristicView::CityStrikes() const {
    std::vector<Command> strikes;
    const auto consider = [&](int actor, int from, int reach, int site) {
        Around(WhereIs(from), reach, [&](int plot) {
            const Command strike = MakeCommand(Command::CITY_STRIKE, actor, plot, site);
            if (FindDefender(plot, false) != NONE && Allows(strike)) strikes.push_back(strike);
        });
    };
    std::set<int> centers;
    for (const auto& city : m_facts.cities) {
        centers.insert(city.second.plot);
        consider(city.first, city.second.plot, CITY_REACH, CENTER);
    }
    for (const auto& district : m_player.GetDistricts()) {
        const int plot = PlaceOf(district.GetLocation());
        if (!centers.count(plot) && district.HasRemainingAttacks()) consider(plot, plot, district.GetAttackRange(), DISTRICT);
    }
    return strikes;
}

bool HeuristicView::CanEscort(int soldier, int settler) const {
    const auto& units = m_facts.units;
    const auto first = units.find(soldier), second = units.find(settler);
    if (first == units.end() || second == units.end() || first->second.leader != NONE || second->second.leader != NONE) return false;
    return m_facts.unit_types.at(first->second.type).land_combat &&
           m_facts.unit_types.at(second->second.type).unit_class == UnitClass::CIVILIAN;
}

// Every player in the harness has the same difficulty, so that adds nothing.
int HeuristicView::CityAttackBonus(int name) const {
    const auto* unit = FindUnit(name);
    if (!unit) return 0;
    const auto& modifiers = unit->GetCombatModifiers();
    return modifiers.GetPerLuxuryAttackModifier() * m_player.GetResources().GetNumOwnedLuxuries() + modifiers.GetCombatBonusAgainstDistrict();
}

std::vector<int> HeuristicView::Founders() const {
    std::vector<int> founders;
    for (const auto& unit : m_facts.units)
        if (m_facts.unit_types.at(unit.second.type).can_found && Allows(MakeCommand(Command::FOUND_CITY, unit.first))) founders.push_back(unit.first);
    return founders;
}

bool HeuristicView::CanFoundCities() const { return true; }

bool HeuristicView::ForbidsFounding(int plot) const {
    for (const auto& unit : m_facts.units)
        if (unit.second.plot == plot && unit.second.can_move && m_facts.unit_types.at(unit.second.type).can_found)
            return !Allows(MakeCommand(Command::FOUND_CITY, unit.first));
    return false;
}

bool HeuristicView::IsReserved(int plot) const { return m_facts.tiles[static_cast<std::size_t>(plot)].wonder; }

Yields HeuristicView::SiteYields(int plot, bool center) const {
    Yields yields;
    const Tile& tile = m_facts.tiles[static_cast<std::size_t>(plot)];
    if (!tile.known) return yields;
    const auto& place = PlotAt(plot);
    for (int type = 0; type < static_cast<int>(YieldTypes::OLD_NUM_YIELD_TYPES); ++type)
        AddYield(yields, type, 100 * place.GetYield(YieldTypes(type), m_player.GetID(), center));
    if (center) {
        // A new city clears these. They may be gone since the player last looked.
        const auto feature = place.GetFeatureType() == FeatureTypes(-1) ? Feature::NONE : ReadFeature(GetName(place.GetFeatureType()));
        if (feature == Feature::WOODS || feature == Feature::RAINFOREST || feature == Feature::MARSH)
            AddYields(yields, Definitions::GetFeatureDefinitions().At(static_cast<unsigned>(place.GetFeatureType()))->GetYieldChanges(), -1);
        yields.food = std::max(yields.food, 200);
        yields.production = std::max(yields.production, 100);
    }
    return yields;
}

long long HeuristicView::OwnPressure(int plot) const {
    const auto& cities = m_player.GetCities();
    const auto& configuration = *Context::Globals::GetConfiguration();
    const bool first = m_facts.cities.empty();
    int citizens = first ? Player::Initializer::GetStartingCapitalPopulation(configuration)
                         : Player::Initializer::GetStartingOtherPopulation(configuration);
    const auto home = cities.GetHomeContinent(), here = PlotAt(plot).GetContinentType();
    if (home != ContinentTypes(-1) && here != ContinentTypes(-1) && home != here) citizens += cities.GetExtraStartingPopulationOffHomeContinent();
    return citizens * (AgePressure(m_player.GetID()) + PRESSURE * first);
}

int HeuristicView::LoyaltySupport(int plot) const {
    return City::CulturalIdentity::IsAlwaysFullyLoyalAtLocation(m_player.GetID(), WhereIs(plot), m_player.GetID()) ? 20 : 0;
}

bool HeuristicView::SettlerEmbarks(int plot) const {
    for (const auto& unit : m_facts.units)
        if (unit.second.plot == plot && m_facts.unit_types.at(unit.second.type).can_found) return FindUnit(unit.first)->CanEmbark();
    return m_facts.technologies.count("TECH_SHIPBUILDING") > 0;
}

bool HeuristicView::SettlerSails(int) const { return m_facts.technologies.count("TECH_CARTOGRAPHY") > 0; }

std::vector<Research> HeuristicView::Technologies() const {
    std::vector<Research> choices;
    const auto& techs = m_player.GetTechs();
    const auto& definitions = Definitions::GetTechnologyDefinitions();
    for (int i = 0; i < CountOf(definitions); ++i) {
        const auto tech = TechTypes(i);
        if (!techs.CanResearch(tech)) continue;
        choices.push_back({i, GetName(tech), 100 * techs.GetResearchCost(tech) - Hundredths(techs.GetResearchProgress(tech)),
                           IsEarly(definitions.At(static_cast<unsigned>(i))->GetEraType())});
    }
    return choices;
}

std::vector<Research> HeuristicView::Civics() const {
    std::vector<Research> choices;
    const auto& culture = m_player.GetCulture();
    const auto& definitions = Definitions::GetCivicDefinitions();
    for (int i = 0; i < CountOf(definitions); ++i) {
        const auto civic = CivicTypes(i);
        if (!culture.CanProgress(civic)) continue;
        choices.push_back({i, GetName(civic), 100 * culture.GetCultureCost(civic) - Hundredths(culture.GetCulturalProgress(civic)),
                           IsEarly(definitions.At(static_cast<unsigned>(i))->GetEraType())});
    }
    return choices;
}

std::vector<Government> HeuristicView::Governments() const {
    std::vector<Government> choices;
    const int count = CountOf(Definitions::GetGovernmentDefinitions());
    for (int i = 0; i < count; ++i)
        if (Allows(MakeCommand(Command::GOVERNMENT, 0, NONE, i)) && m_player.GetCulture().GetAnarchyTurns(GovernmentTypes(i)) == 0)
            choices.push_back({i, GetName(GovernmentTypes(i))});
    return choices;
}

std::optional<PolicyChoice> HeuristicView::Policies() const {
    const auto& culture = m_player.GetCulture();
    if (culture.GetNumPolicySlots() == 0 || culture.GetCostToUnlockPolicies() != 0) return std::nullopt;
    PolicyChoice choice;
    choice.maximum = static_cast<std::size_t>(culture.GetNumPolicySlots());
    for (int slot = 0; slot < culture.GetNumPolicySlots(); ++slot) {
        ++choice.slots[SlotKind(culture, slot)];
        if (culture.GetSlotPolicy(slot) != PolicyTypes(-1)) choice.current.insert(static_cast<int>(culture.GetSlotPolicy(slot)));
    }
    const auto& policies = Definitions::GetPolicyDefinitions();
    for (int i = 0; i < CountOf(policies); ++i) {
        const auto policy = PolicyTypes(i);
        if (!culture.IsPolicyUnlocked(policy) || culture.IsPolicyBanned(policy) || !culture.CanPolicyBeSlotted(policy, culture.GetCurrentGovernment()))
            continue;
        choice.cards.push_back({i, GetName(policy), ReadSlot(policies.At(static_cast<unsigned>(i))->GetGovernmentSlotType())});
    }
    return choice;
}

std::optional<std::vector<int>> HeuristicView::FitCards(const std::vector<int>& cards) const {
    const auto& culture = m_player.GetCulture();
    const auto& policies = Definitions::GetPolicyDefinitions();
    std::vector<int> places(cards.size(), NONE);
    std::set<int> taken;
    // Slots for one kind of card first, then those for any card.
    for (const bool any : {false, true})
        for (std::size_t i = 0; i < cards.size(); ++i) {
            const int kind = any ? 3 : ReadSlot(policies.At(static_cast<unsigned>(cards[i]))->GetGovernmentSlotType());
            for (int slot = 0; slot < culture.GetNumPolicySlots() && places[i] == NONE; ++slot)
                if (SlotKind(culture, slot) == kind && taken.insert(slot).second) places[i] = slot;
        }
    if (std::count(places.begin(), places.end(), NONE)) return std::nullopt;
    return places;
}

bool HeuristicView::CanSetPolicies(const std::vector<int>& cards) const { return FitCards(cards).has_value(); }

const std::vector<HeuristicView::Choice>& HeuristicView::Choices(int name) const {
    using City::Operations::Build;
    const auto known = m_choices.find(name);
    if (known != m_choices.end()) return known->second;
    auto& choices = m_choices[name];
    const auto* city = FindCity(name);
    if (!city || city->GetOwner() != m_player.GetID()) return choices;
    const auto& queue = city->GetBuildQueue();
    auto& player = m_player;
    const auto add = [&](Item item, const City::Operations::Request& request) {
        choices.push_back({std::move(item), [&player, city, request] { Send(player, Messages::CityOperation(CityName(player, *city), request)); }});
    };
    const auto place = [&](auto type, const Item& item) {
        Around(city->GetLocation(), CITY_REACH, [&](int plot) {
            City::Operations::Request request;
            if (!Build::MakeRequest(type, WhereIs(plot), &request) || !CanBuild(queue, request)) return;
            Item placed = item;
            placed.plot = plot;
            add(placed, request);
        });
    };
    const auto consider = [&](auto type, const Item& item) {
        City::Operations::Request request;
        if (Build::MakeRequest(type, &request) && CanBuild(queue, request)) add(item, request);
    };

    for (int i = 0; i < CountOf(Definitions::GetUnitDefinitions()); ++i) {
        const auto type = UnitTypes(i);
        Item item;
        item.type = i;
        item.name = GetName(type);
        item.cost = 100 * queue.GetUnitProductionCost(type, MilitaryFormationTypes::STANDARD_MILITARY_FORMATION);
        item.spent = 100 * queue.GetProgress(type);
        item.turns = queue.GetTurnsLeft(type, MilitaryFormationTypes::STANDARD_MILITARY_FORMATION, FixedPoint(0));
        consider(type, item);
    }
    const auto& buildings = Definitions::GetBuildingDefinitions();
    for (int i = 0; i < CountOf(buildings); ++i) {
        const auto type = BuildingTypes(i);
        const auto& definition = *buildings.At(static_cast<unsigned>(i));
        Item item;
        item.type = i;
        item.name = GetName(type);
        item.kind = city->GetBuildings().HasBuilding(type) ? Item::REPAIR : definition.IsIsWonder() ? Item::WONDER : Item::BUILDING;
        item.cost = 100 * queue.GetBuildingProductionCost(type, FeatureTypes(-1), ResourceTypes(-1));
        item.spent = 100 * queue.GetProgress(type);
        if (definition.IsRequiresPlacement()) place(type, item);
        else consider(type, item);
    }
    const auto& districts = Definitions::GetDistrictDefinitions();
    for (int i = 0; i < CountOf(districts); ++i) {
        const auto type = DistrictTypes(i);
        Item item;
        item.kind = Item::DISTRICT;
        item.type = i;
        item.name = GetName(type);
        for (const auto& replaced : districts.At(static_cast<unsigned>(i))->GetReplacesCollection()) item.name = replaced->GetReplacesDistrictType();
        item.cost = 100 * queue.GetDistrictProductionCost(type, FeatureTypes(-1), ResourceTypes(-1));
        item.spent = 100 * queue.GetProgress(type);
        place(type, item);
    }
    for (int i = 0; i < CountOf(Definitions::GetProjectDefinitions()); ++i) {
        const auto type = ProjectTypes(i);
        Item item;
        item.kind = Item::PROJECT;
        item.type = i;
        item.name = GetName(type);
        item.cost = 100 * queue.GetProjectProductionCost(type);
        item.spent = 100 * queue.GetProgress(type);
        consider(type, item);
    }
    return choices;
}

std::vector<Item> HeuristicView::Production(int city) const {
    std::vector<Item> items;
    for (const auto& choice : Choices(city)) items.push_back(choice.item);
    return items;
}

std::vector<int> HeuristicView::Improvements(int plot) const {
    constexpr const char* ORDINARY[] = {
        "IMPROVEMENT_FARM", "IMPROVEMENT_MINE",       "IMPROVEMENT_QUARRY",        "IMPROVEMENT_PASTURE",
        "IMPROVEMENT_CAMP", "IMPROVEMENT_PLANTATION", "IMPROVEMENT_FISHING_BOATS", "IMPROVEMENT_LUMBER_MILL",
    };
    std::vector<int> improvements;
    const Tile& tile = m_facts.tiles[static_cast<std::size_t>(plot)];
    if (!tile.visible || tile.owner != m_facts.player || tile.city != NONE || tile.improvement != NONE || tile.district || tile.wonder)
        return improvements;
    const int count = CountOf(Definitions::GetImprovementDefinitions());
    for (const char* name : ORDINARY)
        for (int i = 0; i < count; ++i) {
            const auto type = ImprovementTypes(i);
            if (std::string(GetName(type)) == name && m_player.GetTechs().HasTechFor(type) && m_player.GetCulture().HasCivicsFor(type) &&
                World().GetImprovementBuilder().CanHaveImprovement(&PlotAt(plot), type, m_player.GetID(), false))
                improvements.push_back(i);
        }
    return improvements;
}

bool HeuristicView::IsReadyToWork(int unit) const {
    const auto own = m_facts.units.find(unit);
    return own != m_facts.units.end() && own->second.can_move && own->second.charges > 0;
}

std::vector<HeuristicView::Command> HeuristicView::Work(int unit) const {
    std::vector<Command> work;
    if (!IsReadyToWork(unit)) return work;
    const int plot = m_facts.units.at(unit).plot;
    const Command repair = MakeCommand(Command::REPAIR, unit, plot);
    if (Allows(repair)) work.push_back(repair);
    for (int i = 0; i < CountOf(Definitions::GetImprovementDefinitions()); ++i) {
        const Command improve = MakeCommand(Command::IMPROVE, unit, plot, i);
        if (Allows(improve)) work.push_back(improve);
    }
    return work;
}

std::vector<TradeRoute> HeuristicView::TradeRoutes() const {
    std::vector<TradeRoute> routes;
    const auto& trade = Trade::Manager::Get();
    int quest = 0;
    while (std::string(GetName(QuestTypes(quest))) != "QUEST_SEND_TRADE_ROUTE") ++quest;
    for (const auto& unit : m_facts.units) {
        if (!m_facts.unit_types.at(unit.second.type).can_trade || !unit.second.can_move) continue;
        const auto& place = PlotAt(unit.second.plot);
        if (!place.IsCity() || place.GetOwner() != m_player.GetID()) continue;
        const auto origin = place.GetCityAttributes().GetOwningCity();
        const auto consider = [&](int city, int plot, int owner) {
            if (plot == unit.second.plot || !Allows(MakeCommand(Command::TRADE, unit.first, NONE, city))) return;
            const Player::CityID destination(PlayerTypes(owner), IDType(m_memory.names[static_cast<std::size_t>(city)].second));
            TradeRoute route;
            route.trader = unit.first;
            route.city = city;
            const auto* path = trade.GetExistingPath(origin, destination);
            if (path) route.path.assign(path->begin(), path->end());
            if (route.path.empty()) route.path = {unit.second.plot, plot};
            for (int type = 0; type < static_cast<int>(YieldTypes::OLD_NUM_YIELD_TYPES); ++type)
                AddYield(route.income, type, Hundredths(trade.CalculateOriginYieldFromPotentialRoute(origin, destination, YieldTypes(type))));
            route.domestic = owner == m_facts.player;
            route.quest = !route.domestic && Quests::Manager::Get().HasActiveQuestFromPlayer(m_player.GetID(), PlayerTypes(owner), QuestTypes(quest));
            routes.push_back(route);
        };
        for (const auto& city : m_facts.cities) consider(city.first, city.second.plot, m_facts.player);
        for (const auto& city : m_facts.foreign_cities) consider(city.first, city.second.plot, city.second.owner);
    }
    return routes;
}

std::vector<TradeOrigin> HeuristicView::TradeOrigins() const {
    std::vector<TradeOrigin> origins;
    for (const auto& unit : m_facts.units)
        if (m_facts.unit_types.at(unit.second.type).can_trade)
            for (const auto& city : m_facts.cities)
                if (city.second.plot != unit.second.plot && Allows(MakeCommand(Command::CHANGE_ORIGIN, unit.first, NONE, city.first)))
                    origins.push_back({unit.first, city.first});
    return origins;
}

std::vector<HeuristicView::Command> HeuristicView::WarDeclarations(int player) const {
    std::vector<Command> wars;
    for (const int kind : {FORMAL, SURPRISE}) {
        const Command war = MakeCommand(Command::DECLARE_WAR, player, NONE, kind);
        if (Allows(war)) wars.push_back(war);
    }
    return wars;
}

bool HeuristicView::Denounce(int player) const {
    const auto enemy = PlayerTypes(player);
    const auto& diplomacy = m_player.GetDiplomacy();
    if (!Context::Globals::GetPlayer(enemy).IsMajor() || diplomacy.HasDenounced(enemy)) return false;
    if (!diplomacy.IsDiplomaticActionValid(AI::DiplomaticActions::DIPLOACTION_DENOUNCE, enemy, false, false, false, nullptr, true)) return false;
    Act(m_player, Diplomacy::Action::SetDenounced::Create(m_player.GetID(), enemy, true, nullptr));
    return true;
}

std::vector<HeuristicView::Command> HeuristicView::PeaceOrders(int player) const {
    std::vector<Command> orders;
    if (m_offers.count({player, m_facts.player})) orders.push_back(MakeCommand(Command::MAKE_PEACE, player, NONE, player));
    if (!m_offers.count({m_facts.player, player})) orders.push_back(MakeCommand(Command::MAKE_PEACE, player));
    return orders;
}

} // namespace Play
