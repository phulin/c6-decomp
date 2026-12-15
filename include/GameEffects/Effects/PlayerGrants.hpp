#pragma once
#include "Types/Vector.hpp"

#include "XP2/Types.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"

#include "GameEffects/Effects/Player.hpp"

namespace GameCore::City { struct BuildQueue; }

namespace Simulation {
struct ProjectProduction;
}

namespace Simulation::PlayerEffects {

struct Grants {
    GameCore::Player::Instance& player;
    // Borrow the live queue for each entry in player.city_order.
    std::function<GameCore::City::BuildQueue&(Id)> city{};
    std::function<Id(Id)> project_index{};
    // Event 0x2842ce14, order type, removed item sentinel.
    std::function<void(GameCore::City::BuildQueue&, Id, Id)> report_order{};

    void Bind(ProjectProduction&);
    void AddSpecialAllowedProject(Id);
    void RemoveSpecialAllowedProject(Id);
    [[nodiscard]] bool GetSpecialAllowedProject(Id) const;
    bool JustRemoveProject(GameCore::City::BuildQueue&, Id);
    bool RemoveProject(GameCore::City::BuildQueue&, Id);
    [[nodiscard]] std::vector<Id> GetAdditionalPillagingPlunderTypesDistrict(Id) const;
    [[nodiscard]] std::vector<Id> GetAdditionalPillagingPlunderTypesImprovement(Id) const;
};

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2430ed0 0x246a560
struct AddPlayerProjectAvailability : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;

private:
    GameCore::ProjectTypes m_ProjectType;
};

// Linux XP2 RVA 0x2432630 0x2432660
struct AdjustPlayerValidImprovement : PlayerEffect {
    // Linux XP2 RVA 0x24a37e0
    AdjustPlayerValidImprovement() = default;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    Types::Vector<GameCore::ImprovementTypes, Types::LinearAlloc::Default<1, 0>> m_Improvements;
};

// Linux XP2 RVA 0x2431ea0
struct AdjustImprovementGoodyHut : PlayerEffect {
    // Linux XP2 RVA 0x24900c0
    AdjustImprovementGoodyHut() = default;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::ImprovementTypes m_Improvement;
    GameCore::ImprovementTypes m_GoodyHutImprovement;
};

// Linux XP2 RVA 0x2437c00
struct AdjustPlayerAddChopYield : PlayerEffect {
    // Linux XP2 RVA 0x25f9ed0
    AdjustPlayerAddChopYield() = default;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;

private:
    int m_iAmount;
    GameCore::YieldTypes m_eYield;
    GameCore::FeatureTypes m_eFeature;
};

// Linux XP2 RVA 0x2437c60
struct AdjustPlayerBanChop : PlayerEffect {
    // Linux XP2 RVA 0x25faed0
    AdjustPlayerBanChop() = default;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;

private:
    GameCore::FeatureTypes m_eFeature;
};

// Linux XP2 RVA 0x2437300
struct AdjustAdditionalPillaging : PlayerEffect {
    // Linux XP2 RVA 0x25e2900
    AdjustAdditionalPillaging() = default;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_Amount;
    GameCore::DistrictTypes m_DistrictType;
    GameCore::ImprovementTypes m_ImprovementType;
    GameCore::PlunderTypes m_PlunderType;
};

} // namespace GameEffects::Effects
