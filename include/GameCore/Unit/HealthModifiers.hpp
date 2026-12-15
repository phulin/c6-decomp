#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include <cstdint>

namespace Simulation::Movement { struct Unit; }

namespace GameCore {

enum class TerritoryTypes : int {
    NO_TERRITORY = -1, ALL_TERRITORIES = 0, FRIENDLY_TERRITORY = 1, NEUTRAL_TERRITORY = 2, ENEMY_TERRITORY = 3
};

}

namespace GameCore::Unit {

struct HealthModifiers {
    std::int32_t enemy = 0;
    std::int32_t neutral = 0;
    std::int32_t friendly = 0;

    void Reset(Simulation::Movement::Unit&);
    bool operator==(const HealthModifiers&) const = default;
    void ChangeUniversalHealing(std::int32_t delta);
    void ChangeFriendlyTerritoryHeal(std::int32_t delta);
    void ChangeNeutralTerritoryHeal(std::int32_t delta);
    void ChangeEnemyTerritoryHeal(std::int32_t delta);
    [[nodiscard]] std::int32_t GetExtraFriendlyHeal() const;
    [[nodiscard]] std::int32_t GetExtraNeutralHeal() const;
    [[nodiscard]] std::int32_t GetExtraEnemyHeal() const;

public:
    // XP2 declaration 0x2c2ca00
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

struct HealthReligionModifiers {
    std::int32_t enemy = 0, neutral = 0, friendly = 0;

    void Reset();
    bool operator==(const HealthReligionModifiers&) const = default;
    void ChangeUniversalHealingReligion(std::int32_t delta);
    void ChangeFriendlyTerritoryHealReligion(std::int32_t delta);
    void ChangeNeutralTerritoryHealReligion(std::int32_t delta);
    void ChangeEnemyTerritoryHealReligion(std::int32_t delta);
    [[nodiscard]] std::int32_t GetExtraFriendlyHealReligion() const;
    [[nodiscard]] std::int32_t GetExtraNeutralHealReligion() const;
    [[nodiscard]] std::int32_t GetExtraEnemyHealReligion() const;

public:
    // XP2 declaration 0x2c2ca60
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit

namespace Simulation::Combat {

struct MeleeUnit;

enum class Territory : std::int32_t { none = -1, all, friendly, neutral, enemy };

// The caller owns the operation queue and unit lifetime. Kill is a manager request.
class DeathEffects {
public:
    virtual ~DeathEffects() = default;
    virtual void Kill(MeleeUnit& unit, bool delay, std::int32_t player) = 0;
};

class HealthEffects : public DeathEffects {
public:
    virtual ~HealthEffects() = default;
    virtual void DamageChanged(const MeleeUnit& unit, std::int32_t current, std::int32_t previous,
                               std::int32_t maximum) = 0;
    virtual bool HealOperationAtFront(const MeleeUnit& unit) = 0;
    virtual void ClearOperations(MeleeUnit& unit) = 0;
    virtual void UnitHealed(const MeleeUnit& unit, std::int32_t requested, std::int32_t actual) = 0;
};

// Manager entry points. Only the manager checks for death after damage.
void ChangeDamage(MeleeUnit& unit, std::int32_t delta, std::int32_t player, HealthEffects& effects);
bool DoDelayedDeath(MeleeUnit& unit, DeathEffects& effects);

} // namespace Simulation::Combat
