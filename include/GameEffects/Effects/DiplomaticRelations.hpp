#pragma once

#include "GameCore/Diplomacy/Manager.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"

#include <memory>

namespace Simulation::Eras { struct Speed; }
namespace Simulation::Tourism { struct Player; }
namespace GameCore::Player { struct Culture; struct Diplomacy; }

namespace GameEffects::Effects {

// Argument values have passed through the effect parameter processor.
// Linux XP2 RVA 0x2432040
struct AdjustPlayerEnforceBorders {
    bool enable = true;
    bool Initialize(bool value = true);
    bool Apply(GameCore::Player::Diplomacy&) const;
    bool Remove(GameCore::Player::Diplomacy&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24946e0
    static void Construct();
};

// Linux XP2 RVA 0x24374f0
struct AdjustBlockEntryUnitType {
    Simulation::Diplomacy::Int unit_type = -1;
    bool Initialize(Simulation::Diplomacy::Int unit = -1);
    bool Apply(GameCore::Player::Diplomacy&) const;
    bool Remove(GameCore::Player::Diplomacy&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25e7480
    static void Construct();
};

// Linux XP2 RVA 0x2432250
struct AdjustPlayerOtherGovernmentIntolerance {
    Simulation::Diplomacy::Int multiplier = 1, flat_bonus = 0;
    bool Initialize(Simulation::Diplomacy::Int multiplier_q8 = 256, Simulation::Diplomacy::Int flat_bonus_q8 = 0);
    bool Apply(GameCore::Player::Culture&) const;
    bool Remove(GameCore::Player::Culture&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2499860
    static void Construct();
};

// Linux XP2 RVA 0x24363b0
struct AdjustPlayerWarmongerMultiplier {
    AdjustPlayerWarmongerMultiplier();
    Simulation::Diplomacy::Int amount_q8;
    bool Initialize(Simulation::Diplomacy::Int value_q8 = 256);
    bool Apply(GameCore::Player::Diplomacy&) const;
    bool Remove(GameCore::Player::Diplomacy&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2438c00 0x26206c0
struct PlayerAdjustFavorFromDelegations : PlayerEffect {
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

// Linux XP2 RVA 0x2438c20 0x2620c20
struct PlayerAdjustFavorFromEmbassies : PlayerEffect {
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

// Linux XP2 RVA 0x2431f80
struct AdjustPlayerAlliedWarWarmongerDiscount {
    Simulation::Diplomacy::Int discount = 0;
    bool Initialize(Simulation::Diplomacy::Int discount_q8 = 0);
    bool Apply(GameCore::Player::Diplomacy&) const;
    bool Remove(GameCore::Player::Diplomacy&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24926a0
    static void Construct();
};

// Linux XP2 RVA 0x2432190
struct AdjustPlayerJointWarExperience {
    Simulation::Diplomacy::Int range = 0;
    bool Initialize(Simulation::Diplomacy::Int range_q8 = 0);
    bool Apply(GameCore::Player::Diplomacy&) const;
    bool Remove(GameCore::Player::Diplomacy&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2497820
    static void Construct();
};

// Linux XP2 RVA 0x24321b0
struct AdjustPlayerJointWarPlunder {
    Simulation::Diplomacy::Int multiplier = 0;
    bool Initialize(Simulation::Diplomacy::Int multiplier_q8 = 0);
    bool Apply(GameCore::Player::Diplomacy&) const;
    bool Remove(GameCore::Player::Diplomacy&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2497d80
    static void Construct();
};

// Linux XP2 RVA 0x24321f0
struct AdjustPlayerMaxWarmongerPercent {
    Simulation::Diplomacy::Int max_percent = 0;
    bool Initialize(Simulation::Diplomacy::Int max_percent_q8 = 0);
    bool Apply(GameCore::Player::Diplomacy&) const;
    bool Remove(GameCore::Player::Diplomacy&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2498840
    static void Construct();
};

// Linux XP2 RVA 0x2433880
struct AdjustWarWeariness {
    Simulation::Diplomacy::Int amount = 0;
    bool enemy = false, domestic = false, overall = false;
    bool Initialize(Simulation::Diplomacy::Int amount_q8 = 0, bool vs_enemy = false, bool at_home = false, bool everywhere = false);
    bool Apply(GameCore::Player::Diplomacy&) const;
    bool Remove(GameCore::Player::Diplomacy&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24ccba0
    static void Construct();
};

// Linux XP2 RVA 0x2435f10 0x2584a90
struct AdjustPlayerAlliancePointsForCommonEnemyModifier : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_AlliancePoints;
};

// Linux XP2 RVA 0x2435f30 0x2584ff0
struct AdjustPlayerAlliancePointsForModifier : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_AlliancePoints;
};

// Linux XP2 RVA 0x2435f50 0x2585550
struct AdjustPlayerAlliancePointsForTradeModifier : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_AlliancePoints;
};

// Linux XP2 RVA 0x2437a80 0x25f5dd0
struct AdjustGrievanceDecay : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x2437aa0 0x25f6330
struct AdjustGrievanceGeneration : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x2438ae0
struct DisableGrievanceDecay {
    bool disable = true;
    bool Initialize(bool value = true);
    bool Apply(GameCore::Player::Diplomacy&) const;
    bool Remove(GameCore::Player::Diplomacy&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x261d500
    static void Construct();
};

// Linux XP2 RVA 0x2436700 0x2436730
struct AlliancePlayerCultureSharingWithAlly {
    std::shared_ptr<const void> owner{};
    Simulation::Diplomacy::Int amount = 0;
    bool Initialize(Simulation::Diplomacy::Int amount_q8 = 0, std::shared_ptr<const void> context = {});
    bool Apply(GameCore::Player::Diplomacy& first, GameCore::Player::Diplomacy& second) const;
    bool Remove(GameCore::Player::Diplomacy& first, GameCore::Player::Diplomacy& second) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2597e90
    static void Construct();
};

// Linux XP2 RVA 0x2436750 0x2436780
struct AlliancePlayerEnvoyPointsPerAllyTributary {
    std::shared_ptr<const void> owner{};
    Simulation::Diplomacy::Int amount = 0;
    bool Initialize(Simulation::Diplomacy::Int amount_q8 = 0, std::shared_ptr<const void> context = {});
    bool Apply(GameCore::Player::Diplomacy& first, GameCore::Player::Diplomacy& second) const;
    bool Remove(GameCore::Player::Diplomacy& first, GameCore::Player::Diplomacy& second) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25983f0
    static void Construct();
};

// Linux XP2 RVA 0x24367a0 0x24367d0
struct AlliancePlayerReligiousPressure {
    std::shared_ptr<const void> owner{};
    Simulation::Diplomacy::Int amount = 0;
    bool Initialize(Simulation::Diplomacy::Int amount_q8 = 0, std::shared_ptr<const void> context = {});
    bool Apply(GameCore::Player::Diplomacy& first, GameCore::Player::Diplomacy& second) const;
    bool Remove(GameCore::Player::Diplomacy& first, GameCore::Player::Diplomacy& second) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2598950
    static void Construct();
};

// Linux XP2 RVA 0x24367f0 0x2436820
struct AlliancePlayerResearchAgreement {
    std::shared_ptr<const void> owner{};
    Simulation::Diplomacy::Int amount = 0;
    bool Initialize(const Simulation::Eras::Speed& speed, Simulation::Diplomacy::Int amount_q8 = 0, std::shared_ptr<const void> context = {});
    bool Apply(GameCore::Player::Diplomacy& first, GameCore::Player::Diplomacy& second) const;
    bool Remove(GameCore::Player::Diplomacy& first, GameCore::Player::Diplomacy& second) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2598eb0
    static void Construct();
};

// Linux XP2 RVA 0x2436840 0x2436870
struct AlliancePlayerScienceForAllyTechs {
    std::shared_ptr<const void> owner{};
    Simulation::Diplomacy::Int amount = 0;
    bool Initialize(Simulation::Diplomacy::Int amount_q8 = 0, std::shared_ptr<const void> context = {});
    bool Apply(GameCore::Player::Diplomacy& first, GameCore::Player::Diplomacy& second) const;
    bool Remove(GameCore::Player::Diplomacy& first, GameCore::Player::Diplomacy& second) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2599410
    static void Construct();
};

// Linux XP2 RVA 0x2436890 0x24368c0
struct AlliancePlayerTourismSharingWithAlly {
    std::shared_ptr<const void> owner{};
    Simulation::Diplomacy::Int amount = 0;
    bool Initialize(Simulation::Diplomacy::Int amount_q8 = 0, std::shared_ptr<const void> context = {});
    bool Apply(Simulation::Tourism::Player& first, Simulation::Tourism::Player& second) const;
    bool Remove(Simulation::Tourism::Player& first, Simulation::Tourism::Player& second) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2599970
    static void Construct();
};

// Linux XP2 RVA 0x24368e0 0x2436910
struct AlliancePlayerFaithIncomeFromAllyReligion {
    std::shared_ptr<const void> owner{};
    Simulation::Diplomacy::Int amount = 0;
    bool Initialize(Simulation::Diplomacy::Int amount_q8 = 0, std::shared_ptr<const void> context = {});
    bool Apply(GameCore::Player::Diplomacy& first, GameCore::Player::Diplomacy& second) const;
    bool Remove(GameCore::Player::Diplomacy& first, GameCore::Player::Diplomacy& second) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2599ed0
    static void Construct();
};

} // namespace GameEffects::Effects
