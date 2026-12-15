#pragma once

#include "XP2/Types.hpp"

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

namespace Simulation::Combat {

// These counters already live on the movement unit and the combat actor.
void SetHealAfterAction(Simulation::Movement::Unit&, bool);
[[nodiscard]] bool CanHealAfterAction(const Simulation::Movement::Unit&);

}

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

} // namespace Simulation::Combat

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2435240
struct PlayerIsAttacking final : ConstRequirement {
    PlayerIsAttacking();
    static const char* GetTypeName();
    bool OnInitialize(const RequirementParameters&) override;
    static void GetTypeInfo(GameEffects::TypeInfo&);
};

// Linux XP2 RVA 0x2435180
struct OpponentIsWounded final : ConstRequirement {
    OpponentIsWounded();
    static const char* GetTypeName();
    bool OnInitialize(const RequirementParameters&) override;
    static void GetTypeInfo(GameEffects::TypeInfo&);
};

// Linux XP2 RVA 0x24355b0
struct UnitDamageMinimum final : ConstRequirement {
    UnitDamageMinimum();
    static const char* GetTypeName();
    bool OnInitialize(const RequirementParameters&) override;
    static void GetTypeInfo(GameEffects::TypeInfo&);
};

} // namespace GameEffects::Requirements
