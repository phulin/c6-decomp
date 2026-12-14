#pragma once

#include "xp2/types.hpp"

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

// Linux XP2 RVA 0x2437fa0
struct AdjustPlayerRockBandUnitAlbumSales {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(GrantPlayer&) const;
    bool Remove(GrantPlayer&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2603620
    static void Construct();
};

// Linux XP2 RVA 0x2438260
struct AdjustRockBandLevelDistrict {
    Id district = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(RockBand&) const;
    bool Remove(RockBand&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x260ace0
    static void Construct();
};

// Linux XP2 RVA 0x2438280
struct AdjustRockBandLevelImprovement {
    Id improvement = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(RockBand&) const;
    bool Remove(RockBand&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x260b240
    static void Construct();
};

// Linux XP2 RVA 0x24382a0
struct AdjustRockBandLevelNationalPark {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(RockBand&) const;
    bool Remove(RockBand&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x260b7a0
    static void Construct();
};

// Linux XP2 RVA 0x24382c0
struct AdjustRockBandLevelNaturalWonder {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(RockBand&) const;
    bool Remove(RockBand&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x260bd00
    static void Construct();
};

// Linux XP2 RVA 0x24382e0
struct AdjustRockBandTourismBombValueTargetPeace {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(RockBand&) const;
    bool Remove(RockBand&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x260c260
    static void Construct();
};

// Linux XP2 RVA 0x2438380
struct AdjustTourismBombConvertCity {
    bool convert = false;
    bool Initialize(const Arguments&);
    bool Apply(RockBand&) const;
    bool Remove(RockBand&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x260dd40
    static void Construct();
};

// Linux XP2 RVA 0x24383a0
struct AdjustTourismBombDistrict {
    Id district = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(RockBand&) const;
    bool Remove(RockBand&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x260e2a0
    static void Construct();
};

// Linux XP2 RVA 0x24383c0
struct AdjustTourismBombNationalPark {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(RockBand&) const;
    bool Remove(RockBand&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x260e800
    static void Construct();
};

// Linux XP2 RVA 0x24383e0
struct AdjustTourismBombNaturalWonder {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(RockBand&) const;
    bool Remove(RockBand&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x260ed60
    static void Construct();
};

// Linux XP2 RVA 0x2438400
struct AdjustTourismBombRange {
    Id modifier = 0, range = 0;
    bool Initialize(const Arguments&);
    bool Apply(RockBand&) const;
    bool Remove(RockBand&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x260f2c0
    static void Construct();
};

// Linux XP2 RVA 0x2438420
struct AdjustTourismBombValueImprovement {
    Id improvement = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(RockBand&) const;
    bool Remove(RockBand&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x260f820
    static void Construct();
};

// Linux XP2 RVA 0x24386a0
struct AdjustUnitPostTourismBombLoyalty {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(RockBand&) const;
    bool Remove(RockBand&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x26153a0
    static void Construct();
};

// Linux XP2 RVA 0x2438700
struct AdjustYieldPerTourismBomb {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(RockBand&) const;
    bool Remove(RockBand&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x26163c0
    static void Construct();
};

} // namespace c6::rock_band_effects
