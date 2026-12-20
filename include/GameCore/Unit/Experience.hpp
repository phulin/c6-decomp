#pragma once

#include "AutoVariableString.hpp"
#include "GameCore/ParentPtr.hpp"
#include "Types/Vector.hpp"
#include "XP2/Types.hpp"

#include <cstdint>
#include <functional>

namespace Simulation {
struct PlayerPromotions;
namespace Combat { struct MeleeUnit; }
}

namespace GameCore::Unit {

struct Instance;

// Share the unit's citizen name and promotion set. Bind the two flags to
// UnitStartActor when using the later promotion notification pass.
struct Experience {
    Experience(Instance&, const Simulation::Combat::MeleeUnit&, Simulation::PlayerPromotions&, bool&, bool&);
    // Copying a view retains its bindings. Copy() binds a distinct destination.
    Experience(const Experience&) = default;

    // Existing roster views can also attach to populated units without resetting them.
    static Experience Create(Instance&, Simulation::PlayerPromotions&, bool&, bool&);
    static Experience Copy(const Experience&, Instance&, bool&, bool&);
    ParentPtr<Instance> m_pUnit;
    unsigned int m_uiPromotionArraySize;

    // Storage and observers stay with the destination when XP2 assigns m_pUnit.
    Instance& unit;
    const Simulation::Combat::MeleeUnit& health;
    Simulation::PlayerPromotions& player;
    bool& can_promote;
    bool& notify_needed;
    bool at_threshold = false;
    std::int32_t level = 1, points = 0;
    std::function<void(std::int32_t)> promoted{};
    // Event type and optional promotion index. Floating text is omitted.
    std::function<void(std::uint32_t, std::int32_t)> report{};

    std::int32_t no_finish_moves = 0, general_q8 = 256, attacking_q8 = 0;

    void Reset();
    void Initialize();
    [[nodiscard]] std::int32_t GetVeteranName() const;
    void ChangePromoteNoFinishMoves(std::int32_t amount);
    void SetExperienceLocked(bool value);
    [[nodiscard]] std::int32_t GetExperienceModifier(bool attacking, std::int32_t government_percent) const;
    void ChangeGeneralExperienceModifier(std::int32_t amount);
    void ChangeAttackingExperienceModifier(std::int32_t amount);
    [[nodiscard]] std::int32_t GetExperienceForLevel(std::int32_t requested_level) const;
    [[nodiscard]] bool CanPromote() const;
    [[nodiscard]] bool CanEarnPromotion(UnitPromotionTypes promotion, bool ignore_choices) const;
    [[nodiscard]] bool HasPromotion(std::int32_t promotion) const;
    [[nodiscard]] ::Types::Vector<UnitPromotionTypes, ::Types::LinearAlloc::Default<1, 0>> GetPromotions() const;
    void SetPromotion(std::int32_t promotion);
    void GrantPromotion(std::int32_t promotion, bool ignore_choices);
    [[nodiscard]] std::int32_t GetExperienceForNextLevel() const;
    [[nodiscard]] std::int32_t GetExperiencePoints() const;
    void ChangeExperience(std::int32_t delta);
    [[nodiscard]] std::int32_t GetLevel() const;
    void SetVeteranName(std::int32_t name);
    void SetLevelAndExperience(std::int32_t new_level, std::int32_t experience);

    // XP2 declaration 0x2c180e0
    ~Experience();
    // XP2 declaration 0x2c18dd0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2c3b410
    Experience& operator=(const Experience&);
};

} // namespace GameCore::Unit
