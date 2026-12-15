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

// Linux XP2 RVA 0x2434920 0x2434950
struct GrantUnitByClassAndApplyAbility {
    std::int32_t promotion_class = -1;
    GameEffects::ModifierSystem* system = nullptr;
    Simulation::Modifiers::Object owner{};
    std::string modifier_id{};
    bool Initialize(GameEffects::ModifierSystem&, Simulation::Modifiers::Object context = {},
                    std::int32_t type = -1, std::string modifier = {});
    bool Apply(Simulation::GreatPeople::ActionObjects&, const Simulation::Modifiers::Object&) const;
    bool Remove() const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24effa0
    static void Construct();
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

// Linux XP2 RVA 0x2434e60 0x2434e90
struct UnitTransferCityAsGiftAndApplyModifier {
    using Transfer = std::function<Simulation::GreatPeople::ActionCity*(Simulation::GreatPeople::ActionCity&, std::int32_t, std::uint32_t)>;
    GameEffects::ModifierSystem* system = nullptr;
    std::string modifier_id{};
    bool Initialize(GameEffects::ModifierSystem* effects = nullptr, std::string modifier = {});
    bool Apply(Simulation::GreatPeople::CityStateAction, const Simulation::GreatPeople::ActionUnit*, const Transfer& transfer = {}) const;
    bool Remove() const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24fbfd0
    static void Construct();
};

} // namespace GameEffects::Effects
