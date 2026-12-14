#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Player/Resources.hpp"

namespace GameCore::Map::Improvement { struct Builder; }
namespace Simulation::ResourceReveal { struct Resources; }
namespace GameCore::Unit { struct Instance; }
namespace Simulation::Deals { struct Player; }
namespace Simulation::FoundCity {
// A standalone record can be constructed before the map and definitions exist.
void BindResourcePlots(GameCore::City::Instance&, std::span<const GameCore::Map::Plot::CityAttributes>);
}

namespace Simulation::ResourceModifiers {

using Id = std::int32_t;

// Outputs of the argument processor. ResourceType and TerrainType are resolved
// definition indices, and Amount still has its signed Q8 fraction.
struct Arguments {
    Id amount_q8 = 0, resource_type = -1, terrain_type = -1;
    bool enable = false, access = false;
};

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2435c30
struct AdjustCityResourceHarvestBonus {
    Simulation::ResourceModifiers::Id amount = 0;
    bool Initialize(const Simulation::ResourceModifiers::Arguments&);
    bool Apply(GameCore::City::Instance& city) const;
    bool Remove(GameCore::City::Instance& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x257ddb0
    static void Construct();
};

// Linux XP2 RVA 0x24375b0
struct AdjustCityExtraAccumulate {
    Simulation::ResourceModifiers::Id amount = 0;
    bool Initialize(const Simulation::ResourceModifiers::Arguments&);
    bool Apply(GameCore::City::Instance& city) const;
    bool Remove(GameCore::City::Instance& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25e94c0
    static void Construct();
};

// Linux XP2 RVA 0x24375d0
struct AdjustCityExtraAccumulateForStrategicDiversity {
    Simulation::ResourceModifiers::Id amount = 0;
    bool Initialize(const Simulation::ResourceModifiers::Arguments&);
    bool Apply(GameCore::City::Instance& city) const;
    bool Remove(GameCore::City::Instance& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25e9a20
    static void Construct();
};

// Linux XP2 RVA 0x24375f0
struct AdjustCityExtraAccumulateSpecificResource {
    Simulation::ResourceModifiers::Id amount = 0, resource = -1;
    bool Initialize(const Simulation::ResourceModifiers::Arguments&);
    bool Apply(GameCore::City::Instance& city) const;
    bool Remove(GameCore::City::Instance& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25e9f80
    static void Construct();
};

// Linux XP2 RVA 0x2437610
struct AdjustCityExtraAmenityForLuxuryDiversity {
    Simulation::ResourceModifiers::Id amount = 0;
    bool Initialize(const Simulation::ResourceModifiers::Arguments&);
    bool Apply(GameCore::City::Instance& city) const;
    bool Remove(GameCore::City::Instance& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25ea4e0
    static void Construct();
};

// Linux XP2 RVA 0x24378d0
struct AdjustExtraAccumaltionTerrainModifier {
    Simulation::ResourceModifiers::Id amount = 0, terrain = -1;
    bool Initialize(const Simulation::ResourceModifiers::Arguments&);
    bool Apply(GameCore::City::Instance& city) const;
    bool Remove(GameCore::City::Instance& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25f1ae0
    static void Construct();
};

// Linux XP2 RVA 0x2437f20
struct AdjustPlayerPreventHarvestResource {
    bool enabled = false;
    bool Initialize(const Simulation::ResourceModifiers::Arguments&);
    bool Apply(GameCore::Player::Resources& player) const;
    bool Remove(GameCore::Player::Resources& player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2602070
    static void Construct();
};

// Linux XP2 RVA 0x2437f60
struct AdjustPlayerResourceAccumulationModifier {
    Simulation::ResourceModifiers::Id amount = 0, resource = -1;
    bool Initialize(const Simulation::ResourceModifiers::Arguments&);
    bool Apply(GameCore::Player::Resources& player) const;
    bool Remove(GameCore::Player::Resources& player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2602b60
    static void Construct();
};

// Linux XP2 RVA 0x2437f80
struct AdjustPlayerResourceStockpileCap {
    Simulation::ResourceModifiers::Id amount = 0, resource = -1;
    bool Initialize(const Simulation::ResourceModifiers::Arguments&);
    bool Apply(GameCore::Player::Resources& player, const Simulation::ResourceEffects& effects = {}) const;
    bool Remove(GameCore::Player::Resources& player, const Simulation::ResourceEffects& effects = {}) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x26030c0
    static void Construct();
};

// Linux XP2 RVA 0x2437e40
struct AdjustPlayerFreeResourceImportExtraction {
    Simulation::ResourceModifiers::Id amount = 0, resource = -1;
    bool Initialize(const Simulation::ResourceModifiers::Arguments&);
    bool Apply(GameCore::Player::Resources& player) const;
    bool Remove(GameCore::Player::Resources& player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25ffad0
    static void Construct();
};

// Linux XP2 RVA 0x24320a0
struct AdjustPlayerFreeResourceImport {
    Simulation::ResourceModifiers::Id amount = 0, resource = -1;
    bool Initialize(const Simulation::ResourceModifiers::Arguments&);
    bool Apply(Simulation::Deals::Player& player) const;
    bool Remove(Simulation::Deals::Player& player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2495700
    static void Construct();
};

// Linux XP2 RVA 0x2437cc0
struct AdjustPlayerBanResource {
    Simulation::ResourceModifiers::Id resource = -1;
    bool Initialize(const Simulation::ResourceModifiers::Arguments&);
    bool Apply(GameCore::Player::Resources& player) const;
    bool Remove(GameCore::Player::Resources& player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25fbef0
    static void Construct();
};

// Linux XP2 RVA 0x2437ec0
struct AdjustPlayerNoCapResource {
    Simulation::ResourceModifiers::Id resource = -1;
    bool Initialize(const Simulation::ResourceModifiers::Arguments&);
    bool Apply(GameCore::Player::Resources& player) const;
    bool Remove(GameCore::Player::Resources& player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2601050
    static void Construct();
};

// Linux XP2 RVA 0x24320c0
struct AdjustPlayerFullAccessOneStrategic {
    bool access = false;
    bool Initialize(const Simulation::ResourceModifiers::Arguments&);
    bool Apply(GameCore::Player::Resources& player) const;
    bool Remove(GameCore::Player::Resources& player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2495c60
    static void Construct();
};

// Linux XP2 RVA 0x2432270
struct AdjustPlayerOwnedBonusResourceAmenities {
    Simulation::ResourceModifiers::Id amount = 0;
    bool Initialize(const Simulation::ResourceModifiers::Arguments&);
    bool Apply(GameCore::Player::Resources& player, const Simulation::ResourceEffects& effects = {}) const;
    bool Remove(GameCore::Player::Resources& player, const Simulation::ResourceEffects& effects = {}) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2499dc0
    static void Construct();
};

// Linux XP2 RVA 0x2432290
struct AdjustPlayerOwnedLuxuryAmenities {
    Simulation::ResourceModifiers::Id amount = 0;
    bool Initialize(const Simulation::ResourceModifiers::Arguments&);
    bool Apply(GameCore::Player::Resources& player, const Simulation::ResourceEffects& effects = {}) const;
    bool Remove(GameCore::Player::Resources& player, const Simulation::ResourceEffects& effects = {}) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x249a320
    static void Construct();
};

// Linux XP2 RVA 0x24344f0
struct GrantFreeResourceFromUnitPlot {
    Simulation::ResourceModifiers::Id amount = 0;
    bool Initialize(const Simulation::ResourceModifiers::Arguments&);
    bool Apply(const GameCore::Unit::Instance&, GameCore::Map::Improvement::Builder&) const;
    bool Remove() const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24e6590
    static void Construct();
};

// Linux XP2 RVA 0x2434510
struct GrantFreeResourceInCity {
    Simulation::ResourceModifiers::Id amount = 0, resource = -1;
    bool Initialize(const Simulation::ResourceModifiers::Arguments&);
    bool Apply(const GameCore::City::Instance&, GameCore::Map::Improvement::Builder&) const;
    bool Remove(const GameCore::City::Instance&, GameCore::Map::Improvement::Builder&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24e6af0
    static void Construct();
};

// Linux XP2 RVA 0x2434530
struct GrantFreeResourceVisibility {
    Simulation::ResourceModifiers::Id resource = -1;
    bool Initialize(const Simulation::ResourceModifiers::Arguments&);
    bool Apply(Simulation::ResourceReveal::Resources&) const;
    bool Remove() const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24e7050
    static void Construct();
};

// Linux XP2 RVA 0x2438ba0
struct GrantPlayerFreeResourceExtracted {
    Simulation::ResourceModifiers::Id amount = 0, resource = -1;
    bool Initialize(const Simulation::ResourceModifiers::Arguments&);
    bool Apply(GameCore::Player::Resources&) const;
    bool Remove(GameCore::Player::Resources&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x261f520
    static void Construct();
};

// Linux XP2 RVA 0x2438b60
struct GrantFreeResourceExtracted {
    using Resolve = std::function<GameCore::Player::Resources&(Simulation::ResourceModifiers::Id)>;
    Simulation::ResourceModifiers::Id amount = 0, resource = -1;
    bool Initialize(const Simulation::ResourceModifiers::Arguments&);
    bool Apply(const GameCore::City::Instance&, const Resolve&) const;
    bool Remove(const GameCore::City::Instance&, const Resolve&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x261ea60
    static void Construct();
};

} // namespace GameEffects::Effects
