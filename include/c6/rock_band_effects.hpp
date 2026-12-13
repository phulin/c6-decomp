#pragma once

#include "c6/culture_operations.hpp"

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

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales
public:
    // XP2 declaration 0x2437fa0
    virtual ~AdjustPlayerRockBandUnitAlbumSales();  // virtual slot 0
    // XP2 declaration 0x2603620
    AdjustPlayerRockBandUnitAlbumSales();
    // XP2 declaration 0x23d4a20
    static const char * GetTypeName();
    // XP2 declaration 0x23d4a30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustRockBandLevelDistrict {
    Id district = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(RockBand&) const;
    bool Remove(RockBand&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustRockBandLevelDistrict
public:
    // XP2 declaration 0x2438260
    virtual ~AdjustRockBandLevelDistrict();  // virtual slot 0
    // XP2 declaration 0x260ace0
    AdjustRockBandLevelDistrict();
    // XP2 declaration 0x23d6660
    static const char * GetTypeName();
    // XP2 declaration 0x23d6670
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustRockBandLevelImprovement {
    Id improvement = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(RockBand&) const;
    bool Remove(RockBand&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustRockBandLevelImprovement
public:
    // XP2 declaration 0x2438280
    virtual ~AdjustRockBandLevelImprovement();  // virtual slot 0
    // XP2 declaration 0x260b240
    AdjustRockBandLevelImprovement();
    // XP2 declaration 0x23d6780
    static const char * GetTypeName();
    // XP2 declaration 0x23d6790
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustRockBandLevelNationalPark {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(RockBand&) const;
    bool Remove(RockBand&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustRockBandLevelNationalPark
public:
    // XP2 declaration 0x24382a0
    virtual ~AdjustRockBandLevelNationalPark();  // virtual slot 0
    // XP2 declaration 0x260b7a0
    AdjustRockBandLevelNationalPark();
    // XP2 declaration 0x23d68a0
    static const char * GetTypeName();
    // XP2 declaration 0x23d68b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustRockBandLevelNaturalWonder {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(RockBand&) const;
    bool Remove(RockBand&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustRockBandLevelNaturalWonder
public:
    // XP2 declaration 0x24382c0
    virtual ~AdjustRockBandLevelNaturalWonder();  // virtual slot 0
    // XP2 declaration 0x260bd00
    AdjustRockBandLevelNaturalWonder();
    // XP2 declaration 0x23d6980
    static const char * GetTypeName();
    // XP2 declaration 0x23d6990
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustRockBandTourismBombValueTargetPeace {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(RockBand&) const;
    bool Remove(RockBand&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace
public:
    // XP2 declaration 0x24382e0
    virtual ~AdjustRockBandTourismBombValueTargetPeace();  // virtual slot 0
    // XP2 declaration 0x260c260
    AdjustRockBandTourismBombValueTargetPeace();
    // XP2 declaration 0x23d6a60
    static const char * GetTypeName();
    // XP2 declaration 0x23d6a70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustTourismBombConvertCity {
    bool convert = false;
    bool Initialize(const Arguments&);
    bool Apply(RockBand&) const;
    bool Remove(RockBand&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTourismBombConvertCity
public:
    // XP2 declaration 0x2438380
    virtual ~AdjustTourismBombConvertCity();  // virtual slot 0
    // XP2 declaration 0x260dd40
    AdjustTourismBombConvertCity();
    // XP2 declaration 0x23d6fa0
    static const char * GetTypeName();
    // XP2 declaration 0x23d6fb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustTourismBombDistrict {
    Id district = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(RockBand&) const;
    bool Remove(RockBand&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTourismBombDistrict
public:
    // XP2 declaration 0x24383a0
    virtual ~AdjustTourismBombDistrict();  // virtual slot 0
    // XP2 declaration 0x260e2a0
    AdjustTourismBombDistrict();
    // XP2 declaration 0x23d7080
    static const char * GetTypeName();
    // XP2 declaration 0x23d7090
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustTourismBombNationalPark {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(RockBand&) const;
    bool Remove(RockBand&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTourismBombNationalPark
public:
    // XP2 declaration 0x24383c0
    virtual ~AdjustTourismBombNationalPark();  // virtual slot 0
    // XP2 declaration 0x260e800
    AdjustTourismBombNationalPark();
    // XP2 declaration 0x23d71a0
    static const char * GetTypeName();
    // XP2 declaration 0x23d71b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustTourismBombNaturalWonder {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(RockBand&) const;
    bool Remove(RockBand&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTourismBombNaturalWonder
public:
    // XP2 declaration 0x24383e0
    virtual ~AdjustTourismBombNaturalWonder();  // virtual slot 0
    // XP2 declaration 0x260ed60
    AdjustTourismBombNaturalWonder();
    // XP2 declaration 0x23d7280
    static const char * GetTypeName();
    // XP2 declaration 0x23d7290
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustTourismBombRange {
    Id modifier = 0, range = 0;
    bool Initialize(const Arguments&);
    bool Apply(RockBand&) const;
    bool Remove(RockBand&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTourismBombRange
public:
    // XP2 declaration 0x2438400
    virtual ~AdjustTourismBombRange();  // virtual slot 0
    // XP2 declaration 0x260f2c0
    AdjustTourismBombRange();
    // XP2 declaration 0x23d7360
    static const char * GetTypeName();
    // XP2 declaration 0x23d7370
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustTourismBombValueImprovement {
    Id improvement = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(RockBand&) const;
    bool Remove(RockBand&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTourismBombValueImprovement
public:
    // XP2 declaration 0x2438420
    virtual ~AdjustTourismBombValueImprovement();  // virtual slot 0
    // XP2 declaration 0x260f820
    AdjustTourismBombValueImprovement();
    // XP2 declaration 0x23d74d0
    static const char * GetTypeName();
    // XP2 declaration 0x23d74e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitPostTourismBombLoyalty {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(RockBand&) const;
    bool Remove(RockBand&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitPostTourismBombLoyalty
public:
    // XP2 declaration 0x24386a0
    virtual ~AdjustUnitPostTourismBombLoyalty();  // virtual slot 0
    // XP2 declaration 0x26153a0
    AdjustUnitPostTourismBombLoyalty();
    // XP2 declaration 0x23d8660
    static const char * GetTypeName();
    // XP2 declaration 0x23d8670
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustYieldPerTourismBomb {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(RockBand&) const;
    bool Remove(RockBand&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustYieldPerTourismBomb
public:
    // XP2 declaration 0x2438700
    virtual ~AdjustYieldPerTourismBomb();  // virtual slot 0
    // XP2 declaration 0x26163c0
    AdjustYieldPerTourismBomb();
    // XP2 declaration 0x23d89a0
    static const char * GetTypeName();
    // XP2 declaration 0x23d89b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::rock_band_effects
