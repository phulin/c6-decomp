#pragma once
#include "GameEffects/Effects/Attachment.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"

#include "FixedPointT.hpp"
#include "XP2/Types.hpp"

#include "GameCore/Game/GreatPeople.hpp"

namespace GameCore::Unit { struct Instance; }
namespace Simulation { struct CityYields; }
namespace Simulation::RangedOperations { struct Actor; }

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2432740
struct AdjustPlayerYieldModifierPerEarnedGreatPerson {
    Simulation::GreatPeople::Int yield = 0, amount = 0;
    bool Initialize(Simulation::GreatPeople::Int yield_type = 0, Simulation::GreatPeople::Q8 amount_q8 = 0);
    bool Apply(GameCore::Player::GreatPeoplePoints&) const;
    bool Remove(GameCore::Player::GreatPeoplePoints&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24a60d0
    static void Construct();
};

// Linux XP2 RVA 0x2431e00
struct AdjustGreatPersonPatronageDiscountPercent : PlayerEffect {
    AdjustGreatPersonPatronageDiscountPercent();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::YieldTypes m_YieldType;
    int m_Amount;
};

// Linux XP2 RVA 0x2431e20
struct AdjustGreatPersonPointPercent : PlayerEffect {
    AdjustGreatPersonPointPercent();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::GreatPersonClassTypes m_GreatPersonClass;
    int m_Amount;
};

// Linux XP2 RVA 0x2431e40
struct AdjustGreatPersonPoints : PlayerEffect {
    AdjustGreatPersonPoints();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::GreatPersonClassTypes m_GreatPersonClass;
    GameCore::FixedPoint m_Amount;
};

// Linux XP2 RVA 0x2431e60
struct AdjustGreatPersonPointsRefundPercent : PlayerEffect {
    AdjustGreatPersonPointsRefundPercent();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x2432080 0x24951a0
struct AdjustPlayerFreeGreatPersonPoints : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x2437bc0
struct AdjustNoGreatPersonPoints : PlayerEffect {
    AdjustNoGreatPersonPoints();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::GreatPersonClassTypes m_GreatPersonClass;
};

// Linux XP2 RVA 0x2431de0
struct AdjustGreatPersonGuarantee : PlayerEffect {
    AdjustGreatPersonGuarantee();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    GameCore::GreatPersonClassTypes m_GreatPersonClass;
    GameCore::EraTypes m_Era;
};

// Linux XP2 RVA 0x24344d0
struct GrantFreeGreatPersonClassInCity {
    Simulation::GreatPeople::Int person_class = Simulation::GreatPeople::none, amount = 0;
    bool Initialize(Simulation::GreatPeople::Int type = Simulation::GreatPeople::none, Simulation::GreatPeople::Q8 amount_q8 = 0);
    bool Apply(GameCore::Game::GreatPeople&, const GameCore::City::Instance&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24e6030
    static void Construct();
};

// Linux XP2 RVA 0x2435ab0
struct AdjustCityGreatPersonPointsModifier : CityEffect {
    AdjustCityGreatPersonPointsModifier();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x24312e0
struct AdjustCityHappinessGreatPerson {
    Simulation::Happiness level = Simulation::Happiness::None;
    Simulation::GreatPeople::Int person_class = Simulation::GreatPeople::none, amount = 0;
    bool Initialize(Simulation::Happiness state = Simulation::Happiness::None, Simulation::GreatPeople::Int type = Simulation::GreatPeople::none, Simulation::GreatPeople::Q8 amount_q8 = 0);
    bool Apply(Simulation::CityYields&) const;
    bool Remove(Simulation::CityYields&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2473d10
    static void Construct();
};

// Linux XP2 RVA 0x2435de0
struct AdjustDistrictGreatPersonPoints : DistrictEffect {
    AdjustDistrictGreatPersonPoints();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using DistrictEffect::Apply;
    using DistrictEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(DistrictReference) override;
    bool Remove(DistrictReference) override;

private:
    GameCore::FixedPoint m_Amount;
    bool m_Type;
    GameCore::GreatPersonClassTypes m_GreatPersonClassType;
};

// Linux XP2 RVA 0x24330c0 0x24bbd70
struct AdjustUnitGreatPersonCharges : UnitEffect {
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

// Linux XP2 RVA 0x2433080
struct AdjustUnitGreatPeoplePointsPerKill {
    Simulation::GreatPeople::Int person_class = Simulation::GreatPeople::none, amount = 0;
    bool Initialize(Simulation::GreatPeople::Int type = Simulation::GreatPeople::none, Simulation::GreatPeople::Q8 amount_q8 = 0);
    bool Apply(Simulation::RangedOperations::Actor*) const;
    bool Remove(Simulation::RangedOperations::Actor*) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24bb2b0
    static void Construct();
};

// Linux XP2 RVA 0x24330a0
struct AdjustUnitGreatPeoplePointsPerKillStrength {
    Simulation::GreatPeople::Int person_class = Simulation::GreatPeople::none, amount = 0;
    bool Initialize(Simulation::GreatPeople::Int type = Simulation::GreatPeople::none, Simulation::GreatPeople::Q8 amount_q8 = 0);
    bool Apply(Simulation::RangedOperations::Actor*) const;
    bool Remove(Simulation::RangedOperations::Actor*) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24bb810
    static void Construct();
};

} // namespace GameEffects::Effects
