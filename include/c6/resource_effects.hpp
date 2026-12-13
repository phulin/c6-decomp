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

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityResourceHarvestBonus
public:
    // XP2 declaration 0x2435c30
    virtual ~AdjustCityResourceHarvestBonus();  // virtual slot 0
    // XP2 declaration 0x257ddb0
    AdjustCityResourceHarvestBonus();
    // XP2 declaration 0x23a39a0
    static const char * GetTypeName();
    // XP2 declaration 0x23a39b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityExtraAccumulate {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityExtraAccumulate
public:
    // XP2 declaration 0x24375b0
    virtual ~AdjustCityExtraAccumulate();  // virtual slot 0
    // XP2 declaration 0x25e94c0
    AdjustCityExtraAccumulate();
    // XP2 declaration 0x23ce6f0
    static const char * GetTypeName();
    // XP2 declaration 0x23ce700
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityExtraAccumulateForStrategicDiversity {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity
public:
    // XP2 declaration 0x24375d0
    virtual ~AdjustCityExtraAccumulateForStrategicDiversity();  // virtual slot 0
    // XP2 declaration 0x25e9a20
    AdjustCityExtraAccumulateForStrategicDiversity();
    // XP2 declaration 0x23ce7d0
    static const char * GetTypeName();
    // XP2 declaration 0x23ce7e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityExtraAccumulateSpecificResource {
    Id amount = 0, resource = -1;
    bool Initialize(const Arguments&);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityExtraAccumulateSpecificResource
public:
    // XP2 declaration 0x24375f0
    virtual ~AdjustCityExtraAccumulateSpecificResource();  // virtual slot 0
    // XP2 declaration 0x25e9f80
    AdjustCityExtraAccumulateSpecificResource();
    // XP2 declaration 0x23ce8b0
    static const char * GetTypeName();
    // XP2 declaration 0x23ce8c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityExtraAmenityForLuxuryDiversity {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity
public:
    // XP2 declaration 0x2437610
    virtual ~AdjustCityExtraAmenityForLuxuryDiversity();  // virtual slot 0
    // XP2 declaration 0x25ea4e0
    AdjustCityExtraAmenityForLuxuryDiversity();
    // XP2 declaration 0x23ce9d0
    static const char * GetTypeName();
    // XP2 declaration 0x23ce9e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustExtraAccumaltionTerrainModifier {
    Id amount = 0, terrain = -1;
    bool Initialize(const Arguments&);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier
public:
    // XP2 declaration 0x24378d0
    virtual ~AdjustExtraAccumaltionTerrainModifier();  // virtual slot 0
    // XP2 declaration 0x25f1ae0
    AdjustExtraAccumaltionTerrainModifier();
    // XP2 declaration 0x23d01c0
    static const char * GetTypeName();
    // XP2 declaration 0x23d01d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerPreventHarvestResource {
    bool enabled = false;
    bool Initialize(const Arguments&);
    bool Apply(PlayerResources& player) const;
    bool Remove(PlayerResources& player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerPreventHarvestResource
public:
    // XP2 declaration 0x2437f20
    virtual ~AdjustPlayerPreventHarvestResource();  // virtual slot 0
    // XP2 declaration 0x2602070
    AdjustPlayerPreventHarvestResource();
    // XP2 declaration 0x23d4140
    static const char * GetTypeName();
    // XP2 declaration 0x23d4150
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerResourceAccumulationModifier {
    Id amount = 0, resource = -1;
    bool Initialize(const Arguments&);
    bool Apply(PlayerResources& player) const;
    bool Remove(PlayerResources& player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerResourceAccumulationModifier
public:
    // XP2 declaration 0x2437f60
    virtual ~AdjustPlayerResourceAccumulationModifier();  // virtual slot 0
    // XP2 declaration 0x2602b60
    AdjustPlayerResourceAccumulationModifier();
    // XP2 declaration 0x23d42f0
    static const char * GetTypeName();
    // XP2 declaration 0x23d4300
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerResourceStockpileCap {
    Id amount = 0, resource = -1;
    bool Initialize(const Arguments&);
    bool Apply(PlayerResources& player, const ResourceEffects& effects = {}) const;
    bool Remove(PlayerResources& player, const ResourceEffects& effects = {}) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerResourceStockpileCap
public:
    // XP2 declaration 0x2437f80
    virtual ~AdjustPlayerResourceStockpileCap();  // virtual slot 0
    // XP2 declaration 0x26030c0
    AdjustPlayerResourceStockpileCap();
    // XP2 declaration 0x23d4620
    static const char * GetTypeName();
    // XP2 declaration 0x23d4630
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerFreeResourceImportExtraction {
    Id amount = 0, resource = -1;
    bool Initialize(const Arguments&);
    bool Apply(PlayerResources& player) const;
    bool Remove(PlayerResources& player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerFreeResourceImportExtraction
public:
    // XP2 declaration 0x2437e40
    virtual ~AdjustPlayerFreeResourceImportExtraction();  // virtual slot 0
    // XP2 declaration 0x25ffad0
    AdjustPlayerFreeResourceImportExtraction();
    // XP2 declaration 0x23d3a30
    static const char * GetTypeName();
    // XP2 declaration 0x23d3a40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerFreeResourceImport {
    Id amount = 0, resource = -1;
    bool Initialize(const Arguments&);
    bool Apply(deals::Player& player) const;
    bool Remove(deals::Player& player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerFreeResourceImport
public:
    // XP2 declaration 0x24320a0
    virtual ~AdjustPlayerFreeResourceImport();  // virtual slot 0
    // XP2 declaration 0x2495700
    AdjustPlayerFreeResourceImport();
    // XP2 declaration 0x234e880
    static const char * GetTypeName();
    // XP2 declaration 0x234e890
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerBanResource {
    Id resource = -1;
    bool Initialize(const Arguments&);
    bool Apply(PlayerResources& player) const;
    bool Remove(PlayerResources& player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerBanResource
public:
    // XP2 declaration 0x2437cc0
    virtual ~AdjustPlayerBanResource();  // virtual slot 0
    // XP2 declaration 0x25fbef0
    AdjustPlayerBanResource();
    // XP2 declaration 0x23d2b00
    static const char * GetTypeName();
    // XP2 declaration 0x23d2b10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerNoCapResource {
    Id resource = -1;
    bool Initialize(const Arguments&);
    bool Apply(PlayerResources& player) const;
    bool Remove(PlayerResources& player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerNoCapResource
public:
    // XP2 declaration 0x2437ec0
    virtual ~AdjustPlayerNoCapResource();  // virtual slot 0
    // XP2 declaration 0x2601050
    AdjustPlayerNoCapResource();
    // XP2 declaration 0x23d3e20
    static const char * GetTypeName();
    // XP2 declaration 0x23d3e30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerFullAccessOneStrategic {
    bool access = false;
    bool Initialize(const Arguments&);
    bool Apply(PlayerResources& player) const;
    bool Remove(PlayerResources& player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerFullAccessOneStrategic
public:
    // XP2 declaration 0x24320c0
    virtual ~AdjustPlayerFullAccessOneStrategic();  // virtual slot 0
    // XP2 declaration 0x2495c60
    AdjustPlayerFullAccessOneStrategic();
    // XP2 declaration 0x234e9a0
    static const char * GetTypeName();
    // XP2 declaration 0x234e9b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerOwnedBonusResourceAmenities {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(PlayerResources& player, const ResourceEffects& effects = {}) const;
    bool Remove(PlayerResources& player, const ResourceEffects& effects = {}) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities
public:
    // XP2 declaration 0x2432270
    virtual ~AdjustPlayerOwnedBonusResourceAmenities();  // virtual slot 0
    // XP2 declaration 0x2499dc0
    AdjustPlayerOwnedBonusResourceAmenities();
    // XP2 declaration 0x234f7e0
    static const char * GetTypeName();
    // XP2 declaration 0x234f7f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerOwnedLuxuryAmenities {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(PlayerResources& player, const ResourceEffects& effects = {}) const;
    bool Remove(PlayerResources& player, const ResourceEffects& effects = {}) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerOwnedLuxuryAmenities
public:
    // XP2 declaration 0x2432290
    virtual ~AdjustPlayerOwnedLuxuryAmenities();  // virtual slot 0
    // XP2 declaration 0x249a320
    AdjustPlayerOwnedLuxuryAmenities();
    // XP2 declaration 0x234f8c0
    static const char * GetTypeName();
    // XP2 declaration 0x234f8d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct GrantFreeResourceFromUnitPlot {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(const initialization::StartingUnit&, builder::World&) const;
    bool Remove() const;
    bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantFreeResourceFromUnitPlot
public:
    // XP2 declaration 0x24344f0
    virtual ~GrantFreeResourceFromUnitPlot();  // virtual slot 0
    // XP2 declaration 0x24e6590
    GrantFreeResourceFromUnitPlot();
    // XP2 declaration 0x236aca0
    static const char * GetTypeName();
    // XP2 declaration 0x236acb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct GrantFreeResourceInCity {
    Id amount = 0, resource = -1;
    bool Initialize(const Arguments&);
    bool Apply(const Record&, builder::World&) const;
    bool Remove(const Record&, builder::World&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantFreeResourceInCity
public:
    // XP2 declaration 0x2434510
    virtual ~GrantFreeResourceInCity();  // virtual slot 0
    // XP2 declaration 0x24e6af0
    GrantFreeResourceInCity();
    // XP2 declaration 0x236ade0
    static const char * GetTypeName();
    // XP2 declaration 0x236adf0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct GrantFreeResourceVisibility {
    Id resource = -1;
    bool Initialize(const Arguments&);
    bool Apply(resource_reveal::Resources&) const;
    bool Remove() const;
    bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantFreeResourceVisibility
public:
    // XP2 declaration 0x2434530
    virtual ~GrantFreeResourceVisibility();  // virtual slot 0
    // XP2 declaration 0x24e7050
    GrantFreeResourceVisibility();
    // XP2 declaration 0x236af20
    static const char * GetTypeName();
    // XP2 declaration 0x236af30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct GrantPlayerFreeResourceExtracted {
    Id amount = 0, resource = -1;
    bool Initialize(const Arguments&);
    bool Apply(PlayerResources&) const;
    bool Remove(PlayerResources&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantPlayerFreeResourceExtracted
public:
    // XP2 declaration 0x2438ba0
    virtual ~GrantPlayerFreeResourceExtracted();  // virtual slot 0
    // XP2 declaration 0x261f520
    GrantPlayerFreeResourceExtracted();
    // XP2 declaration 0x23dcef0
    static const char * GetTypeName();
    // XP2 declaration 0x23dcf00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct GrantFreeResourceExtracted {
    using Resolve = std::function<PlayerResources&(Id)>;
    Id amount = 0, resource = -1;
    bool Initialize(const Arguments&);
    bool Apply(const Record&, const Resolve&) const;
    bool Remove(const Record&, const Resolve&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantFreeResourceExtracted
public:
    // XP2 declaration 0x2438b60
    virtual ~GrantFreeResourceExtracted();  // virtual slot 0
    // XP2 declaration 0x261ea60
    GrantFreeResourceExtracted();
    // XP2 declaration 0x23dcb50
    static const char * GetTypeName();
    // XP2 declaration 0x23dcb60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::resource_effects
