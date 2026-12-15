#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

#include "GameCore/Combat/Manager.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

#include <map>
#include <span>

namespace GameCore::City {

struct Instance;

struct Placement;

} // namespace GameCore::City

namespace GameCore::Player { struct Governors; }
namespace GameEffects { class RequirementSystem; }
namespace Simulation::Movement { struct Unit; }
namespace GameCore::Map::Improvement { struct Yields; }
namespace Simulation::RangedOperations { struct Actor; }
namespace GameCore::City { struct Religion; }
namespace Simulation::RestRepair { struct District; }
namespace Simulation::UnitUpgrade { struct Territory; }

namespace Simulation::Combat {

// Bind the shared city and plot stores. Districts are those of the healing
// unit's player. Improvement rates are indexed by definition collection index.
struct HealingWorld {
    const GameCore::Map::Improvement::Yields& plots;
    const GameCore::City::Placement& cities;
    std::map<std::int32_t, const GameCore::Player::Governors*> governors{};
    std::span<const RestRepair::District> districts{};
    std::span<const std::int32_t> improvement_rates{};
    const UnitUpgrade::Territory* diplomacy = nullptr;
    [[nodiscard]] const GameCore::City::Instance* GetPurchasedByCity(PlotCoord) const;
};

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x24330e0
struct AdjustUnitHeal {
    std::int32_t amount = 0;
    bool Initialize(std::optional<std::int32_t> amount_q8);
    bool Apply(Simulation::Combat::MeleeUnit&, Simulation::Combat::HealthEffects&) const;
    bool Remove(Simulation::Combat::MeleeUnit&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24bc2d0
    static void Construct();
};

// Linux XP2 RVA 0x2433100
struct AdjustUnitHealingModifiers {
    std::int32_t amount = 0;
    Simulation::Combat::Territory territory = Simulation::Combat::Territory::none;
    bool Initialize(std::optional<std::int32_t> amount_q8, std::string_view type);
    bool Apply(Simulation::Combat::MeleeUnit*) const;
    bool Remove(Simulation::Combat::MeleeUnit*) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24bc830
    static void Construct();
};

// Linux XP2 RVA 0x2433120
struct AdjustUnitHealingReligionModifiers {
    std::int32_t amount = 0;
    Simulation::Combat::Territory territory = Simulation::Combat::Territory::none;
    bool Initialize(std::optional<std::int32_t> amount_q8, std::string_view type);
    bool Apply(Simulation::Combat::MeleeUnit*) const;
    bool Remove(Simulation::Combat::MeleeUnit*) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24bcd90
    static void Construct();
};

// Linux XP2 RVA 0x2435c10 0x257d850
struct AdjustCityReligiousHeal : CityEffect {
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

// Linux XP2 RVA 0x2435d60
struct AdjustDisableHealing {
    bool disable = false, foreign = false;
    bool Initialize(std::optional<bool> disable, std::optional<bool> foreign);
    bool Apply(Simulation::Combat::PlayerHealing&) const;
    bool Remove(Simulation::Combat::PlayerHealing&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2580910
    static void Construct();
};

} // namespace GameEffects::Effects

namespace Simulation::Combat {

// These counters already live on the movement unit and the combat actor.
void SetHealAfterAction(Simulation::Movement::Unit&, bool);
[[nodiscard]] bool CanHealAfterAction(const Simulation::Movement::Unit&);

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2434630
struct GrantHealAfterAction {
    bool Apply(Simulation::Movement::Unit&) const;
    bool Remove(Simulation::Movement::Unit&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24e8c50
    static void Construct();
};

} // namespace GameEffects::Effects

namespace Simulation::Combat {

void ChangePostCombatHeal(RangedOperations::Actor&, std::int32_t delta);

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x24334d0
struct AdjustUnitPostCombatHeal {
    std::int32_t amount = 0;
    bool Initialize(std::optional<std::int32_t> amount_q8);
    bool Apply(Simulation::RangedOperations::Actor&) const;
    bool Remove(Simulation::RangedOperations::Actor&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24c5400
    static void Construct();
};

} // namespace GameEffects::Effects

namespace Simulation::Combat {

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
    std::function<const ProposedCombat*(const Requirements::Object&)> proposal;
    std::function<std::optional<std::int32_t>(const Requirements::Object&)> player;
    std::function<std::optional<std::int32_t>(const Requirements::Parameters&)> minimum_amount_q8{};
    bool Register(GameEffects::RequirementSystem&, std::uint32_t type, std::string_view name) const;
};

// Both native leaves store a constant state at initialization.
class CombatCondition : public GameEffects::Requirements::ConstRequirement {
public:
    explicit CombatCondition(CombatQueries queries) : queries_(std::move(queries)) {}
protected:
    CombatQueries queries_;
};

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2435240
struct PlayerIsAttacking final : Simulation::Combat::CombatCondition {
    using Simulation::Combat::CombatCondition::CombatCondition;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x252c540
    static void Construct();
};

// Linux XP2 RVA 0x2435180
struct OpponentIsWounded final : Simulation::Combat::CombatCondition {
    using Simulation::Combat::CombatCondition::CombatCondition;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2514da0
    static void Construct();
};

// Linux XP2 RVA 0x24355b0
struct UnitDamageMinimum final : Simulation::Combat::CombatCondition {
    using Simulation::Combat::CombatCondition::CombatCondition;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2555ca0
    static void Construct();
};

} // namespace GameEffects::Requirements
