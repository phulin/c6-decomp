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

};

struct PlotAdjacentToCoast final : AdjacentPlotRequirement {
    using AdjacentPlotRequirement::AdjacentPlotRequirement;
    static std::string_view GetTypeName();
    State TestAdjacentPlot(const Plot*, const Plot* plot) override;

};

struct PlotAdjacentToLake final : AdjacentPlotRequirement {
    using AdjacentPlotRequirement::AdjacentPlotRequirement;
    static std::string_view GetTypeName();
    State TestAdjacentPlot(const Plot*, const Plot* plot) override;

};

struct PlotAdjacentToMountain final : AdjacentPlotRequirement {
    using AdjacentPlotRequirement::AdjacentPlotRequirement;
    static std::string_view GetTypeName();
    State TestAdjacentPlot(const Plot*, const Plot* plot) override;

};

struct PlotAdjacentToNaturalWonder final : AdjacentPlotRequirement {
    using AdjacentPlotRequirement::AdjacentPlotRequirement;
    static std::string_view GetTypeName();
    State TestAdjacentPlot(const Plot*, const Plot* plot) override;

};

struct PlotAdjacentToRiver final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    State TestPlot(const Plot* plot) override;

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

};

struct PlotIsCoast final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    State TestPlot(const Plot* plot) override;

};

struct PlotIsCoastalLand final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    State TestPlot(const Plot* plot) override;

};

struct PlotIsFreshWater final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    State TestPlot(const Plot* plot) override;

};

struct PlotIsHills final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    State TestPlot(const Plot* plot) override;

};

struct PlotIsLake final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    State TestPlot(const Plot* plot) override;

};

struct PlotIsOwnerCapitalContinent final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    State TestPlot(const Plot* plot) override;

};

struct PlotTerrainClassMatches final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Parameters& p) override;
    State TestPlot(const Plot* plot) override;
private:
    Hash hash_ = 0;

};

struct PlotTerrainTypeMatches final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Parameters& p) override;
    State TestPlot(const Plot* plot) override;
private:
    Int terrain_ = -1;

};

struct PlotHasAnyFeature final : PlotLeaf {
    // Linux XP2 RVA 0x25d7820
    explicit PlotHasAnyFeature(PlotConditions& data) : PlotLeaf(data) {}
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Parameters&) override;
    void OnFeatureChanged(const Plot* plot, Int);
    State TestPlot(const Plot* plot) override;

};

struct PlotIsImpassable final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    State TestPlot(const Plot* plot) override;

};

struct PlotIsMountain final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    State TestPlot(const Plot* plot) override;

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

};

struct PlotHasAnyImprovement final : PlotLeaf {
    // Linux XP2 RVA 0x2542db0
    explicit PlotHasAnyImprovement(PlotConditions& data) : PlotLeaf(data) {}
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Parameters&) override;
    State TestPlot(const Plot* plot) override;
    void OnImprovementConstructedOrDestroyed(const Plot* plot);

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

};

struct PlotResourceTagMatches final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Parameters& p) override;
    State TestPlot(const Plot* plot) override;
private:
    std::string tag_{};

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

};

struct PlotResourceVisible final : PlotLeaf {
    // Linux XP2 RVA 0x254b5c0
    explicit PlotResourceVisible(PlotConditions& data) : PlotLeaf(data) {}
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Parameters&) override;
    State TestPlot(const Plot* plot) override;
    void OnTileResourceVisiblityChanged(Int player);

};

struct PlotHasAnyResource final : PlotLeaf {
    // Linux XP2 RVA 0x25d8060
    explicit PlotHasAnyResource(PlotConditions& data) : PlotLeaf(data) {}
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Parameters&) override;
    State TestPlot(const Plot* plot) override;
    void OnResourceChanged(const Plot* plot);
    void OnResourceChangedConst(const Plot* plot);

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

};

struct PlotDistrictIsDefended final : PlotLeaf {
    using PlotLeaf::PlotLeaf;
    static std::string_view GetTypeName();
    State TestPlot(const Plot* plot) override;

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

};

struct PlotDistrictIsFunctioning final : PlotLeaf {
    // Linux XP2 RVA 0x25d5610
    explicit PlotDistrictIsFunctioning(PlotConditions& data) : PlotLeaf(data) {}
    static std::string_view GetTypeName();
    bool PlotRequirement_OnInitialize(const Parameters&) override;
    State TestPlot(const Plot* plot) override;
    void OnDistrictUpdated(const DistrictWork& district);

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

};

} // namespace c6::requirements
