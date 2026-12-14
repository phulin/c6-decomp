#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Unit/RockBand.hpp"

namespace Simulation::RockBandEffects {

using Initialization::GrantPlayer;
using Initialization::Id;

// Resolved ArgumentProcessor values. Type arguments use collection indices.
struct Arguments {
    Id amount_q8 = 0;
    Id district = -1, improvement = -1, yield = -1;
    bool convert = false;
    Id modifier_q8 = 0, range_q8 = 0;
};

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2437fa0
struct AdjustPlayerRockBandUnitAlbumSales {
    Simulation::RockBandEffects::Id amount = 0;
    bool Initialize(const Simulation::RockBandEffects::Arguments&);
    bool Apply(Simulation::Initialization::GrantPlayer&) const;
    bool Remove(Simulation::Initialization::GrantPlayer&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2603620
    static void Construct();
};

// Linux XP2 RVA 0x2438260
struct AdjustRockBandLevelDistrict {
    Simulation::RockBandEffects::Id district = -1, amount = 0;
    bool Initialize(const Simulation::RockBandEffects::Arguments&);
    bool Apply(GameCore::Unit::RockBand&) const;
    bool Remove(GameCore::Unit::RockBand&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x260ace0
    static void Construct();
};

// Linux XP2 RVA 0x2438280
struct AdjustRockBandLevelImprovement {
    Simulation::RockBandEffects::Id improvement = -1, amount = 0;
    bool Initialize(const Simulation::RockBandEffects::Arguments&);
    bool Apply(GameCore::Unit::RockBand&) const;
    bool Remove(GameCore::Unit::RockBand&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x260b240
    static void Construct();
};

// Linux XP2 RVA 0x24382a0
struct AdjustRockBandLevelNationalPark {
    Simulation::RockBandEffects::Id amount = 0;
    bool Initialize(const Simulation::RockBandEffects::Arguments&);
    bool Apply(GameCore::Unit::RockBand&) const;
    bool Remove(GameCore::Unit::RockBand&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x260b7a0
    static void Construct();
};

// Linux XP2 RVA 0x24382c0
struct AdjustRockBandLevelNaturalWonder {
    Simulation::RockBandEffects::Id amount = 0;
    bool Initialize(const Simulation::RockBandEffects::Arguments&);
    bool Apply(GameCore::Unit::RockBand&) const;
    bool Remove(GameCore::Unit::RockBand&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x260bd00
    static void Construct();
};

// Linux XP2 RVA 0x24382e0
struct AdjustRockBandTourismBombValueTargetPeace {
    Simulation::RockBandEffects::Id amount = 0;
    bool Initialize(const Simulation::RockBandEffects::Arguments&);
    bool Apply(GameCore::Unit::RockBand&) const;
    bool Remove(GameCore::Unit::RockBand&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x260c260
    static void Construct();
};

// Linux XP2 RVA 0x2438380
struct AdjustTourismBombConvertCity {
    bool convert = false;
    bool Initialize(const Simulation::RockBandEffects::Arguments&);
    bool Apply(GameCore::Unit::RockBand&) const;
    bool Remove(GameCore::Unit::RockBand&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x260dd40
    static void Construct();
};

// Linux XP2 RVA 0x24383a0
struct AdjustTourismBombDistrict {
    Simulation::RockBandEffects::Id district = -1, amount = 0;
    bool Initialize(const Simulation::RockBandEffects::Arguments&);
    bool Apply(GameCore::Unit::RockBand&) const;
    bool Remove(GameCore::Unit::RockBand&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x260e2a0
    static void Construct();
};

// Linux XP2 RVA 0x24383c0
struct AdjustTourismBombNationalPark {
    Simulation::RockBandEffects::Id amount = 0;
    bool Initialize(const Simulation::RockBandEffects::Arguments&);
    bool Apply(GameCore::Unit::RockBand&) const;
    bool Remove(GameCore::Unit::RockBand&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x260e800
    static void Construct();
};

// Linux XP2 RVA 0x24383e0
struct AdjustTourismBombNaturalWonder {
    Simulation::RockBandEffects::Id amount = 0;
    bool Initialize(const Simulation::RockBandEffects::Arguments&);
    bool Apply(GameCore::Unit::RockBand&) const;
    bool Remove(GameCore::Unit::RockBand&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x260ed60
    static void Construct();
};

// Linux XP2 RVA 0x2438400
struct AdjustTourismBombRange {
    Simulation::RockBandEffects::Id modifier = 0, range = 0;
    bool Initialize(const Simulation::RockBandEffects::Arguments&);
    bool Apply(GameCore::Unit::RockBand&) const;
    bool Remove(GameCore::Unit::RockBand&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x260f2c0
    static void Construct();
};

// Linux XP2 RVA 0x2438420
struct AdjustTourismBombValueImprovement {
    Simulation::RockBandEffects::Id improvement = -1, amount = 0;
    bool Initialize(const Simulation::RockBandEffects::Arguments&);
    bool Apply(GameCore::Unit::RockBand&) const;
    bool Remove(GameCore::Unit::RockBand&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x260f820
    static void Construct();
};

// Linux XP2 RVA 0x24386a0
struct AdjustUnitPostTourismBombLoyalty {
    Simulation::RockBandEffects::Id amount = 0;
    bool Initialize(const Simulation::RockBandEffects::Arguments&);
    bool Apply(GameCore::Unit::RockBand&) const;
    bool Remove(GameCore::Unit::RockBand&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x26153a0
    static void Construct();
};

// Linux XP2 RVA 0x2438700
struct AdjustYieldPerTourismBomb {
    Simulation::RockBandEffects::Id yield = -1, amount = 0;
    bool Initialize(const Simulation::RockBandEffects::Arguments&);
    bool Apply(GameCore::Unit::RockBand&) const;
    bool Remove(GameCore::Unit::RockBand&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x26163c0
    static void Construct();
};

} // namespace GameEffects::Effects
