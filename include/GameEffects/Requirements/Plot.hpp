#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Rules/Appeal/Instance.hpp"

#include <optional>
#include <span>

namespace Simulation { struct BuildingDefinition; }
namespace GameCore::Tag { struct Repository; }
namespace Simulation { struct DistrictWork; }
namespace GameEffects::Objects { struct PlotYields; }
namespace GameEffects { class RequirementSystem; }
namespace GameCore::Map::Terrain { struct Builder; }
namespace GameCore::Unit { struct Instance; }
namespace Simulation::UnitUpgrade { struct Territory; }

namespace Simulation::Requirements {

struct CitySignals;
}

namespace GameCore::Rules::Districts::Shared { struct Instance; }

namespace Simulation::Requirements {
struct RelationQueries;

struct PlotArguments {
    std::int32_t min_range_q8 = 256, max_range_q8 = 256;
    std::int32_t terrain = -1, feature = -1;
    std::uint32_t terrain_class = 0;
    std::string tag{};
    std::string resource_class{};
    std::vector<std::int32_t> resources{};
    std::int32_t improvement = -1;
    std::int32_t district = -1, building = -1;
    bool exact_match = false, must_be_functioning = true;
    std::int32_t unit_type = -1, layer_q8 = 0;
    std::optional<bool> include_center{};
    bool same_owner = false;
    std::int32_t earliest_era = -1, latest_era = -1;
};

struct PlotConditions {
    GameCore::Map::Terrain::Builder& terrain;
    Appeal::PlotQueries subject;
    std::span<const std::uint32_t> terrain_classes{};
    const GameCore::Tag::Repository* tags = nullptr;
    std::function<PlotArguments(const Parameters&)> arguments{};
    Signal<const GameCore::Map::IInstance::Plot*, std::int32_t> placed{}, removed{};

    using Plot = GameCore::Map::IInstance::Plot;
    using Int = std::int32_t;
    std::function<Int(const Object&)> player{};
    std::function<const GameEffects::Objects::PlotYields*(const Object&)> plot_yields{};
    std::function<bool(const Object&)> has_plot{}, fixed_location{};
    Signal<const Plot*> harvested{}, annexed{}, owner_visibility{};
    Signal<Int> tile_visibility{};
    Signal<const Plot*, Int> constructed{}, pillaged{}, repaired{};
    Signal<const Plot*, Int, Int> destroyed{}; // Plot, player, improvement.

    const GameCore::Rules::Districts::Shared::Instance* district_rules = nullptr;
    std::function<Int(const Object&)> city_owner{};
    std::function<PlotCoord(const Object&)> location{};
    bool district_tag_functioning = false; // Native instance byte at +0xb8, outside argument processing.
    Signal<Int, Int> building_constructed{}, building_destroyed{}, building_pillage{}; // City owner, type.
    Signal<const DistrictWork&> district_constructed{}, district_destroyed{}, district_pillaged{}, district_repaired{};

    using Unit = GameCore::Unit::Instance;
    std::function<const Unit*(const Object&)> unit{};
    const UnitUpgrade::Territory* territory = nullptr;
    RelationQueries* relations = nullptr;
    Signal<const Unit&, PlotCoord, PlotCoord> unit_moved{};
    CitySignals* city_signals = nullptr;
    std::span<const BuildingDefinition> buildings{};

    bool HasPlot(const Object&) const;
    PlotCoord Location(const Object&) const;
    bool Fixed(const Object&) const;
    bool SameUnit(const Object&, const Unit&) const;
    bool RegisterUnitPlot(GameEffects::RequirementSystem&, std::uint32_t type, std::string_view name);
    bool SubjectAt(const Object&, const Plot*) const;
    bool Register(GameEffects::RequirementSystem&, std::uint32_t type, std::string_view name);
};

struct PlotSubscriptions {
    std::vector<Unsubscribe> handles{};
    ~PlotSubscriptions();
    void Clear();
    void Improvements(PlotConditions&, Signal<const GameCore::Map::IInstance::Plot*, std::int32_t>::Callback constructed,
        Signal<const GameCore::Map::IInstance::Plot*, std::int32_t, std::int32_t>::Callback destroyed,
        Signal<const GameCore::Map::IInstance::Plot*, std::int32_t>::Callback pillaged,
        Signal<const GameCore::Map::IInstance::Plot*, std::int32_t>::Callback repaired = {});
};

// Shared simulator bindings carry no virtual slots in the requirement hierarchy.
class PlotBindings {
protected:
    explicit PlotBindings(PlotConditions& data) : data_(data) {}
    using Plot = GameCore::Map::IInstance::Plot;
    using Int = std::int32_t;
    using Hash = std::uint32_t;
    PlotConditions& data_;
    PlotArguments Arguments(const Parameters&) const;
    const PlotYield::Plot& Tile(const Plot&) const;
    const GameCore::AI::ValueManager& Definitions() const;
    bool Shallow(const Plot&) const;
    bool MutableFeature(Int feature) const;
    void DisconnectFeature();
    void WatchFeature(Signal<const Plot*, Int>::Callback callback);
    Unsubscribe placed_{}, removed_{};
    PlotSubscriptions events_{};
    const GameCore::Definition::Resource* ResourceAt(const Plot*) const;
    const DistrictWork* DistrictAt(const Plot*) const;
    const GameCore::Rules::Districts::Shared::Instance& Districts() const;
    void WatchDistricts(bool functioning, Signal<const DistrictWork&>::Callback constructed,
                        Signal<const DistrictWork&>::Callback changed);
    void RefreshWonder(GameEffects::Requirements::SimpleRequirement&, Int owner, Int building);
};

class PlotLeaf : public GameEffects::Requirements::PlotRequirement, protected PlotBindings {
public:
    explicit PlotLeaf(PlotConditions& data) : GameEffects::Requirements::PlotRequirement(data.subject), PlotBindings(data) {}
    ~PlotLeaf() override;
protected:
    void RefreshPlot(const Plot*);
    void RefreshPlayer(Int);
    void RefreshDistrict(const DistrictWork&);
};

}

namespace GameEffects::Requirements {

class AdjacentPlotRequirement : public PlotRequirement, protected Simulation::Requirements::PlotBindings {
public:
    explicit AdjacentPlotRequirement(Simulation::Requirements::PlotConditions&);
    ~AdjacentPlotRequirement() override;
    bool PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters&) override;
    virtual bool AdjacentPlotRequirement_OnInitialize(const Simulation::Requirements::Parameters&);
    GameEffects::RequirementState TestPlot(const Plot*) override;
    virtual GameEffects::RequirementState TestAdjacentPlot(const Plot* center, const Plot* neighbor) = 0;
private:
    std::uint8_t minimum_ = 1, maximum_ = 1;
};

struct PlotAdjacentFeatureTypeMatches final : AdjacentPlotRequirement {
    // Linux XP2 RVA 0x253a360
    explicit PlotAdjacentFeatureTypeMatches(Simulation::Requirements::PlotConditions& data) : AdjacentPlotRequirement(data) {}
    ~PlotAdjacentFeatureTypeMatches() override;
    static std::string_view GetTypeName();
    bool AdjacentPlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) override;
    void OnFeaturePlacedOrRemoved(Int feature);
    GameEffects::RequirementState TestAdjacentPlot(const Plot*, const Plot* plot) override;
private:
    Int feature_ = -1;
    bool mutable_ = true;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

struct PlotAdjacentToCoast final : AdjacentPlotRequirement {
    explicit PlotAdjacentToCoast(Simulation::Requirements::PlotConditions&);
    ~PlotAdjacentToCoast() override;
    static std::string_view GetTypeName();
    GameEffects::RequirementState TestAdjacentPlot(const Plot*, const Plot* plot) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

struct PlotAdjacentToLake final : AdjacentPlotRequirement {
    explicit PlotAdjacentToLake(Simulation::Requirements::PlotConditions&);
    ~PlotAdjacentToLake() override;
    static std::string_view GetTypeName();
    GameEffects::RequirementState TestAdjacentPlot(const Plot*, const Plot* plot) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

struct PlotAdjacentToMountain final : AdjacentPlotRequirement {
    explicit PlotAdjacentToMountain(Simulation::Requirements::PlotConditions&);
    ~PlotAdjacentToMountain() override;
    static std::string_view GetTypeName();
    GameEffects::RequirementState TestAdjacentPlot(const Plot*, const Plot* plot) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

struct PlotAdjacentToNaturalWonder final : AdjacentPlotRequirement {
    explicit PlotAdjacentToNaturalWonder(Simulation::Requirements::PlotConditions&);
    ~PlotAdjacentToNaturalWonder() override;
    static std::string_view GetTypeName();
    GameEffects::RequirementState TestAdjacentPlot(const Plot*, const Plot* plot) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2435400
struct PlotAdjacentToRiver final : Simulation::Requirements::PlotLeaf {
    using Simulation::Requirements::PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    GameEffects::RequirementState TestPlot(const Plot* plot) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x253fcb0
    static void Construct();
};

// Linux XP2 RVA 0x238ce70
// Linux XP2 RVA 0x238cf00
struct PlotFeatureTagMatches final : Simulation::Requirements::PlotLeaf {
    // Linux XP2 RVA 0x2541d10
    explicit PlotFeatureTagMatches(Simulation::Requirements::PlotConditions& data) : Simulation::Requirements::PlotLeaf(data) {}
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) override;
    void OnFeaturePlacedOrRemoved();
    GameEffects::RequirementState TestPlot(const Plot* plot) override;
private:
    std::string tag_;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x238d190
// Linux XP2 RVA 0x238d210
struct PlotFeatureTypeMatches final : Simulation::Requirements::PlotLeaf {
    // Linux XP2 RVA 0x2542570
    explicit PlotFeatureTypeMatches(Simulation::Requirements::PlotConditions& data) : Simulation::Requirements::PlotLeaf(data) {}
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) override;
    void OnFeaturePlacedOrRemoved(Int feature);
    GameEffects::RequirementState TestPlot(const Plot* plot) override;
private:
    Int feature_ = -1;
    bool mutable_ = true;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2435440
struct PlotIsCoast final : Simulation::Requirements::PlotLeaf {
    using Simulation::Requirements::PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    GameEffects::RequirementState TestPlot(const Plot* plot) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2545b80
    static void Construct();
};

// Linux XP2 RVA 0x2435460
struct PlotIsCoastalLand final : Simulation::Requirements::PlotLeaf {
    using Simulation::Requirements::PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    GameEffects::RequirementState TestPlot(const Plot* plot) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2546360
    static void Construct();
};

// Linux XP2 RVA 0x2435480
struct PlotIsFreshWater final : Simulation::Requirements::PlotLeaf {
    using Simulation::Requirements::PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    GameEffects::RequirementState TestPlot(const Plot* plot) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2546b40
    static void Construct();
};

// Linux XP2 RVA 0x24354a0
struct PlotIsHills final : Simulation::Requirements::PlotLeaf {
    using Simulation::Requirements::PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    GameEffects::RequirementState TestPlot(const Plot* plot) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2547320
    static void Construct();
};

// Linux XP2 RVA 0x24354c0
struct PlotIsLake final : Simulation::Requirements::PlotLeaf {
    using Simulation::Requirements::PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    GameEffects::RequirementState TestPlot(const Plot* plot) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2547b00
    static void Construct();
};

// Linux XP2 RVA 0x24354e0
struct PlotIsOwnerCapitalContinent final : Simulation::Requirements::PlotLeaf {
    using Simulation::Requirements::PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    GameEffects::RequirementState TestPlot(const Plot* plot) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25482e0
    static void Construct();
};

// Linux XP2 RVA 0x2435550
struct PlotTerrainClassMatches final : Simulation::Requirements::PlotLeaf {
    using Simulation::Requirements::PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) override;
    GameEffects::RequirementState TestPlot(const Plot* plot) override;
private:
    Hash hash_ = 0;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x254bdf0
    static void Construct();
};

// Linux XP2 RVA 0x2435570
struct PlotTerrainTypeMatches final : Simulation::Requirements::PlotLeaf {
    using Simulation::Requirements::PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) override;
    GameEffects::RequirementState TestPlot(const Plot* plot) override;
private:
    Int terrain_ = -1;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x254c600
    static void Construct();
};

// Linux XP2 RVA 0x23c7410
// Linux XP2 RVA 0x23c7490
struct PlotHasAnyFeature final : Simulation::Requirements::PlotLeaf {
    // Linux XP2 RVA 0x25d7820
    explicit PlotHasAnyFeature(Simulation::Requirements::PlotConditions& data) : Simulation::Requirements::PlotLeaf(data) {}
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters&) override;
    void OnFeatureChanged(const Plot* plot, Int);
    GameEffects::RequirementState TestPlot(const Plot* plot) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2437190
struct PlotIsImpassable final : Simulation::Requirements::PlotLeaf {
    using Simulation::Requirements::PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    GameEffects::RequirementState TestPlot(const Plot* plot) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25d88f0
    static void Construct();
};

// Linux XP2 RVA 0x24371b0
struct PlotIsMountain final : Simulation::Requirements::PlotLeaf {
    using Simulation::Requirements::PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    GameEffects::RequirementState TestPlot(const Plot* plot) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25d90d0
    static void Construct();
};

struct PlotAdjacentImprovementTypeMatches final : AdjacentPlotRequirement {
    // Linux XP2 RVA 0x253c220
    explicit PlotAdjacentImprovementTypeMatches(Simulation::Requirements::PlotConditions& data) : AdjacentPlotRequirement(data) {}
    ~PlotAdjacentImprovementTypeMatches() override;
    static std::string_view GetTypeName();
    bool AdjacentPlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) override;
    GameEffects::RequirementState TestAdjacentPlot(const Plot*, const Plot* plot) override;
    void OnImprovementConstructedOrDestroyed(Int type);
private:
    Int improvement_ = -1;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

struct PlotAdjacentResourceClassTypeMatches final : AdjacentPlotRequirement {
    // Linux XP2 RVA 0x253caa0
    explicit PlotAdjacentResourceClassTypeMatches(Simulation::Requirements::PlotConditions& data) : AdjacentPlotRequirement(data) {}
    ~PlotAdjacentResourceClassTypeMatches() override;
    static std::string_view GetTypeName();
    bool AdjacentPlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) override;
    GameEffects::RequirementState TestAdjacentPlot(const Plot*, const Plot* plot) override;
    void OnResourceHarvested();
private:
    std::string class_{};

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x238d4e0
// Linux XP2 RVA 0x238d5b0
struct PlotHasAnyImprovement final : Simulation::Requirements::PlotLeaf {
    // Linux XP2 RVA 0x2542db0
    explicit PlotHasAnyImprovement(Simulation::Requirements::PlotConditions& data) : Simulation::Requirements::PlotLeaf(data) {}
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState TestPlot(const Plot* plot) override;
    void OnImprovementConstructedOrDestroyed(const Plot* plot);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x238e1c0
// Linux XP2 RVA 0x238e2b0
struct PlotImprovementTypeMatches final : SimpleRequirement {
    using Plot = GameCore::Map::IInstance::Plot;
    using Int = std::int32_t;
    // Linux XP2 RVA 0x25448d0
    explicit PlotImprovementTypeMatches(Simulation::Requirements::PlotConditions& data) : data_(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters& p) override;
    GameEffects::RequirementState Test() override;
    void OnImprovementConstructedOrDestroyed(const Plot* plot);
private:
    Simulation::Requirements::PlotConditions& data_;
    Simulation::Requirements::PlotSubscriptions events_{};
    Int improvement_ = -1, player_ = -1;
    bool fixed_ = true;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x238f520
// Linux XP2 RVA 0x238f590
struct PlotResourceClassTypeMatches final : Simulation::Requirements::PlotLeaf {
    // Linux XP2 RVA 0x2549d10
    explicit PlotResourceClassTypeMatches(Simulation::Requirements::PlotConditions& data) : Simulation::Requirements::PlotLeaf(data) {}
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) override;
    GameEffects::RequirementState TestPlot(const Plot* plot) override;
    void OnResourceChangedConst(const Plot* plot);
private:
    std::string class_{};

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2435500
// Linux XP2 RVA 0x2435530
struct PlotResourceTagMatches final : Simulation::Requirements::PlotLeaf {
    using Simulation::Requirements::PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) override;
    GameEffects::RequirementState TestPlot(const Plot* plot) override;
private:
    std::string tag_{};

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x254a590
    static void Construct();
};

// Linux XP2 RVA 0x238f820
// Linux XP2 RVA 0x238f890
struct PlotResourceTypeMatches final : Simulation::Requirements::PlotLeaf {
    // Linux XP2 RVA 0x254ad60
    explicit PlotResourceTypeMatches(Simulation::Requirements::PlotConditions& data) : Simulation::Requirements::PlotLeaf(data) {}
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) override;
    GameEffects::RequirementState TestPlot(const Plot* plot) override;
    void OnResourceChangedConst(const Plot* plot);
private:
    std::vector<Int> resources_{};

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x238fbf0
// Linux XP2 RVA 0x238fc50
struct PlotResourceVisible final : Simulation::Requirements::PlotLeaf {
    // Linux XP2 RVA 0x254b5c0
    explicit PlotResourceVisible(Simulation::Requirements::PlotConditions& data) : Simulation::Requirements::PlotLeaf(data) {}
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState TestPlot(const Plot* plot) override;
    void OnTileResourceVisiblityChanged(Int player);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23c7970
// Linux XP2 RVA 0x23c7a20
struct PlotHasAnyResource final : Simulation::Requirements::PlotLeaf {
    // Linux XP2 RVA 0x25d8060
    explicit PlotHasAnyResource(Simulation::Requirements::PlotConditions& data) : Simulation::Requirements::PlotLeaf(data) {}
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState TestPlot(const Plot* plot) override;
    void OnResourceChanged(const Plot* plot);
    void OnResourceChangedConst(const Plot* plot);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2641a90
// Linux XP2 RVA 0x2641bc0
struct PlotImprovedResourceClassTypeMatches final : Simulation::Requirements::PlotLeaf {
    // Linux XP2 RVA 0x2642a80
    explicit PlotImprovedResourceClassTypeMatches(Simulation::Requirements::PlotConditions& data) : Simulation::Requirements::PlotLeaf(data) {}
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) override;
    GameEffects::RequirementState TestPlot(const Plot* plot) override;
    void OnResourceChangedConst(const Plot* plot);
    void OnImprovementConstructedOrDestroyed(const Plot* plot);
    void OnTileResourceVisiblityChanged(Int player);
private:
    std::string class_{};

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

struct PlotAdjacentBuildingTypeMatches final : AdjacentPlotRequirement {
    // Linux XP2 RVA 0x2539a90
    explicit PlotAdjacentBuildingTypeMatches(Simulation::Requirements::PlotConditions& data) : AdjacentPlotRequirement(data) {}
    ~PlotAdjacentBuildingTypeMatches() override;
    static std::string_view GetTypeName();
    bool AdjacentPlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) override;
    GameEffects::RequirementState TestAdjacentPlot(const Plot*, const Plot* plot) override;
    void OnBuildingChanged(Int building);
private:
    Int building_ = -1;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

struct PlotAdjacentToWonder final : AdjacentPlotRequirement {
    // Linux XP2 RVA 0x25404b0
    explicit PlotAdjacentToWonder(Simulation::Requirements::PlotConditions& data) : AdjacentPlotRequirement(data) {}
    ~PlotAdjacentToWonder() override;
    static std::string_view GetTypeName();
    bool AdjacentPlotRequirement_OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState TestAdjacentPlot(const Plot* center, const Plot* plot) override;
    void OnBuildingConstructed(Int owner, Int building);
    void OnBuildingDestroyed(Int owner, Int building);
    void OnBuildingPillageChanged(Int owner, Int building);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2435420
struct PlotDistrictIsDefended final : Simulation::Requirements::PlotLeaf {
    using Simulation::Requirements::PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    GameEffects::RequirementState TestPlot(const Plot* plot) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2541510
    static void Construct();
};

struct PlotAdjacentDistrictTypeMatches final : AdjacentPlotRequirement {
    // Linux XP2 RVA 0x25d2a90
    explicit PlotAdjacentDistrictTypeMatches(Simulation::Requirements::PlotConditions& data) : AdjacentPlotRequirement(data) {}
    ~PlotAdjacentDistrictTypeMatches() override;
    static std::string_view GetTypeName();
    bool AdjacentPlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) override;
    GameEffects::RequirementState TestAdjacentPlot(const Plot*, const Plot* plot) override;
    void OnDistrictBuiltOrDestroyed(const Simulation::DistrictWork& district);
private:
    Int district_ = -1;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23c5ed0
// Linux XP2 RVA 0x23c5fa0
struct PlotDistrictIsFunctioning final : Simulation::Requirements::PlotLeaf {
    // Linux XP2 RVA 0x25d5610
    explicit PlotDistrictIsFunctioning(Simulation::Requirements::PlotConditions& data) : Simulation::Requirements::PlotLeaf(data) {}
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState TestPlot(const Plot* plot) override;
    void OnDistrictUpdated(const Simulation::DistrictWork& district);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23c6480
// Linux XP2 RVA 0x23c6560
struct PlotDistrictTagMatches final : Simulation::Requirements::PlotLeaf {
    // Linux XP2 RVA 0x25d5ea0
    explicit PlotDistrictTagMatches(Simulation::Requirements::PlotConditions& data) : Simulation::Requirements::PlotLeaf(data) {}
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) override;
    GameEffects::RequirementState TestPlot(const Plot* plot) override;
    void OnDistrictUpdated(const Simulation::DistrictWork& district);
private:
    std::string tag_{};
    bool functioning_ = false;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23c6a60
// Linux XP2 RVA 0x23c6b30
struct PlotDistrictTypeMatches final : Simulation::Requirements::PlotLeaf {
    // Linux XP2 RVA 0x25d6750
    explicit PlotDistrictTypeMatches(Simulation::Requirements::PlotConditions& data) : Simulation::Requirements::PlotLeaf(data) {}
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) override;
    GameEffects::RequirementState TestPlot(const Plot* plot) override;
    void OnDistrictUpdated(const Simulation::DistrictWork& district);
private:
    Int district_ = -1;
    bool exact_ = false, functioning_ = true;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23c6f10
// Linux XP2 RVA 0x23c6fe0
struct PlotHasAnyDistrict final : Simulation::Requirements::PlotLeaf {
    // Linux XP2 RVA 0x25d6fe0
    explicit PlotHasAnyDistrict(Simulation::Requirements::PlotConditions& data) : Simulation::Requirements::PlotLeaf(data) {}
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) override;
    GameEffects::RequirementState TestPlot(const Plot* plot) override;
    void OnDistrictUpdated(const Simulation::DistrictWork& district);
private:
    bool functioning_ = true;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements
