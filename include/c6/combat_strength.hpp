#pragma once

#include "c6/healing.hpp"

#include <memory>

namespace c6::policies { struct Rules; struct PlayerPolicies; }

namespace c6::combat {

// Signed Q8. Bind the owner's created religion and holy-site count, or
// the loaded SLOT_MILITARY index and live cards, in MeleeContext::bonus.
std::int32_t GetNumberHolyCitiesCombatBonus(const MeleeUnit*, std::int32_t created_religion,
                                             std::int32_t following_holy_sites);
std::int32_t GetNumberMilitaryPoliciesCombatBonus(const MeleeUnit*, const policies::Rules&,
                                                  const policies::PlayerPolicies&,
                                                  std::optional<std::int32_t> military_slot);
std::int32_t GetNeighborCombatBonus(const MeleeUnit*, const MeleeContext&, bool attacking);


// Nullable unit inputs used by attack queries outside a fully formed combat.
std::int32_t GetAttackStrengthModifier(const MeleeUnit* attacker, const MeleeUnit* defender,
                                       const MeleeContext& context);

struct AdjustUnitFlankingBonusModifier {
    std::int32_t amount = 0;
    bool Initialize(std::optional<std::int32_t> percent_q8);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;
};

struct AdjustUnitSupportBonusModifier {
    std::int32_t amount = 0;
    bool Initialize(std::optional<std::int32_t> percent_q8);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;
};

struct PostCombatYield {
    std::int32_t yield, percent_defeated_strength, earlier_era_only, religious;
    // Linux XP2 RVA 0x242ab40
    PostCombatYield(std::int32_t type, std::int32_t percent, std::int32_t earlier, std::int32_t religion)
        : yield(type), percent_defeated_strength(percent), earlier_era_only(earlier), religious(religion) {}
};

// Shares the participant view with the combat requirement leaves.
struct StrengthProposal : ProposedCombat {
    StrengthProposal(const MeleeUnit&, const MeleeUnit&, const Map::Plot*, CombatType);
    const Map::Plot* plot;
    CombatType type;
    std::int32_t attack = 0, defense = 0;
    bool can_capture = false;
    std::int32_t capture_type = -1;
    std::vector<PostCombatYield> attack_yields{}, defense_yields{};

    // Linux XP2 RVA 0x2428f00
    void SetCaptureCombatUnits(bool value) { can_capture = value; }
    // Linux XP2 RVA 0x28e0600
    [[nodiscard]] bool CanCaptureCombatUnits() const { return can_capture; }
    // Linux XP2 RVA 0x2428f10
    void SetCaptureUnitType(std::int32_t value) { capture_type = value; }
    // Linux XP2 RVA 0x28e0990
    [[nodiscard]] std::int32_t GetCaptureUnitType() const { return capture_type; }

    [[nodiscard]] const std::vector<PostCombatYield>& GetPostCombatYields(std::int32_t player) const;
    void AddPostCombatYield(std::int32_t player, std::int32_t yield, std::int32_t percent,
                            bool earlier_era_only, bool religious);
    void AdjustPlayerStrengthModifier(std::int32_t player, std::int32_t amount);
};

struct CombatProposals {
    using Id = std::uint32_t;
    std::function<void(Id, StrengthProposal&)> proposed{}, destroyed{};
    Id ProposeCombat(const StrengthProposal&);
    [[nodiscard]] const StrengthProposal* GetCombatInfo(Id) const;
    void ForgetCombat(Id);

private:
    Id serial_ = 0;
    std::vector<std::pair<Id, std::shared_ptr<StrengthProposal>>> active_{};
};

} // namespace c6::combat
