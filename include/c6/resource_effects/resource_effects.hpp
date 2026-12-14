#pragma once

#include "c6/stockpile.hpp"

namespace c6::builder { struct World; }
namespace c6::resource_reveal { struct Resources; }
namespace c6::initialization { struct StartingUnit; }
namespace c6::deals { struct Player; }
namespace c6::found_city {
// A standalone record can be constructed before the map and definitions exist.
void BindResourcePlots(Record&, std::span<const Plot>);
}

namespace c6::resource_effects {

using Id = std::int32_t;
using found_city::Record;

// Outputs of the argument processor. ResourceType and TerrainType are resolved
// definition indices, and Amount still has its signed Q8 fraction.
struct Arguments {
    Id amount_q8 = 0, resource_type = -1, terrain_type = -1;
    bool enable = false, access = false;
};

struct AdjustCityResourceHarvestBonus {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

};

struct AdjustCityExtraAccumulate {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

};

struct AdjustCityExtraAccumulateForStrategicDiversity {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

};

struct AdjustCityExtraAccumulateSpecificResource {
    Id amount = 0, resource = -1;
    bool Initialize(const Arguments&);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

};

struct AdjustCityExtraAmenityForLuxuryDiversity {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

};

struct AdjustExtraAccumaltionTerrainModifier {
    Id amount = 0, terrain = -1;
    bool Initialize(const Arguments&);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

};

struct AdjustPlayerPreventHarvestResource {
    bool enabled = false;
    bool Initialize(const Arguments&);
    bool Apply(PlayerResources& player) const;
    bool Remove(PlayerResources& player) const;

};

struct AdjustPlayerResourceAccumulationModifier {
    Id amount = 0, resource = -1;
    bool Initialize(const Arguments&);
    bool Apply(PlayerResources& player) const;
    bool Remove(PlayerResources& player) const;

};

struct AdjustPlayerResourceStockpileCap {
    Id amount = 0, resource = -1;
    bool Initialize(const Arguments&);
    bool Apply(PlayerResources& player, const ResourceEffects& effects = {}) const;
    bool Remove(PlayerResources& player, const ResourceEffects& effects = {}) const;

};

struct AdjustPlayerFreeResourceImportExtraction {
    Id amount = 0, resource = -1;
    bool Initialize(const Arguments&);
    bool Apply(PlayerResources& player) const;
    bool Remove(PlayerResources& player) const;

};

struct AdjustPlayerFreeResourceImport {
    Id amount = 0, resource = -1;
    bool Initialize(const Arguments&);
    bool Apply(deals::Player& player) const;
    bool Remove(deals::Player& player) const;

};

struct AdjustPlayerBanResource {
    Id resource = -1;
    bool Initialize(const Arguments&);
    bool Apply(PlayerResources& player) const;
    bool Remove(PlayerResources& player) const;

};

struct AdjustPlayerNoCapResource {
    Id resource = -1;
    bool Initialize(const Arguments&);
    bool Apply(PlayerResources& player) const;
    bool Remove(PlayerResources& player) const;

};

struct AdjustPlayerFullAccessOneStrategic {
    bool access = false;
    bool Initialize(const Arguments&);
    bool Apply(PlayerResources& player) const;
    bool Remove(PlayerResources& player) const;

};

struct AdjustPlayerOwnedBonusResourceAmenities {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(PlayerResources& player, const ResourceEffects& effects = {}) const;
    bool Remove(PlayerResources& player, const ResourceEffects& effects = {}) const;

};

struct AdjustPlayerOwnedLuxuryAmenities {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(PlayerResources& player, const ResourceEffects& effects = {}) const;
    bool Remove(PlayerResources& player, const ResourceEffects& effects = {}) const;

};

struct GrantFreeResourceFromUnitPlot {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(const initialization::StartingUnit&, builder::World&) const;
    bool Remove() const;
    bool SupportsRemove() const;

};

struct GrantFreeResourceInCity {
    Id amount = 0, resource = -1;
    bool Initialize(const Arguments&);
    bool Apply(const Record&, builder::World&) const;
    bool Remove(const Record&, builder::World&) const;

};

struct GrantFreeResourceVisibility {
    Id resource = -1;
    bool Initialize(const Arguments&);
    bool Apply(resource_reveal::Resources&) const;
    bool Remove() const;
    bool SupportsRemove() const;

};

struct GrantPlayerFreeResourceExtracted {
    Id amount = 0, resource = -1;
    bool Initialize(const Arguments&);
    bool Apply(PlayerResources&) const;
    bool Remove(PlayerResources&) const;

};

struct GrantFreeResourceExtracted {
    using Resolve = std::function<PlayerResources&(Id)>;
    Id amount = 0, resource = -1;
    bool Initialize(const Arguments&);
    bool Apply(const Record&, const Resolve&) const;
    bool Remove(const Record&, const Resolve&) const;

};

} // namespace c6::resource_effects
