#pragma once

#include "c6/appeal.hpp"

#include <optional>
#include <span>

namespace c6 { struct BuildingDefinition; struct TagRepository; struct DistrictWork; }
namespace c6::found_city { struct PlotYieldObject; }
namespace c6::modifiers { class RequirementSystem; }
namespace c6::terrain { struct Builder; }
namespace c6::initialization { struct StartingUnit; }
namespace c6::unit_upgrade { struct Territory; }

namespace c6::requirements {

struct CitySignals;
struct DistrictRules;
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
    terrain::Builder& terrain;
    appeal::PlotQueries subject;
    std::span<const std::uint32_t> terrain_classes{};
    const TagRepository* tags = nullptr;
    std::function<PlotArguments(const Parameters&)> arguments{};
    Signal<const Map::Plot*, std::int32_t> placed{}, removed{};

    using Plot = Map::Plot;
    using Int = std::int32_t;
    std::function<Int(const Object&)> player{};
    std::function<const found_city::PlotYieldObject*(const Object&)> plot_yields{};
    std::function<bool(const Object&)> has_plot{}, fixed_location{};
    Signal<const Plot*> harvested{}, annexed{}, owner_visibility{};
    Signal<Int> tile_visibility{};
    Signal<const Plot*, Int> constructed{}, pillaged{}, repaired{};
    Signal<const Plot*, Int, Int> destroyed{}; // Plot, player, improvement.

    const DistrictRules* district_rules = nullptr;
    std::function<Int(const Object&)> city_owner{};
    std::function<PlotCoord(const Object&)> location{};
    bool district_tag_functioning = false; // Native instance byte at +0xb8, outside argument processing.
    Signal<Int, Int> building_constructed{}, building_destroyed{}, building_pillage{}; // City owner, type.
    Signal<const DistrictWork&> district_constructed{}, district_destroyed{}, district_pillaged{}, district_repaired{};

    using Unit = initialization::StartingUnit;
    std::function<const Unit*(const Object&)> unit{};
    const unit_upgrade::Territory* territory = nullptr;
    RelationQueries* relations = nullptr;
    Signal<const Unit&, PlotCoord, PlotCoord> unit_moved{};
    CitySignals* city_signals = nullptr;
    std::span<const BuildingDefinition> buildings{};

    bool HasPlot(const Object&) const;
    PlotCoord Location(const Object&) const;
    bool Fixed(const Object&) const;
    bool SameUnit(const Object&, const Unit&) const;
    bool RegisterUnitPlot(modifiers::RequirementSystem&, std::uint32_t type, std::string_view name);
    bool SubjectAt(const Object&, const Plot*) const;
    bool Register(modifiers::RequirementSystem&, std::uint32_t type, std::string_view name);
};

struct PlotSubscriptions {
    std::vector<Unsubscribe> handles{};
    ~PlotSubscriptions();
    void Clear();
    void Improvements(PlotConditions&, Signal<const Map::Plot*, std::int32_t>::Callback constructed,
        Signal<const Map::Plot*, std::int32_t, std::int32_t>::Callback destroyed,
        Signal<const Map::Plot*, std::int32_t>::Callback pillaged,
        Signal<const Map::Plot*, std::int32_t>::Callback repaired = {});
};

class PlotLeaf : public appeal::PlotRequirement {
public:
    explicit PlotLeaf(PlotConditions& data) : PlotRequirement(data.subject), data_(data) {}
    ~PlotLeaf() override;
protected:
    using Plot = Map::Plot;
    using Int = std::int32_t;
    using Hash = std::uint32_t;
    PlotConditions& data_;
    PlotArguments Arguments(const Parameters&) const;
    const plot_yield::Plot& Tile(const Plot&) const;
    const plot_yield::Definitions& Definitions() const;
    bool Shallow(const Plot&) const;
    bool MutableFeature(Int feature) const;
    State AdjacentState(bool) const;
    void WatchFeature(Signal<const Plot*, Int>::Callback callback);
    Unsubscribe placed_{}, removed_{};
    PlotSubscriptions events_{};
    const plot_yield::Resource* ResourceAt(const Plot*) const;
    void RefreshPlot(const Plot*);
    void RefreshPlayer(Int);
    const DistrictWork* DistrictAt(const Plot*) const;
    const DistrictRules& Districts() const;
    void RefreshDistrict(const DistrictWork&);
    void WatchDistricts(bool functioning, Signal<const DistrictWork&>::Callback constructed,
                        Signal<const DistrictWork&>::Callback changed);
    void RefreshWonder(Int owner, Int building);
};

class AdjacentPlotRequirement : public PlotLeaf {
public:
    using PlotLeaf::PlotLeaf;
    bool PlotRequirement_OnInitialize(const Parameters&) override;
    virtual bool AdjacentPlotRequirement_OnInitialize(const Parameters&);
    State TestPlot(const Plot*) override;
    virtual State TestAdjacentPlot(const Plot* center, const Plot* neighbor) = 0;
private:
    std::uint8_t minimum_ = 1, maximum_ = 1;

#if 0 // XP2 scaffold
// GameEffects::Requirements::AdjacentPlotRequirement
public:
    // XP2 declaration 0x2434f90
    virtual ~AdjacentPlotRequirement();  // virtual slot 0
    // XP2 declaration 0x2539b20
    AdjacentPlotRequirement();
protected:
    // No separate body
    virtual GameEffects::RequirementState TestAdjacentPlot(const GameCore::Map::Plot::Instance *, const GameCore::Map::Plot::Instance *) = 0;  // virtual slot 27
#endif // XP2 scaffold
};

struct PlotAdjacentFeatureTypeMatches final : AdjacentPlotRequirement {
    // Linux XP2 RVA 0x253a360
    explicit PlotAdjacentFeatureTypeMatches(PlotConditions& data) : AdjacentPlotRequirement(data) {}
    static std::string_view GetTypeName();
    bool AdjacentPlotRequirement_OnInitialize(const Parameters& p) override;
    void OnFeaturePlacedOrRemoved(Int feature);
    State TestAdjacentPlot(const Plot*, const Plot* plot) override;
private:
    Int feature_ = -1;
    bool mutable_ = true;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentFeatureTypeMatches
public:
    // XP2 declaration 0x238a440
    // XP2 declaration 0x238a4c0
    virtual ~PlotAdjacentFeatureTypeMatches();  // virtual slot 0
    // XP2 declaration 0x238a280
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotAdjacentToCoast final : AdjacentPlotRequirement {
    using AdjacentPlotRequirement::AdjacentPlotRequirement;
    static std::string_view GetTypeName();
    State TestAdjacentPlot(const Plot*, const Plot* plot) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentToCoast
public:
    // XP2 declaration 0x2435380
    virtual ~PlotAdjacentToCoast();  // virtual slot 0
    // XP2 declaration 0x253d4e0
    PlotAdjacentToCoast();
    // XP2 declaration 0x238bc60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotAdjacentToLake final : AdjacentPlotRequirement {
    using AdjacentPlotRequirement::AdjacentPlotRequirement;
    static std::string_view GetTypeName();
    State TestAdjacentPlot(const Plot*, const Plot* plot) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentToLake
public:
    // XP2 declaration 0x24353a0
    virtual ~PlotAdjacentToLake();  // virtual slot 0
    // XP2 declaration 0x253dcd0
    PlotAdjacentToLake();
    // XP2 declaration 0x238bcc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotAdjacentToMountain final : AdjacentPlotRequirement {
    using AdjacentPlotRequirement::AdjacentPlotRequirement;
    static std::string_view GetTypeName();
    State TestAdjacentPlot(const Plot*, const Plot* plot) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentToMountain
public:
    // XP2 declaration 0x24353c0
    virtual ~PlotAdjacentToMountain();  // virtual slot 0
    // XP2 declaration 0x253e4c0
    PlotAdjacentToMountain();
    // XP2 declaration 0x238bd20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotAdjacentToNaturalWonder final : AdjacentPlotRequirement {
    using AdjacentPlotRequirement::AdjacentPlotRequirement;
    static std::string_view GetTypeName();
    State TestAdjacentPlot(const Plot*, const Plot* plot) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentToNaturalWonder
public:
    // XP2 declaration 0x24353e0
    virtual ~PlotAdjacentToNaturalWonder();  // virtual slot 0
    // XP2 declaration 0x253ecb0
    PlotAdjacentToNaturalWonder();
    // XP2 declaration 0x238bd80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotAdjacentToRiver final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    State TestPlot(const Plot* plot) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentToRiver
public:
    // XP2 declaration 0x2435400
    virtual ~PlotAdjacentToRiver();  // virtual slot 0
    // XP2 declaration 0x253fcb0
    PlotAdjacentToRiver();
    // XP2 declaration 0x238c300
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotFeatureTagMatches final : PlotLeaf {
    // Linux XP2 RVA 0x2541d10
    explicit PlotFeatureTagMatches(PlotConditions& data) : PlotLeaf(data) {}
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Parameters& p) override;
    void OnFeaturePlacedOrRemoved();
    State TestPlot(const Plot* plot) override;
private:
    std::string tag_;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotFeatureTagMatches
public:
    // XP2 declaration 0x238ce70
    // XP2 declaration 0x238cf00
    virtual ~PlotFeatureTagMatches();  // virtual slot 0
    // XP2 declaration 0x238cc60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotFeatureTypeMatches final : PlotLeaf {
    // Linux XP2 RVA 0x2542570
    explicit PlotFeatureTypeMatches(PlotConditions& data) : PlotLeaf(data) {}
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Parameters& p) override;
    void OnFeaturePlacedOrRemoved(Int feature);
    State TestPlot(const Plot* plot) override;
private:
    Int feature_ = -1;
    bool mutable_ = true;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotFeatureTypeMatches
public:
    // XP2 declaration 0x238d190
    // XP2 declaration 0x238d210
    virtual ~PlotFeatureTypeMatches();  // virtual slot 0
    // XP2 declaration 0x238cfa0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotIsCoast final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    State TestPlot(const Plot* plot) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotIsCoast
public:
    // XP2 declaration 0x2435440
    virtual ~PlotIsCoast();  // virtual slot 0
    // XP2 declaration 0x2545b80
    PlotIsCoast();
    // XP2 declaration 0x238e6c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotIsCoastalLand final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    State TestPlot(const Plot* plot) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotIsCoastalLand
public:
    // XP2 declaration 0x2435460
    virtual ~PlotIsCoastalLand();  // virtual slot 0
    // XP2 declaration 0x2546360
    PlotIsCoastalLand();
    // XP2 declaration 0x238e700
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotIsFreshWater final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    State TestPlot(const Plot* plot) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotIsFreshWater
public:
    // XP2 declaration 0x2435480
    virtual ~PlotIsFreshWater();  // virtual slot 0
    // XP2 declaration 0x2546b40
    PlotIsFreshWater();
    // XP2 declaration 0x238e740
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotIsHills final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    State TestPlot(const Plot* plot) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotIsHills
public:
    // XP2 declaration 0x24354a0
    virtual ~PlotIsHills();  // virtual slot 0
    // XP2 declaration 0x2547320
    PlotIsHills();
    // XP2 declaration 0x238e780
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotIsLake final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    State TestPlot(const Plot* plot) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotIsLake
public:
    // XP2 declaration 0x24354c0
    virtual ~PlotIsLake();  // virtual slot 0
    // XP2 declaration 0x2547b00
    PlotIsLake();
    // XP2 declaration 0x238e7c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotIsOwnerCapitalContinent final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    State TestPlot(const Plot* plot) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotIsOwnerCapitalContinent
public:
    // XP2 declaration 0x24354e0
    virtual ~PlotIsOwnerCapitalContinent();  // virtual slot 0
    // XP2 declaration 0x25482e0
    PlotIsOwnerCapitalContinent();
    // XP2 declaration 0x238e800
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotTerrainClassMatches final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Parameters& p) override;
    State TestPlot(const Plot* plot) override;
private:
    Hash hash_ = 0;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotTerrainClassMatches
public:
    // XP2 declaration 0x2435550
    virtual ~PlotTerrainClassMatches();  // virtual slot 0
    // XP2 declaration 0x254bdf0
    PlotTerrainClassMatches();
    // XP2 declaration 0x238fe20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotTerrainTypeMatches final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Parameters& p) override;
    State TestPlot(const Plot* plot) override;
private:
    Int terrain_ = -1;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotTerrainTypeMatches
public:
    // XP2 declaration 0x2435570
    virtual ~PlotTerrainTypeMatches();  // virtual slot 0
    // XP2 declaration 0x254c600
    PlotTerrainTypeMatches();
    // XP2 declaration 0x238ffc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotHasAnyFeature final : PlotLeaf {
    // Linux XP2 RVA 0x25d7820
    explicit PlotHasAnyFeature(PlotConditions& data) : PlotLeaf(data) {}
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Parameters&) override;
    void OnFeatureChanged(const Plot* plot, Int);
    State TestPlot(const Plot* plot) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotHasAnyFeature
public:
    // XP2 declaration 0x23c7410
    // XP2 declaration 0x23c7490
    virtual ~PlotHasAnyFeature();  // virtual slot 0
    // XP2 declaration 0x23c7100
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotIsImpassable final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    State TestPlot(const Plot* plot) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotIsImpassable
public:
    // XP2 declaration 0x2437190
    virtual ~PlotIsImpassable();  // virtual slot 0
    // XP2 declaration 0x25d88f0
    PlotIsImpassable();
    // XP2 declaration 0x23c7b60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotIsMountain final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    State TestPlot(const Plot* plot) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotIsMountain
public:
    // XP2 declaration 0x24371b0
    virtual ~PlotIsMountain();  // virtual slot 0
    // XP2 declaration 0x25d90d0
    PlotIsMountain();
    // XP2 declaration 0x23c7bb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotAdjacentImprovementTypeMatches final : AdjacentPlotRequirement {
    // Linux XP2 RVA 0x253c220
    explicit PlotAdjacentImprovementTypeMatches(PlotConditions& data) : AdjacentPlotRequirement(data) {}
    static std::string_view GetTypeName();
    bool AdjacentPlotRequirement_OnInitialize(const Parameters& p) override;
    State TestAdjacentPlot(const Plot*, const Plot* plot) override;
    void OnImprovementConstructedOrDestroyed(Int type);
private:
    Int improvement_ = -1;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentImprovementTypeMatches
public:
    // XP2 declaration 0x238b830
    // XP2 declaration 0x238b900
    virtual ~PlotAdjacentImprovementTypeMatches();  // virtual slot 0
    // XP2 declaration 0x238b5a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotAdjacentResourceClassTypeMatches final : AdjacentPlotRequirement {
    // Linux XP2 RVA 0x253caa0
    explicit PlotAdjacentResourceClassTypeMatches(PlotConditions& data) : AdjacentPlotRequirement(data) {}
    static std::string_view GetTypeName();
    bool AdjacentPlotRequirement_OnInitialize(const Parameters& p) override;
    State TestAdjacentPlot(const Plot*, const Plot* plot) override;
    void OnResourceHarvested();
private:
    std::string class_{};

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches
public:
    // XP2 declaration 0x238bb40
    // XP2 declaration 0x238bbb0
    virtual ~PlotAdjacentResourceClassTypeMatches();  // virtual slot 0
    // XP2 declaration 0x238b990
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotHasAnyImprovement final : PlotLeaf {
    // Linux XP2 RVA 0x2542db0
    explicit PlotHasAnyImprovement(PlotConditions& data) : PlotLeaf(data) {}
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Parameters&) override;
    State TestPlot(const Plot* plot) override;
    void OnImprovementConstructedOrDestroyed(const Plot* plot);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotHasAnyImprovement
public:
    // XP2 declaration 0x238d4e0
    // XP2 declaration 0x238d5b0
    virtual ~PlotHasAnyImprovement();  // virtual slot 0
    // XP2 declaration 0x238d280
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotImprovementTypeMatches final : SimpleRequirement {
    using Plot = Map::Plot;
    using Int = std::int32_t;
    // Linux XP2 RVA 0x25448d0
    explicit PlotImprovementTypeMatches(PlotConditions& data) : data_(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters& p) override;
    State Test() override;
    void OnImprovementConstructedOrDestroyed(const Plot* plot);
private:
    PlotConditions& data_;
    PlotSubscriptions events_{};
    Int improvement_ = -1, player_ = -1;
    bool fixed_ = true;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotImprovementTypeMatches
public:
    // XP2 declaration 0x238e1c0
    // XP2 declaration 0x238e2b0
    virtual ~PlotImprovementTypeMatches();  // virtual slot 0
    // XP2 declaration 0x238ddd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotResourceClassTypeMatches final : PlotLeaf {
    // Linux XP2 RVA 0x2549d10
    explicit PlotResourceClassTypeMatches(PlotConditions& data) : PlotLeaf(data) {}
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Parameters& p) override;
    State TestPlot(const Plot* plot) override;
    void OnResourceChangedConst(const Plot* plot);
private:
    std::string class_{};

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotResourceClassTypeMatches
public:
    // XP2 declaration 0x238f520
    // XP2 declaration 0x238f590
    virtual ~PlotResourceClassTypeMatches();  // virtual slot 0
    // XP2 declaration 0x238f250
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotResourceTagMatches final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Parameters& p) override;
    State TestPlot(const Plot* plot) override;
private:
    std::string tag_{};

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotResourceTagMatches
public:
    // XP2 declaration 0x2435500
    // XP2 declaration 0x2435530
    virtual ~PlotResourceTagMatches();  // virtual slot 0
    // XP2 declaration 0x254a590
    PlotResourceTagMatches();
    // XP2 declaration 0x238f690
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotResourceTypeMatches final : PlotLeaf {
    // Linux XP2 RVA 0x254ad60
    explicit PlotResourceTypeMatches(PlotConditions& data) : PlotLeaf(data) {}
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Parameters& p) override;
    State TestPlot(const Plot* plot) override;
    void OnResourceChangedConst(const Plot* plot);
private:
    std::vector<Int> resources_{};

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotResourceTypeMatches
public:
    // XP2 declaration 0x238f820
    // XP2 declaration 0x238f890
    virtual ~PlotResourceTypeMatches();  // virtual slot 0
    // XP2 declaration 0x238f810
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotResourceVisible final : PlotLeaf {
    // Linux XP2 RVA 0x254b5c0
    explicit PlotResourceVisible(PlotConditions& data) : PlotLeaf(data) {}
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Parameters&) override;
    State TestPlot(const Plot* plot) override;
    void OnTileResourceVisiblityChanged(Int player);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotResourceVisible
public:
    // XP2 declaration 0x238fbf0
    // XP2 declaration 0x238fc50
    virtual ~PlotResourceVisible();  // virtual slot 0
    // XP2 declaration 0x238fc80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotHasAnyResource final : PlotLeaf {
    // Linux XP2 RVA 0x25d8060
    explicit PlotHasAnyResource(PlotConditions& data) : PlotLeaf(data) {}
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Parameters&) override;
    State TestPlot(const Plot* plot) override;
    void OnResourceChanged(const Plot* plot);
    void OnResourceChangedConst(const Plot* plot);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotHasAnyResource
public:
    // XP2 declaration 0x23c7970
    // XP2 declaration 0x23c7a20
    virtual ~PlotHasAnyResource();  // virtual slot 0
    // XP2 declaration 0x23c7540
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotImprovedResourceClassTypeMatches final : PlotLeaf {
    // Linux XP2 RVA 0x2642a80
    explicit PlotImprovedResourceClassTypeMatches(PlotConditions& data) : PlotLeaf(data) {}
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Parameters& p) override;
    State TestPlot(const Plot* plot) override;
    void OnResourceChangedConst(const Plot* plot);
    void OnImprovementConstructedOrDestroyed(const Plot* plot);
    void OnTileResourceVisiblityChanged(Int player);
private:
    std::string class_{};

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotImprovedResourceClassTypeMatches
public:
    // XP2 declaration 0x2641a90
    // XP2 declaration 0x2641bc0
    virtual ~PlotImprovedResourceClassTypeMatches();  // virtual slot 0
    // XP2 declaration 0x2641530
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotAdjacentBuildingTypeMatches final : AdjacentPlotRequirement {
    // Linux XP2 RVA 0x2539a90
    explicit PlotAdjacentBuildingTypeMatches(PlotConditions& data) : AdjacentPlotRequirement(data) {}
    static std::string_view GetTypeName();
    bool AdjacentPlotRequirement_OnInitialize(const Parameters& p) override;
    State TestAdjacentPlot(const Plot*, const Plot* plot) override;
    void OnBuildingChanged(Int building);
private:
    Int building_ = -1;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentBuildingTypeMatches
public:
    // XP2 declaration 0x238a0d0
    // XP2 declaration 0x238a180
    virtual ~PlotAdjacentBuildingTypeMatches();  // virtual slot 0
    // XP2 declaration 0x2389e70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotAdjacentToWonder final : AdjacentPlotRequirement {
    // Linux XP2 RVA 0x25404b0
    explicit PlotAdjacentToWonder(PlotConditions& data) : AdjacentPlotRequirement(data) {}
    static std::string_view GetTypeName();
    bool AdjacentPlotRequirement_OnInitialize(const Parameters&) override;
    State TestAdjacentPlot(const Plot* center, const Plot* plot) override;
    void OnBuildingConstructed(Int owner, Int building);
    void OnBuildingDestroyed(Int owner, Int building);
    void OnBuildingPillageChanged(Int owner, Int building);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentToWonder
public:
    // XP2 declaration 0x238c540
    // XP2 declaration 0x238c5f0
    virtual ~PlotAdjacentToWonder();  // virtual slot 0
    // XP2 declaration 0x238c360
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotDistrictIsDefended final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    State TestPlot(const Plot* plot) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotDistrictIsDefended
public:
    // XP2 declaration 0x2435420
    virtual ~PlotDistrictIsDefended();  // virtual slot 0
    // XP2 declaration 0x2541510
    PlotDistrictIsDefended();
    // XP2 declaration 0x238cbf0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotAdjacentDistrictTypeMatches final : AdjacentPlotRequirement {
    // Linux XP2 RVA 0x25d2a90
    explicit PlotAdjacentDistrictTypeMatches(PlotConditions& data) : AdjacentPlotRequirement(data) {}
    static std::string_view GetTypeName();
    bool AdjacentPlotRequirement_OnInitialize(const Parameters& p) override;
    State TestAdjacentPlot(const Plot*, const Plot* plot) override;
    void OnDistrictBuiltOrDestroyed(const DistrictWork& district);
private:
    Int district_ = -1;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentDistrictTypeMatches
public:
    // XP2 declaration 0x23c4910
    // XP2 declaration 0x23c4990
    virtual ~PlotAdjacentDistrictTypeMatches();  // virtual slot 0
    // XP2 declaration 0x23c4770
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotDistrictIsFunctioning final : PlotLeaf {
    // Linux XP2 RVA 0x25d5610
    explicit PlotDistrictIsFunctioning(PlotConditions& data) : PlotLeaf(data) {}
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Parameters&) override;
    State TestPlot(const Plot* plot) override;
    void OnDistrictUpdated(const DistrictWork& district);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotDistrictIsFunctioning
public:
    // XP2 declaration 0x23c5ed0
    // XP2 declaration 0x23c5fa0
    virtual ~PlotDistrictIsFunctioning();  // virtual slot 0
    // XP2 declaration 0x23c5ca0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotDistrictTagMatches final : PlotLeaf {
    // Linux XP2 RVA 0x25d5ea0
    explicit PlotDistrictTagMatches(PlotConditions& data) : PlotLeaf(data) {}
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Parameters& p) override;
    State TestPlot(const Plot* plot) override;
    void OnDistrictUpdated(const DistrictWork& district);
private:
    std::string tag_{};
    bool functioning_ = false;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotDistrictTagMatches
public:
    // XP2 declaration 0x23c6480
    // XP2 declaration 0x23c6560
    virtual ~PlotDistrictTagMatches();  // virtual slot 0
    // XP2 declaration 0x23c60a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotDistrictTypeMatches final : PlotLeaf {
    // Linux XP2 RVA 0x25d6750
    explicit PlotDistrictTypeMatches(PlotConditions& data) : PlotLeaf(data) {}
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Parameters& p) override;
    State TestPlot(const Plot* plot) override;
    void OnDistrictUpdated(const DistrictWork& district);
private:
    Int district_ = -1;
    bool exact_ = false, functioning_ = true;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotDistrictTypeMatches
public:
    // XP2 declaration 0x23c6a60
    // XP2 declaration 0x23c6b30
    virtual ~PlotDistrictTypeMatches();  // virtual slot 0
    // XP2 declaration 0x23c6690
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlotHasAnyDistrict final : PlotLeaf {
    // Linux XP2 RVA 0x25d6fe0
    explicit PlotHasAnyDistrict(PlotConditions& data) : PlotLeaf(data) {}
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Parameters& p) override;
    State TestPlot(const Plot* plot) override;
    void OnDistrictUpdated(const DistrictWork& district);
private:
    bool functioning_ = true;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotHasAnyDistrict
public:
    // XP2 declaration 0x23c6f10
    // XP2 declaration 0x23c6fe0
    virtual ~PlotHasAnyDistrict();  // virtual slot 0
    // XP2 declaration 0x23c6c50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::requirements
