#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/events/object_interfaces.hpp"
#include "c6/components/game_components.hpp"
#include "c6/healing.hpp"
#include "c6/modifiers/modifiers.hpp"

#include <array>
#include <map>
#include <memory>
#include <span>
#include <string>

namespace c6::policies { struct Rules; struct PlayerPolicies; }
namespace c6::diplomacy { struct PlayerDiplomacy; }
namespace c6::city_range_attack { struct District; }
namespace c6::ranged_operations { struct District; }

namespace c6::religion {
struct ReligionStats;
struct PlayerReligion;
struct GameReligion;
std::int32_t GetNumHolySitesFollowingReligion(const ReligionStats&, bool founded_only,
                                             std::span<const PlayerReligion* const> ever_alive);
}

namespace c6::combat {

// Signed Q8. Bind live ever-alive players in manager order or supply a resolved count.
std::int32_t GetNumberHolyCitiesCombatBonus(const MeleeUnit*, const religion::GameReligion&,
                                             std::span<const religion::PlayerReligion* const> ever_alive);

struct StrengthRules : components::Component {
    static StrengthRules* Get(const components::RuleManager&);
    // The initialization store at offset 8 has no identified consumer.
    std::uint32_t state = 0;
    std::int32_t turn = 0;
    struct Player {
        const diplomacy::PlayerDiplomacy* diplomacy = nullptr;
        bool major = false;
    };
    std::map<std::int32_t, Player> players{};
    void Initialize() override;
    void InitializePostLoad() override;
    [[nodiscard]] std::int32_t GetPopulationDefenseBoost(std::int32_t population,
                                                        std::int32_t population_per_strength) const;
    [[nodiscard]] std::int32_t GetDiplomaticCombatBonus(const MeleeUnit*, CombatType) const;
    [[nodiscard]] std::int32_t GetEspionageCombatBonus(const MeleeUnit*, std::int32_t opponent) const;
};

std::int32_t GetGovernorAgainstDistrictCombatBonus(const MeleeUnit*);

// District queries with a live proposal ID supplied in the context.
std::int32_t GetAttackStrengthModifier(const MeleeUnit&, const ranged_operations::District&,
                                       bool ignore_ranged_penalty, const MeleeContext&);
std::int32_t GetDefenseStrengthModifier(const ranged_operations::District&, const MeleeUnit&,
                                        const MeleeContext&);
std::int32_t GetDefenseStrengthModifier(const MeleeUnit&, std::int32_t district_owner,
                                        bool barbarian, const MeleeContext&);

// Standalone queries create, use and release their own proposal.
std::int32_t GetAttackStrengthModifier(const MeleeUnit&, const MeleeUnit&, const Map::Plot*, MeleeContext);
std::int32_t GetAttackStrengthModifier(const MeleeUnit&, const ranged_operations::District&,
                                       bool ignore_ranged_penalty, const Map::Plot*, MeleeContext);
std::int32_t GetDefenseStrengthModifier(const MeleeUnit&, const MeleeUnit&, const Map::Plot*, MeleeContext);
std::int32_t GetDefenseStrengthModifier(const MeleeUnit&, const city_range_attack::District&,
                                        const Map::Plot*, MeleeContext);
std::int32_t GetDefenseStrengthModifier(const ranged_operations::District&, const MeleeUnit&,
                                        MeleeContext, CombatProposals&);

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

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432f90
    void Destruct();
    // XP2 declaration 0x24b9270
    static void Construct();
};

struct AdjustUnitSupportBonusModifier {
    std::int32_t amount = 0;
    bool Initialize(std::optional<std::int32_t> percent_q8);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433750
    void Destruct();
    // XP2 declaration 0x24ca070
    static void Construct();
};

struct PostCombatYield {
    std::int32_t yield, percent_defeated_strength, earlier_era_only, religious;
    // Linux XP2 RVA 0x242ab40
    PostCombatYield(std::int32_t type, std::int32_t percent, std::int32_t earlier, std::int32_t religion)
        : yield(type), percent_defeated_strength(percent), earlier_era_only(earlier), religious(religion) {}

};

// Shares the participant view with the combat requirement leaves.
struct StrengthProposal : ProposedCombat {
    // Linux XP2 RVA 0x242ff60
    StrengthProposal(const StrengthProposal&) = default;
    StrengthProposal(const MeleeUnit&, const MeleeUnit&, const Map::Plot*, CombatType);
    StrengthProposal(std::int32_t district_owner, const MeleeUnit&, const Map::Plot*, CombatType);
    StrengthProposal(const MeleeUnit&, std::int32_t district_owner, const Map::Plot*, CombatType);
    StrengthProposal(const MeleeUnit&, const Map::Plot*);
    void AdjustOpponentStrengthModifier(std::int32_t player, std::int32_t amount);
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

public:
    // XP2 declaration 0x242ffd0
    void Destruct();
};

struct ProposedCombatInterface : modifiers::events::ObjectInterface {
    virtual StrengthProposal& EditCombat() = 0;
    virtual const StrengthProposal& GetCombat() const = 0;
};

struct ProposalObject final : modifiers::ModifierObject, modifiers::events::GameInterface,
                              ProposedCombatInterface, modifiers::events::PlotInterface {
    explicit ProposalObject(const StrengthProposal&, modifiers::events::Objects* = nullptr);
    modifiers::events::ObjectInterface* QueryInterface(const modifiers::ObjectTypeId&, bool report);
    initialization::Initializer* EditGame() override;
    const initialization::Initializer* GetGame() const override;
    bool IsFixedLocation() const;
    modifiers::ObjectTypeId GetTypeId() const override;
    std::string GetName() const;
    std::string GetTypeName() const;
    bool Less(const ModifierObject&) const override;
    bool Equal(const ModifierObject&) const override;
    bool IsTemporary() const;
    [[nodiscard]] const modifiers::events::Objects* Objects() const { return objects_; }
    StrengthProposal& EditCombat() override;
    const StrengthProposal& GetCombat() const override;
    const Map::Plot* GetPlot() const override;
    std::int32_t GetPlotIndex() const override;
    PlotCoord GetPlotLocation() const override;
private:
    StrengthProposal info_;
    modifiers::events::Objects* objects_;

public:
    // XP2 declaration 0x23ef200
    // XP2 declaration 0x23ef250
    void Destruct();
    // XP2 declaration 0x23ef400
    // DWARF: virtual std::__1::string ToString() const;
    std::string ToString() const;
};

struct CombatProposals {
    using Id = std::uint32_t;
    using Event = requirements::Signal<const modifiers::Object&>;
    explicit CombatProposals(modifiers::ModifierSystem* system = nullptr);
    modifiers::events::Objects* objects = nullptr;
    CombatProposals(const CombatProposals&) = delete;
    CombatProposals& operator=(const CombatProposals&) = delete;
    std::function<void(Id, StrengthProposal&)> proposed{}, destroyed{};
    Id ProposeCombat(const StrengthProposal&);
    [[nodiscard]] const StrengthProposal* GetCombatInfo(Id) const;
    [[nodiscard]] modifiers::Modifiers GetModifiers(Id) const;
    [[nodiscard]] const modifiers::Objects& GetCollection() const;
    Event& GetCombatProposedEvent();
    requirements::Unsubscribe WhenPlayerCombatProposed(std::int32_t, Event::Callback);
    requirements::Unsubscribe WhenUnitCombatProposed(ParticipantID, Event::Callback);
    void ForgetCombat(Id);
    void ForgetAllCombat();

private:
    void Destroy(const modifiers::Object&);
    Id serial_ = 0;
    modifiers::ModifierSystem* system_;
    modifiers::Objects active_{};
    Event event_{};
    std::map<std::int32_t, Event> by_player_{};
    std::map<ParticipantID, Event> by_unit_{};

public:
    // XP2 declaration 0x23ca3a0
    void Destruct();
};

} // namespace c6::combat
