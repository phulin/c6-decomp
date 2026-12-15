#pragma once
#include "GameEffects/Effects/Attachment.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"

#include "XP2/Types.hpp"

#include "GameCore/Map/IInstance.hpp"

#include <optional>
#include <string_view>

namespace Simulation {
struct UnitMaintenance;
namespace Initialization { struct Initializer; struct StartingGrants; }
}

namespace GameCore::Unit { struct Instance; }
namespace GameCore::Definition { struct Feature; }
namespace GameCore::Map::Improvement { struct Yields; }
namespace GameCore::Definition { struct Terrain; }
namespace GameCore::Map::Route { class Manager; }

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2431ac0 0x2487470
struct AdjustEmbarkedUnitMovement : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_iAmount;
};

// Linux XP2 RVA 0x2433640 0x24c7ad0
struct AdjustUnitSeaMovement : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x2432f10 0x24b7cf0
struct AdjustUnitExertZoc : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    bool m_Exert;
};

// Linux XP2 RVA 0x2433220 0x24bf8a0
struct AdjustUnitIgnoreZoc : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_Ignore;
};

// Linux XP2 RVA 0x2432b90 0x24b0680
struct AdjustUnitAttackAndMove : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    bool m_CanMove;
};

// Linux XP2 RVA 0x2433330 0x24c1e40
struct AdjustUnitMoveAndAttack : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    bool m_CanAttack;
};

// Linux XP2 RVA 0x24337c0 0x24cab60
struct AdjustUnitTradeRoutePlunderImmunity : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    GameCore::DomainTypes m_DomainType;
};

// Linux XP2 RVA 0x2436660 0x2596e50
struct AdjustUnitValidTerrain : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    GameCore::TerrainTypes m_Terrain;
    bool m_Valid;
};

// Linux XP2 RVA 0x2433200 0x24bf330
struct AdjustUnitIgnoreTerrainCost : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

    static bool MatchesTerrain(std::string_view type, const GameCore::Definition::Terrain&);
    static bool MatchesFeature(std::string_view type, const GameCore::Definition::Feature&);

private:
    bool change(UnitReference, bool removing) const;
    bool m_Ignore;
    int m_Type;
    bool m_IsTerrain;
    bool m_IsFeature;
};

} // namespace GameEffects::Effects

namespace Simulation::Movement {

struct Unit;
Unit& EditMovement(GameEffects::UnitReference);
void SetHiddenVisibility(Initialization::Initializer&, UnitMaintenance*, bool);

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2433140 0x24bd2f0
struct AdjustUnitHiddenVisibility : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    bool m_bHidden;
};

// Linux XP2 RVA 0x2433660 0x24c8030
struct AdjustUnitSeeHidden : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    bool m_bSeeHidden;
};

// Linux XP2 RVA 0x2433680 0x24c8590
struct AdjustUnitSeeThroughFeatures : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_bCanSee;
};

// Linux XP2 RVA 0x24336a0 0x24c8af0
struct AdjustUnitSeeThroughTerrain : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_bCanSee;
};

// Linux XP2 RVA 0x24336c0 0x24c9050
struct AdjustUnitSight : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x24372c0
struct AddMountainPortal : BaseEffect {
    // Linux XP2 RVA 0x25e1e40
    AddMountainPortal() = default;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    bool Apply(const ModifierObjectReference&, int) override;
    bool Remove(const ModifierObjectReference&, int) override;
};

// Linux XP2 RVA 0x2434970
struct GrantUnitFeatureYield : UnitEffect {
    // Linux XP2 RVA 0x24f0510
    GrantUnitFeatureYield() = default;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    GameCore::FeatureTypes m_FeatureType;
    GameCore::YieldTypes m_YieldType;
    int m_Amount;
};

// Linux XP2 RVA 0x24349d0
struct GrantUnitTerrainYield : UnitEffect {
    // Linux XP2 RVA 0x24f1530
    GrantUnitTerrainYield() = default;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    GameCore::TerrainTypes m_TerrainType;
    GameCore::YieldTypes m_YieldType;
    int m_Amount;
};

// Linux XP2 RVA 0x24349b0
struct GrantUnitNaturalWonderYield : UnitEffect {
    // Linux XP2 RVA 0x24f0fd0
    GrantUnitNaturalWonderYield() = default;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;
    bool SupportsRemove() const override;

private:
    GameCore::YieldTypes m_YieldType;
    int m_Amount;
};

} // namespace GameEffects::Effects
