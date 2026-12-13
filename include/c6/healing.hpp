#pragma once

#include "c6/combat.hpp"
#include "c6/requirements.hpp"

#include <map>
#include <span>

namespace c6::found_city { struct Record; struct World; }
namespace c6::governors { struct Governors; }
namespace c6::modifiers { class RequirementSystem; }
namespace c6::movement { struct Unit; }
namespace c6::plot_yield { struct Rules; }
namespace c6::ranged_operations { struct Actor; }
namespace c6::religion { struct CityReligion; }
namespace c6::rest_repair { struct District; }

namespace c6::combat {

// Bind the shared city and plot stores. Districts are those of the healing
// unit's player. Improvement rates are indexed by definition collection index.
struct HealingWorld {
    const plot_yield::Rules& plots;
    const found_city::World& cities;
    std::map<std::int32_t, const governors::Governors*> governors{};
    std::span<const rest_repair::District> districts{};
    std::span<const std::int32_t> improvement_rates{};
    [[nodiscard]] const found_city::Record* GetPurchasedByCity(PlotCoord) const;
};

struct AdjustUnitHeal {
    std::int32_t amount = 0;
    bool Initialize(std::optional<std::int32_t> amount_q8);
    bool Apply(MeleeUnit&, HealthEffects&) const;
    bool Remove(MeleeUnit&) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameEffects::Effects::AdjustUnitHeal
public:
    // XP2 declaration 0x24330e0
    virtual ~AdjustUnitHeal();  // virtual slot 0
    // XP2 declaration 0x24bc2d0
    AdjustUnitHeal();
    // XP2 declaration 0x2358060
    static const char * GetTypeName();
    // XP2 declaration 0x2358070
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitHealingModifiers {
    std::int32_t amount = 0;
    Territory territory = Territory::none;
    bool Initialize(std::optional<std::int32_t> amount_q8, std::string_view type);
    bool Apply(MeleeUnit*) const;
    bool Remove(MeleeUnit*) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitHealingModifiers
public:
    // XP2 declaration 0x2433100
    virtual ~AdjustUnitHealingModifiers();  // virtual slot 0
    // XP2 declaration 0x24bc830
    AdjustUnitHealingModifiers();
    // XP2 declaration 0x2358160
    static const char * GetTypeName();
    // XP2 declaration 0x2358170
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitHealingReligionModifiers {
    std::int32_t amount = 0;
    Territory territory = Territory::none;
    bool Initialize(std::optional<std::int32_t> amount_q8, std::string_view type);
    bool Apply(MeleeUnit*) const;
    bool Remove(MeleeUnit*) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitHealingReligionModifiers
public:
    // XP2 declaration 0x2433120
    virtual ~AdjustUnitHealingReligionModifiers();  // virtual slot 0
    // XP2 declaration 0x24bcd90
    AdjustUnitHealingReligionModifiers();
    // XP2 declaration 0x23583f0
    static const char * GetTypeName();
    // XP2 declaration 0x2358400
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityReligiousHeal {
    std::int32_t amount = 0;
    bool Initialize(std::optional<std::int32_t> amount_q8);
    bool Apply(religion::CityReligion&) const;
    bool Remove(religion::CityReligion&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityReligiousHeal
public:
    // XP2 declaration 0x2435c10
    virtual ~AdjustCityReligiousHeal();  // virtual slot 0
    // XP2 declaration 0x257d850
    AdjustCityReligiousHeal();
    // XP2 declaration 0x23a38c0
    static const char * GetTypeName();
    // XP2 declaration 0x23a38d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustDisableHealing {
    bool disable = false, foreign = false;
    bool Initialize(std::optional<bool> disable, std::optional<bool> foreign);
    bool Apply(PlayerHealing&) const;
    bool Remove(PlayerHealing&) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDisableHealing
public:
    // XP2 declaration 0x2435d60
    virtual ~AdjustDisableHealing();  // virtual slot 0
    // XP2 declaration 0x2580910
    AdjustDisableHealing();
    // XP2 declaration 0x23a45e0
    static const char * GetTypeName();
    // XP2 declaration 0x23a45f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

// These counters already live on the movement unit and the combat actor.
void SetHealAfterAction(movement::Unit&, bool);
[[nodiscard]] bool CanHealAfterAction(const movement::Unit&);

struct GrantHealAfterAction {
    bool Apply(movement::Unit&) const;
    bool Remove(movement::Unit&) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantHealAfterAction
public:
    // XP2 declaration 0x2434630
    virtual ~GrantHealAfterAction();  // virtual slot 0
    // XP2 declaration 0x24e8c50
    GrantHealAfterAction();
    // XP2 declaration 0x236b9a0
    static const char * GetTypeName();
    // XP2 declaration 0x236b9b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

void ChangePostCombatHeal(ranged_operations::Actor&, std::int32_t delta);

struct AdjustUnitPostCombatHeal {
    std::int32_t amount = 0;
    bool Initialize(std::optional<std::int32_t> amount_q8);
    bool Apply(ranged_operations::Actor&) const;
    bool Remove(ranged_operations::Actor&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitPostCombatHeal
public:
    // XP2 declaration 0x24334d0
    virtual ~AdjustUnitPostCombatHeal();  // virtual slot 0
    // XP2 declaration 0x24c5400
    AdjustUnitPostCombatHeal();
    // XP2 declaration 0x235a130
    static const char * GetTypeName();
    // XP2 declaration 0x235a140
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct ParticipantID {
    std::int32_t owner = -1;
    std::uint32_t id = UINT32_MAX;
    auto operator<=>(const ParticipantID&) const = default;
};

struct ProposedCombat {
    const MeleeUnit* attacker = nullptr;
    std::optional<std::int32_t> attacking_district_owner{};
    const MeleeUnit* defender = nullptr;
    std::optional<std::int32_t> defending_district_owner{};
    [[nodiscard]] bool PlayerIsAttacking(std::int32_t owner) const;
    [[nodiscard]] bool HasPlayer(std::int32_t owner) const;
    [[nodiscard]] bool HasUnit(ParticipantID) const;
    [[nodiscard]] std::uint32_t GetVersusType() const;
};

struct CombatQueries {
    std::function<const ProposedCombat*(const requirements::Object&)> proposal;
    std::function<std::optional<std::int32_t>(const requirements::Object&)> player;
    std::function<std::optional<std::int32_t>(const requirements::Parameters&)> minimum_amount_q8{};
    bool Register(modifiers::RequirementSystem&, std::uint32_t type, std::string_view name) const;
};

// Both native leaves store a constant state at initialization.
class CombatCondition : public requirements::ConstRequirement {
public:
    explicit CombatCondition(CombatQueries queries) : queries_(std::move(queries)) {}
protected:
    CombatQueries queries_;
};

struct PlayerIsAttacking final : CombatCondition {
    using CombatCondition::CombatCondition;
    static std::string_view GetTypeName();
    bool OnInitialize(const requirements::Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsAttacking
public:
    // XP2 declaration 0x2435240
    virtual ~PlayerIsAttacking();  // virtual slot 0
    // XP2 declaration 0x252c540
    PlayerIsAttacking();
    // XP2 declaration 0x2385e00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct OpponentIsWounded final : CombatCondition {
    using CombatCondition::CombatCondition;
    static std::string_view GetTypeName();
    bool OnInitialize(const requirements::Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentIsWounded
public:
    // XP2 declaration 0x2435180
    virtual ~OpponentIsWounded();  // virtual slot 0
    // XP2 declaration 0x2514da0
    OpponentIsWounded();
    // XP2 declaration 0x237b8c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct UnitDamageMinimum final : CombatCondition {
    using CombatCondition::CombatCondition;
    static std::string_view GetTypeName();
    bool OnInitialize(const requirements::Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitDamageMinimum
public:
    // XP2 declaration 0x24355b0
    virtual ~UnitDamageMinimum();  // virtual slot 0
    // XP2 declaration 0x2555ca0
    UnitDamageMinimum();
    // XP2 declaration 0x23961c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::combat
