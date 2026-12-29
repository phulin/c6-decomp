// The native game behind the map scripts. Game goes through the same GameCore
// calls as the Lua bindings. Rules come from the gameplay database, which
// GameInfo reads too, so rows keep their order.

#include "Host/Scripting/Maps/HavokScript.hpp"
#include "Host/Scripting/Maps/Pangaea.hpp"

#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantVector.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Fractal_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Area_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Area_Container.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Map_Generator.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

#include <set>
#include <utility>

namespace Host::Scripting::Maps {

namespace {

using GameCore::Context::Globals;
using Plot = GameCore::Map::Plot::Instance;

class NativeFractal final : public Fractal {
public:
    GameCore::Fractal::Instance fractal;

    int Height(int x, int y) override { return fractal.GetHeight(x, y); }
    int HeightFromPercent(int percent) override { return fractal.GetHeightFromPercent(percent); }
    void BuildRidges(int count, int flags, int ridgeWeight, int fractalWeight) override {
        fractal.RidgeBuilder(GameCore::Map::Generator::GetRandom(), count, flags, ridgeWeight, fractalWeight);
    }
};

class NativeGame final : public Game {
public:
    NativeGame()
        : map_(*Globals::EditMap()), terrain_(map_.GetTerrainBuilder()),
          food_(Yield("YIELD_FOOD")), production_(Yield("YIELD_PRODUCTION")) {}

    int Random(int maximum, const char* reason) override {
        return GameCore::Map::Generator::GetRandom().Get(static_cast<unsigned short>(maximum), reason);
    }
    // The Lua flag table only keeps the two wrap flags.
    int FractalFlags() const override { return terrain_.GetFractalFlags() & 3; }
    std::unique_ptr<Fractal> CreateFractal(
        int width, int height, int grain, int flags, Fractal* rifts, int xExponent, int yExponent) override {
        auto created = std::make_unique<NativeFractal>();
        created->fractal.Initialize(width, height, grain, GameCore::Map::Generator::GetRandom(), flags,
                                    rifts ? &static_cast<NativeFractal*>(rifts)->fractal : nullptr,
                                    xExponent, yExponent);
        return created;
    }

    bool Is(int plot, Maps::Is property) const override {
        const Plot& p = At(plot);
        switch (property) {
        case Is::Water: return p.IsWater();
        case Is::Lake: return p.IsLake();
        case Is::Hills: return p.IsHills();
        case Is::Mountain: return p.IsMountain();
        case Is::Impassable: return p.IsImpassable();
        case Is::NaturalWonder: return p.IsNaturalWonder();
        case Is::River: return p.IsRiver();
        case Is::RiverAdjacent: return p.IsRiverAdjacent();
        case Is::CoastalLand: return p.IsCoastalLand(0); // A missing Lua argument is 0.
        case Is::FreshWater: return p.IsFreshWater();
        case Is::StartingPlot: return p.IsStartingPlot();
        case Is::NEOfRiver: return p.IsNEOfRiver();
        case Is::WOfRiver: return p.IsWOfRiver();
        case Is::NWOfRiver: return p.IsNWOfRiver();
        case Is::NEOfCliff: return p.IsNEOfCliff();
        case Is::WOfCliff: return p.IsWOfCliff();
        case Is::NWOfCliff: return p.IsNWOfCliff();
        }
        return false;
    }

    int Get(int plot, Value value) const override {
        const Plot& p = At(plot);
        switch (value) {
        case Value::Terrain: return int(p.GetTerrainType());
        case Value::Feature: return int(p.GetFeatureType());
        case Value::Continent: return int(p.GetContinentType());
        case Value::Resource: return int(p.GetResourceType());
        case Value::ResourceHash: {
            const int type = int(p.GetResourceType());
            if (type == None) return None;
            return int(GameCore::Definitions::GetResourceDefinitions().Find(unsigned(type))->GetTypeHash());
        }
        case Value::ResourceCount: return p.GetResourceCount();
        case Value::Improvement: return int(p.GetImprovementType());
        case Value::Food: return p.GetYield(food_, GameCore::PlayerTypes(None), true);
        case Value::Production: return p.GetYield(production_, GameCore::PlayerTypes(None), true);
        }
        return None;
    }

    int Adjacent(int x, int y, int direction) const override {
        return Index(map_.GetAdjacentPlot(x, y, GameCore::DirectionTypes(direction)));
    }
    int PlotXY(int x, int y, int dx, int dy) const override {
        return Index(map_.GetPlotFromDelta(GameCore::PlotCoord(x, y), dx, dy));
    }
    int PlotXYInRange(int x, int y, int dx, int dy, int range) const override {
        return Index(map_.GetPlotFromDeltaWithRangeCheck(GameCore::PlotCoord(x, y), dx, dy, range));
    }
    int Distance(int first, int second) const override { return map_.GetPlotDistance(first, second); }
    bool FindWater(int plot, int range, bool fresh) const override {
        return map_.FindWater(Edit(plot), range, fresh);
    }
    bool FindSecondContinent(int plot, int range) const override {
        return map_.FindSecondContinent(Edit(plot), range);
    }
    std::vector<int> ContinentsInUse() const override {
        std::vector<int> continents;
        const int count = GameCore::Definitions::GetContinentDefinitions().GetCount();
        for (int i = 0; i < count; ++i)
            if (map_.GetContinentInUse(GameCore::ContinentTypes(i))) continents.push_back(i);
        return continents;
    }
    std::vector<int> ContinentPlots(int continent) const override {
        std::vector<int> plots;
        for (int i = 0; i < map_.GetPlotCount(); ++i)
            if (int(At(i).GetContinentType()) == continent) plots.push_back(i);
        return plots;
    }
    Area AreaOf(int plot) const override { return Describe(At(plot).GetArea()); }
    Area BiggestLandArea() const override { return Describe(map_.GetAreas().FindBiggestArea(false)); }
    void RecalculateAreas() override { map_.GetAreaBuilder().Recalculate(); }

    void SetTerrain(int plot, int terrain) override {
        terrain_.SetTerrainType(Edit(plot), GameCore::TerrainTypes(terrain));
    }
    void SetFeature(int plot, int feature) override {
        terrain_.SetFeatureType(Edit(plot), GameCore::FeatureTypes(feature), GameCore::DirectionTypes(None));
    }
    void SetMultiPlotFeature(const std::vector<int>& plots, int feature) override {
        GameCore::Map::Terrain::PlotIndexArray indices;
        for (const int plot : plots) indices.push_back(plot);
        terrain_.SetMultiTiledFeatureType(
            indices, GameCore::Map::Terrain::Builder::FeatureParam(GameCore::FeatureTypes(feature)));
    }
    bool CanHaveFeature(int plot, int feature, bool checkMultiTiled) const override {
        GameCore::Map::Terrain::Builder::FeatureCheckOptions options;
        options.eCheckMultiTiled = checkMultiTiled;
        return terrain_.CanHaveFeature(&At(plot), GameCore::Map::Terrain::Builder::FeatureParam(
            GameCore::FeatureTypes(feature), GameCore::DirectionTypes(None)), options);
    }
    int AdjacentFeatureCount(int plot, int feature) const override {
        if (feature == None) return 0;
        return CountAdjacent(plot, [feature](const Plot& p) { return int(p.GetFeatureType()) == feature ? 1 : 0; });
    }
    int InlandCorner(int plot) const override { return Index(terrain_.GetInlandCorner(&At(plot))); }
    void SetRiver(int plot, Edge edge, int flow, int river) override {
        const auto direction = GameCore::FlowDirectionTypes(flow);
        GameCore::DirectionTypes side = GameCore::DirectionTypes(None);
        switch (edge) {
        case Edge::NEOf:
            terrain_.SetNEOfRiver(Edit(plot), true, direction);
            side = GameCore::DirectionTypes(SouthWest);
            break;
        case Edge::WOf:
            terrain_.SetWOfRiver(Edit(plot), true, direction);
            side = GameCore::DirectionTypes(East);
            break;
        case Edge::NWOf:
            terrain_.SetNWOfRiver(Edit(plot), true, direction);
            side = GameCore::DirectionTypes(SouthEast);
            break;
        }
        auto& rivers = GameCore::Map::River::Manager::Edit();
        if (rivers.AddRiver(river)) rivers.AddRiverEdge(plot, side, river);
    }
    void SetCliff(int plot, Edge edge) override {
        switch (edge) {
        case Edge::NEOf: terrain_.SetNEOfCliff(Edit(plot), true); break;
        case Edge::WOf: terrain_.SetWOfCliff(Edit(plot), true); break;
        case Edge::NWOf: terrain_.SetNWOfCliff(Edit(plot), true); break;
        }
    }
    void GenerateFloodplains(bool riversStartInland, int minimum, int maximum) override {
        GameCore::Map::River::Manager::Edit().GenerateFloodplains(riversStartInland, minimum, maximum, nullptr);
    }
    void AddIce(int plot, int randomEvent) override {
        GameCore::Map::Feature::Manager::Edit().AddIce(plot, GameCore::RandomEventTypes(randomEvent));
    }
    void AddCoastalLowland(int plot, int elevation) override {
        GameCore::Map::Terrain::Manager::Edit().EditCoastalLowlands().AddCoastalLowland(
            plot, GameCore::CoastalLowlandTypes(elevation));
    }
    void AnalyzeChokepoints() override { terrain_.AnalyzeChokepoints(); }
    void StampContinents() override { terrain_.StampContinents(); }

    bool CanHaveResource(int plot, int resourceHash) const override {
        const auto* row = GameCore::Definitions::GetResourceDefinitions().Find(unsigned(resourceHash));
        return row && map_.GetResourceBuilder().CanHaveResource(
            &At(plot), GameCore::ResourceTypes(row->GetCollectionIndex()), false);
    }
    void SetResource(int plot, int resourceHash, int count) override {
        const auto resource = GameCore::Types::GetIndex(GameCore::ResourceTypes(resourceHash));
        map_.GetResourceBuilder().SetResourceType(Edit(plot), resource, int(resource) == None ? 0 : count);
    }
    void RemoveResource(int plot) override { SetResource(plot, None, 0); }
    int AdjacentResourceCount(int plot) const override {
        return CountAdjacent(plot, [](const Plot& p) { return p.GetResourceCount(); });
    }
    bool CanHaveImprovement(int plot, int improvement, int player) const override {
        return map_.GetImprovementBuilder().CanHaveImprovement(
            &At(plot), GameCore::ImprovementTypes(improvement), GameCore::PlayerTypes(player), false);
    }
    void SetImprovement(int plot, int improvement, int player) override {
        map_.GetImprovementBuilder().SetImprovementType(
            Edit(plot), GameCore::ImprovementTypes(improvement), GameCore::PlayerTypes(player),
            GameCore::DirectionTypes(None), false);
    }

    void DivideIntoMajorRegions(int civs, int majorFertility, int minorFertility, bool largestLandmass) override {
        Starts().DivideMapIntoMajorRegions(civs, unsigned(majorFertility), unsigned(minorFertility), largestLandmass);
    }
    void DivideIntoMinorRegions(int civs) override { Starts().DivideMapIntoMinorRegions(civs); }
    std::optional<std::vector<int>> MajorStartPlots(int region) const override {
        return RegionPlots(Starts().GetMajorStartRegions(), region);
    }
    std::optional<std::vector<int>> MinorStartPlots(int region) const override {
        return RegionPlots(Starts().GetMinorStartRegions(), region);
    }
    int MinorStartCount() const override { return int(Starts().GetMinorStartRegions().size()); }
    void MarkMajorRegionUsed(int region) override { Starts().MarkMajorRegionUsed(region); }
    int Fertility(int plot, int major, bool checkOthers) const override {
        return int(Starts().GetPlotFertility(&At(plot), major, checkOthers));
    }
    int OceanStartCandidates(bool waterMap) const override { return Starts().GetTotalOceanStartCandidates(waterMap); }
    int PlaceOceanStarts(bool waterMap, int civs, const std::vector<int>& landStarts) override {
        eastl::vector<int, eastl::allocator> plots;
        for (const int plot : landStarts) plots.push_back(plot);
        return Starts().PlaceOceanStartCivs(waterMap, civs, plots);
    }
    int OceanStartPlot(int index) const override { return Starts().GetOceanStartTile(index); }

    std::vector<int> AliveMajors() const override { return Ids(Players().GetAliveMajorIDs()); }
    std::vector<int> AliveMinors() const override { return Ids(Players().GetAliveMinorIDs()); }
    int EverAliveCount() const override { return Players().GetWasEverAliveCount(); }
    bool WasEverAlive(int player) const override {
        const auto id = GameCore::PlayerTypes(player);
        return Players().IsValid(id) && Players().GetPlayer(id).WasEverAlive();
    }
    std::string Civilization(int player) const override {
        const char* name = PlayerConfiguration(player).GetCivilizationTypeName(false);
        return name ? name : "";
    }
    bool StartsInOcean(int player) const override {
        const char* leader = PlayerConfiguration(player).GetLeaderTypeName(false);
        return leader && oceanLeaders_.count(leader) != 0;
    }
    int StartingPlot(int player) const override {
        return Index(map_.GetPlot(EditPlayer(player).GetStartingValues().GetLocation()));
    }
    void SetStartingPlot(int player, int plot) override {
        auto& instance = EditPlayer(player);
        instance.EditStartingValues().SetLocation(instance, At(plot).GetLocation());
    }

    std::set<std::string> oceanLeaders_;

private:
    static GameCore::YieldTypes Yield(const char* type) {
        const auto* row = GameCore::Definitions::GetYieldDefinitions().Find(type);
        return GameCore::YieldTypes(row ? row->GetCollectionIndex() : None);
    }
    const Plot& At(int plot) const { return *map_.GetPlot(plot); }
    Plot* Edit(int plot) const { return map_.EditPlot(plot); }
    static int Index(const Plot* plot) { return plot ? plot->GetIndex() : None; }
    static Area Describe(const GameCore::Map::Area::Instance* area) {
        if (!area) throw ScriptError{"the map has no land area"};
        return {area->GetPlotCount(), area->GetRiverEdgeCount(), area->HasNoFlatCoast()};
    }
    template<class Count>
    int CountAdjacent(int plot, Count count) const {
        int total = 0;
        const auto location = At(plot).GetLocation();
        for (int direction = 0; direction < DirectionCount; ++direction)
            if (const Plot* adjacent = map_.GetAdjacentPlot(location, GameCore::DirectionTypes(direction)))
                total += count(*adjacent);
        return total;
    }
    GameCore::Map::StartPositioner& Starts() const { return map_.GetStartPositioner(); }
    static GameCore::Player::Manager& Players() { return GameCore::Player::Manager::GetInstance(); }
    static GameCore::Player::Instance& EditPlayer(int player) {
        return Players().EditPlayer(GameCore::PlayerTypes(player));
    }
    static const GameCore::Configuration::Player::Instance& PlayerConfiguration(int player) {
        return Globals::GetContext()->GetConfiguration().GetPlayerConfiguration(unsigned(player));
    }
    template<class List>
    static std::vector<int> Ids(const List& list) {
        std::vector<int> ids;
        for (const auto player : list) ids.push_back(int(player));
        return ids;
    }
    template<class Regions>
    std::optional<std::vector<int>> RegionPlots(const Regions& regions, int region) const {
        if (region >= int(regions.size())) return std::nullopt;
        const auto& start = regions[region];
        const auto bounds = start.GetBoundaries();
        std::vector<int> plots;
        for (int y = bounds.m_iSouthEdge; y <= bounds.m_iNorthEdge; ++y) {
            for (int x = bounds.m_iWestEdge; x <= bounds.m_iEastEdge; ++x) {
                const Plot* plot = map_.GetPlot(x, y);
                if (plot->GetContinentType() == start.GetContinentType()
                    && plot->GetLandmass()->GetID() == start.GetLandmassID())
                    plots.push_back(plot->GetIndex());
            }
        }
        return plots;
    }

    GameCore::Map::Instance& map_;
    GameCore::Map::Terrain::Builder& terrain_;
    const GameCore::YieldTypes food_;
    const GameCore::YieldTypes production_;
};

// Runs a query on the gameplay database and visits each row.
template<class Visit>
void ForEachRow(const char* sql, Visit visit) {
    Database::QueryPtr query(Globals::GetGameplayDatabase()->Query(sql, -1));
    if (!query) throw ScriptError{"a map script query failed"};
    while (query->Step()) visit(*query);
}

std::string Text(Database::IDatabaseQuery1& row, int column) {
    const char* text = row.GetText(column);
    return text ? text : "";
}

ResourceClass ParseClass(const std::string& name) {
    if (name == "RESOURCECLASS_BONUS") return ResourceClass::Bonus;
    if (name == "RESOURCECLASS_LUXURY") return ResourceClass::Luxury;
    if (name == "RESOURCECLASS_STRATEGIC") return ResourceClass::Strategic;
    if (name == "RESOURCECLASS_ARTIFACT") return ResourceClass::Artifact;
    if (name == "RESOURCECLASS_LEY_LINE") return ResourceClass::LeyLine;
    return ResourceClass::Other;
}

// A GameInfo row's Index is its rowid less one, and nullable integers read
// as -1 when NULL.
void ReadRows(Rules& rules) {
    using Row = Database::IDatabaseQuery1;
    ForEachRow("select TerrainType from Terrains order by rowid",
               [&](Row& row) { rules.terrains.push_back(Text(row, 0)); });
    ForEachRow("select FeatureType, NaturalWonder, Lake, CustomPlacement from Features order by rowid",
               [&](Row& row) {
                   rules.features.push_back({Text(row, 0), row.GetInt(1) != 0, row.GetInt(2) != 0, Text(row, 3)});
               });
    ForEachRow(
        "select r.ResourceType, t.Hash, r.ResourceClassType, r.Frequency, r.SeaFrequency, r.RevealedEra,"
        " (select count(*) from TypeTags g where g.Type = r.ResourceType and g.Tag = 'CLASS_FOOD'),"
        " (select count(*) from TypeTags g where g.Type = r.ResourceType and g.Tag = 'CLASS_PRODUCTION')"
        " from Resources r join Types t on t.Type = r.ResourceType order by r.rowid",
        [&](Row& row) {
            rules.resources.push_back({Text(row, 0), row.GetInt(1), ParseClass(Text(row, 2)), row.GetInt(3),
                                       row.GetInt(4), row.GetInt(5), row.GetInt(6), row.GetInt(7)});
        });
    ForEachRow("select count(*) from TypeTags where Type in (select ResourceType from Resources)",
               [&](Row& row) { rules.resourceTags = row.GetInt(0); });
    ForEachRow("select Goody, ifnull(TilesPerGoody, -1), ifnull(GoodyRange, -1) from Improvements order by rowid",
               [&](Row& row) {
                   const auto optional = [](int value) {
                       return value == None ? std::nullopt : std::optional<int>(value);
                   };
                   rules.improvements.push_back(
                       {row.GetInt(0) != 0, optional(row.GetInt(1)), optional(row.GetInt(2))});
               });
    ForEachRow("select DefaultPlayers, Continents, NumNaturalWonders from Maps order by rowid",
               [&](Row& row) { rules.maps.push_back({row.GetInt(0), row.GetInt(1), row.GetInt(2)}); });

    const auto seaResources = [](const char* sql, std::vector<Rules::SeaResources>& rows) {
        ForEachRow(sql, [&](Row& row) {
            Rules::SeaResources counts{row.GetInt(0), {}};
            for (int i = 0; i < 6; ++i) counts.count[i] = row.GetInt(i + 1);
            rows.push_back(counts);
        });
    };
    seaResources("select MapArgument, Duel, Tiny, Small, Standard, Large, Huge from Resource_SeaLuxuries"
                 " order by rowid", rules.seaLuxuries);
    seaResources("select MapArgument, Duel, Tiny, Small, Standard, Large, Huge from Resource_SeaStrategics"
                 " order by rowid", rules.seaStrategics);
    ForEachRow("select Continents, Scarce, Average, Plentiful, PercentAdjusted from Resource_Distribution"
               " order by rowid",
               [&](Row& row) {
                   rules.distributions.push_back(
                       {row.GetInt(0), row.GetInt(1), row.GetInt(2), row.GetInt(3), row.GetInt(4)});
               });

    // -2 is Missing, for a target with no row of its own.
    const auto biases = [](const char* sql, std::vector<Rules::StartBias>& rows) {
        ForEachRow(sql, [&](Row& row) { rows.push_back({Text(row, 0), row.GetInt(1), row.GetInt(2)}); });
    };
    biases("select b.CivilizationType, ifnull(r.rowid - 1, -2), b.Tier from StartBiasResources b"
           " left join Resources r on r.ResourceType = b.ResourceType order by b.rowid", rules.resourceBiases);
    biases("select b.CivilizationType, ifnull(f.rowid - 1, -2), b.Tier from StartBiasFeatures b"
           " left join Features f on f.FeatureType = b.FeatureType order by b.rowid", rules.featureBiases);
    biases("select b.CivilizationType, ifnull(t.rowid - 1, -2), b.Tier from StartBiasTerrains b"
           " left join Terrains t on t.TerrainType = b.TerrainType order by b.rowid", rules.terrainBiases);
    biases("select CivilizationType, -2, Tier from StartBiasRivers order by rowid", rules.riverBiases);

    ForEachRow("select rowid - 1, IceLoss from RandomEvents where EffectOperatorType = 'SEA_LEVEL' order by rowid",
               [&](Row& row) { rules.seaLevelEvents.push_back({row.GetInt(0), row.GetInt(1)}); });
}

void ReadParameters(Rules::Parameters& parameters) {
    const std::pair<const char*, int*> names[] = {
        {"RIVER_SOURCE_RANGE_DEFAULT", &parameters.riverSourceRange},
        {"RIVER_PLOTS_PER_EDGE", &parameters.riverPlotsPerEdge},
        {"LAKE_PLOT_RANDOM", &parameters.lakePlotRandom},
        {"ICE_TILES_PERCENT", &parameters.iceTilesPercent},
        {"CLIMATE_CHANGE_PERCENT_COASTAL_LOWLANDS", &parameters.coastalLowlandsPercent},
        {"START_DISTANCE_MINOR_NATURAL_WONDER", &parameters.minorNaturalWonderDistance},
        {"START_DISTANCE_MAJOR_NATURAL_WONDER", &parameters.majorNaturalWonderDistance},
        {"START_DISTANCE_MAJOR_CIVILIZATION", &parameters.majorDistance},
        {"START_DISTANCE_RANGE_MAJOR", &parameters.majorDistanceRange},
        {"START_DISTANCE_MINOR_MAJOR_CIVILIZATION", &parameters.minorMajorDistance},
        {"START_DISTANCE_MINOR_CIVILIZATION_START", &parameters.minorDistance},
        {"START_FERTILITY_WEIGHT_CONTINENTAL_DIVIDE", &parameters.continentalDivideWeight},
        {"START_FERTILITY_WEIGHT_LUXURY", &parameters.luxuryWeight},
        {"START_FERTILITY_WEIGHT_BONUS", &parameters.bonusWeight},
        {"START_LEGENDARY_BONUS_QUANTITY", &parameters.legendaryBonus},
        {"START_LEGENDARY_LUXURY_QUANTITY", &parameters.legendaryLuxury},
    };
    ForEachRow("select Name, Value from GlobalParameters", [&](Database::IDatabaseQuery1& row) {
        const std::string name = Text(row, 0);
        for (const auto& parameter : names)
            if (name == parameter.first) *parameter.second = row.GetInt(1);
    });
}

template<class Map>
const Data::TypedVariant* FindValue(const Map& values, const char* name) {
    return values.FindVariant(GameCore::Utilities::MakeHash(name));
}

template<class Map>
std::optional<int> FindInt(const Map& values, const char* name) {
    const auto* value = FindValue(values, name);
    return value ? std::optional<int>(int(*value)) : std::nullopt;
}

void ReadConfiguration(Rules::Configuration& configuration) {
    const auto& game = Globals::GetContext()->GetConfiguration();
    const auto& map = game.GetMapConfiguration().GetValues();
    configuration.temperature = FindInt(map, "temperature");
    configuration.worldAge = FindInt(map, "world_age");
    configuration.seaLevel = FindInt(map, "sea_level");
    configuration.rainfall = FindInt(map, "rainfall");
    configuration.resources = FindInt(map, "resources");
    configuration.start = FindInt(map, "start");

    // Lua compares this with true, which a number never equals.
    const auto* noGoodyHuts = FindValue(game.GetGameValues(), "GAME_NO_GOODY_HUTS");
    configuration.noGoodyHuts = noGoodyHuts && noGoodyHuts->GetType() == Data::VariantValueType::dvt_Bool
        && bool(*noGoodyHuts);
    if (const auto* value = FindValue(game.GetGameValues(), "EXCLUDE_NATURAL_WONDERS")) {
        if (const auto* list = static_cast<const Data::TypedVariantVector*>(*value)) {
            for (unsigned i = 0; i < list->GetSize(); ++i)
                if (const char* type = *list->GetVariant(i)) configuration.excludedNaturalWonders.push_back(type);
        }
    }
}

Rules ReadRules() {
    Rules rules;
    const auto& map = *Globals::GetMap();
    rules.width = map.GetGridWidth();
    rules.height = map.GetGridHeight();
    rules.mapSize = int(map.GetMapSize());
    rules.megadisasters = GameCore::Game::Capabilities::Manager::Get().HasCapability("CAPABILITY_MEGADISASTERS");
    ReadRows(rules);
    ReadParameters(rules.parameters);
    ReadConfiguration(rules.configuration);
    const int era = int(Globals::GetContext()->GetConfiguration().GetStartEra());
    ForEachRow("select e.ChronologyIndex, t.Hash from Eras e join Types t on t.Type = e.EraType", [&](Database::IDatabaseQuery1& row) {
        if (row.GetInt(1) == era) rules.startEra = row.GetInt(0);
    });
    return rules;
}

} // namespace

bool GenerateNativePangaea() {
    try {
        const Rules rules = ReadRules();
        NativeGame game;
        ForEachRow("select LeaderType from Leaders_XP2 where OceanStart",
                   [&](Database::IDatabaseQuery1& row) { game.oceanLeaders_.insert(Text(row, 0)); });
        return GeneratePangaea(game, rules);
    } catch (const ScriptError&) {
        return false;
    }
}

} // namespace Host::Scripting::Maps
