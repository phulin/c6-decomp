#pragma once

#include "c6/culture_operations/culture_operations.hpp"

namespace c6::rock_band_effects {

using culture_operations::RockBand;
using initialization::GrantPlayer;
using initialization::Id;

// Resolved ArgumentProcessor values. Type arguments use collection indices.
struct Arguments {
    Id amount_q8 = 0;
    Id district = -1, improvement = -1, yield = -1;
    bool convert = false;
    Id modifier_q8 = 0, range_q8 = 0;
};

struct AdjustPlayerRockBandUnitAlbumSales {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(GrantPlayer&) const;
    bool Remove(GrantPlayer&) const;

};

struct AdjustRockBandLevelDistrict {
    Id district = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(RockBand&) const;
    bool Remove(RockBand&) const;

};

struct AdjustRockBandLevelImprovement {
    Id improvement = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(RockBand&) const;
    bool Remove(RockBand&) const;

};

struct AdjustRockBandLevelNationalPark {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(RockBand&) const;
    bool Remove(RockBand&) const;

};

struct AdjustRockBandLevelNaturalWonder {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(RockBand&) const;
    bool Remove(RockBand&) const;

};

struct AdjustRockBandTourismBombValueTargetPeace {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(RockBand&) const;
    bool Remove(RockBand&) const;

};

struct AdjustTourismBombConvertCity {
    bool convert = false;
    bool Initialize(const Arguments&);
    bool Apply(RockBand&) const;
    bool Remove(RockBand&) const;

};

struct AdjustTourismBombDistrict {
    Id district = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(RockBand&) const;
    bool Remove(RockBand&) const;

};

struct AdjustTourismBombNationalPark {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(RockBand&) const;
    bool Remove(RockBand&) const;

};

struct AdjustTourismBombNaturalWonder {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(RockBand&) const;
    bool Remove(RockBand&) const;

};

struct AdjustTourismBombRange {
    Id modifier = 0, range = 0;
    bool Initialize(const Arguments&);
    bool Apply(RockBand&) const;
    bool Remove(RockBand&) const;

};

struct AdjustTourismBombValueImprovement {
    Id improvement = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(RockBand&) const;
    bool Remove(RockBand&) const;

};

struct AdjustUnitPostTourismBombLoyalty {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(RockBand&) const;
    bool Remove(RockBand&) const;

};

struct AdjustYieldPerTourismBomb {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(RockBand&) const;
    bool Remove(RockBand&) const;

};

} // namespace c6::rock_band_effects
