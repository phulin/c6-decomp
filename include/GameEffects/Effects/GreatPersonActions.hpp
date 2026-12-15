#pragma once
#include "GameEffects/Effects/UnitEffect.hpp"

#include "XP2/Types.hpp"

#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"

namespace Simulation { struct DistrictWork; }

namespace Simulation::GreatPeople {

using ActionUnit = GameCore::Unit::Instance;
using ActionCity = GameCore::City::Instance;
using ActionObjects = Modifiers::Events::Objects;

// The player slots in EnvoyOrders identify valid major and minor players.
// Plot ownership and city keys come from the same map as the modifier objects.
struct CityStateAction {
    ActionObjects& objects;
    Influence::EnvoyOrders& orders;
};

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2433b40
struct BecomeCitySuzerain : UnitEffect {
    BecomeCitySuzerain();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    bool m_bRemoveOthers;
};

// Linux XP2 RVA 0x24344b0
struct GrantFreeEnvoysHere : UnitEffect {
    GrantFreeEnvoysHere();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x2434920 0x2434950 0x24effa0
struct GrantUnitByClassAndApplyAbility : BaseEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    bool Initialize(const EffectParameters&) override;
    bool Apply(const ModifierObjectReference&, int) override;
    bool Remove(const ModifierObjectReference&, int) override;
    bool SupportsRemove() const override;

private:
    GameCore::UnitPromotionClassTypes m_eClass;
    Instance* m_pGameEffects;
    ModifierObjectReference m_Owner;
    ModifierId m_ModifierId;
};

} // namespace GameEffects::Effects

namespace Simulation::GreatPeople {

struct DistrictGrant {
    ActionObjects& objects;
    std::function<bool(const DistrictWork&)> garrisoned;
    // XP2 passes the creation result to player stats even if the pointer is null.
    std::function<void(std::int32_t, ActionUnit*)> unit_constructed;
};

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2434990
struct GrantUnitInEachDistrict : UnitEffect {
    GrantUnitInEachDistrict();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    GameCore::UnitTypes m_UnitType;
    bool m_UniqueOverride;
    bool m_bIgnoreCenter;
};

// Linux XP2 RVA 0x2434e60 0x2434e90 0x24fbfd0
struct UnitTransferCityAsGiftAndApplyModifier : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;
    bool SupportsRemove() const override;

private:
    Instance* m_pGameEffects;
    ModifierId m_ModifierId;
};

} // namespace GameEffects::Effects
