#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/ObjectInterfaces.hpp"
#include "GameCore/Rules/IInstance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"

#include <array>
#include <map>
#include <memory>
#include <span>
#include <string>

namespace Simulation::Policies { struct Rules; struct PlayerPolicies; }
namespace GameCore::Player { struct Diplomacy; }
namespace Simulation::CityRangeAttack { struct District; }
namespace Simulation::RangedOperations { struct District; }

namespace Simulation::Religion {
struct ReligionStats;
}

namespace GameCore::Player { struct Religion; }
namespace GameCore::Game { struct Religion; }

namespace Simulation::Religion {
std::int32_t GetNumHolySitesFollowingReligion(const ReligionStats&, bool founded_only,
                                             std::span<const GameCore::Player::Religion* const> ever_alive);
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

// Signed Q8. Bind live ever-alive players in manager order or supply a resolved count.
std::int32_t GetNumberHolyCitiesCombatBonus(const MeleeUnit*, const GameCore::Game::Religion&,
                                             std::span<const GameCore::Player::Religion* const> ever_alive);

struct StrengthRules : GameCore::Rules::IInstance {
    static StrengthRules* Get(const GameCore::Rules::Manager&);
    // The initialization store at offset 8 has no identified consumer.
    std::uint32_t state = 0;
    std::int32_t turn = 0;
    struct Player {
        const GameCore::Player::Diplomacy* diplomacy = nullptr;
        bool major = false;
    };
    std::map<std::int32_t, Player> players{};
    void Initialize() override;
    void InitializePostLoad() override;
    void Uninitialize() override;
    unsigned int GetID() const override;
    [[nodiscard]] std::int32_t GetPopulationDefenseBoost(std::int32_t population,
                                                        std::int32_t population_per_strength) const;
    [[nodiscard]] std::int32_t GetDiplomaticCombatBonus(const MeleeUnit*, CombatType) const;
    [[nodiscard]] std::int32_t GetEspionageCombatBonus(const MeleeUnit*, std::int32_t opponent) const;
};

std::int32_t GetGovernorAgainstDistrictCombatBonus(const MeleeUnit*);

// District queries with a live proposal ID supplied in the context.
std::int32_t GetAttackStrengthModifier(const MeleeUnit&, const RangedOperations::District&,
                                       bool ignore_ranged_penalty, const MeleeContext&);
std::int32_t GetDefenseStrengthModifier(const RangedOperations::District&, const MeleeUnit&,
                                        const MeleeContext&);
std::int32_t GetDefenseStrengthModifier(const MeleeUnit&, std::int32_t district_owner,
                                        bool barbarian, const MeleeContext&);

// Standalone queries create, use and release their own proposal.
std::int32_t GetAttackStrengthModifier(const MeleeUnit&, const MeleeUnit&, const GameCore::Map::IInstance::Plot*, MeleeContext);
std::int32_t GetAttackStrengthModifier(const MeleeUnit&, const RangedOperations::District&,
                                       bool ignore_ranged_penalty, const GameCore::Map::IInstance::Plot*, MeleeContext);
std::int32_t GetDefenseStrengthModifier(const MeleeUnit&, const MeleeUnit&, const GameCore::Map::IInstance::Plot*, MeleeContext);
std::int32_t GetDefenseStrengthModifier(const MeleeUnit&, const CityRangeAttack::District&,
                                        const GameCore::Map::IInstance::Plot*, MeleeContext);
std::int32_t GetDefenseStrengthModifier(const RangedOperations::District&, const MeleeUnit&,
                                        MeleeContext, GameEffects::CombatProposals&);

// Signed Q8. Bind the owner's created religion and holy-site count, or
// the loaded SLOT_MILITARY index and live cards, in MeleeContext::bonus.
std::int32_t GetNumberHolyCitiesCombatBonus(const MeleeUnit*, std::int32_t created_religion,
                                             std::int32_t following_holy_sites);
std::int32_t GetNumberMilitaryPoliciesCombatBonus(const MeleeUnit*, const Policies::Rules&,
                                                  const Policies::PlayerPolicies&,
                                                  std::optional<std::int32_t> military_slot);
std::int32_t GetNeighborCombatBonus(const MeleeUnit*, const MeleeContext&, bool attacking);

// Nullable unit inputs used by attack queries outside a fully formed combat.
std::int32_t GetAttackStrengthModifier(const MeleeUnit* attacker, const MeleeUnit* defender,
                                       const MeleeContext& context);

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2432f90 0x24b9270
struct AdjustUnitFlankingBonusModifier : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_Percent;
};

// Linux XP2 RVA 0x2433750 0x24ca070
struct AdjustUnitSupportBonusModifier : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_Percent;
};

} // namespace GameEffects::Effects

namespace Simulation::Combat {

struct PostCombatYield {
    std::int32_t yield, percent_defeated_strength, earlier_era_only, religious;
    PostCombatYield(std::int32_t type, std::int32_t percent, std::int32_t earlier, std::int32_t religion);

};

}

namespace GameEffects {

// Shares the participant view with the combat requirement leaves.
struct ProposedCombat : Simulation::Combat::ProposedCombat {
    // Linux XP2 RVA 0x242ff60
    ProposedCombat(const ProposedCombat&) = default;
    ProposedCombat(const Simulation::Combat::MeleeUnit&, const Simulation::Combat::MeleeUnit&, const GameCore::Map::IInstance::Plot*, Simulation::Combat::CombatType);
    ProposedCombat(std::int32_t district_owner, const Simulation::Combat::MeleeUnit&, const GameCore::Map::IInstance::Plot*, Simulation::Combat::CombatType);
    ProposedCombat(const Simulation::Combat::MeleeUnit&, std::int32_t district_owner, const GameCore::Map::IInstance::Plot*, Simulation::Combat::CombatType);
    ProposedCombat(const Simulation::Combat::MeleeUnit&, const GameCore::Map::IInstance::Plot*);
    void AdjustOpponentStrengthModifier(std::int32_t player, std::int32_t amount);
    const GameCore::Map::IInstance::Plot* plot;
    Simulation::Combat::CombatType type;
    std::int32_t attack = 0, defense = 0;
    bool can_capture = false;
    std::int32_t capture_type = -1;
    std::vector<Simulation::Combat::PostCombatYield> attack_yields{}, defense_yields{};

    void SetCaptureCombatUnits(bool value);
    [[nodiscard]] bool CanCaptureCombatUnits() const;
    void SetCaptureUnitType(std::int32_t value);
    [[nodiscard]] std::int32_t GetCaptureUnitType() const;

    [[nodiscard]] const std::vector<Simulation::Combat::PostCombatYield>& GetPostCombatYields(std::int32_t player) const;
    void AddPostCombatYield(std::int32_t player, std::int32_t yield, std::int32_t percent,
                            bool earlier_era_only, bool religious);
    void AdjustPlayerStrengthModifier(std::int32_t player, std::int32_t amount);

    ~ProposedCombat();
};

} // namespace GameEffects

namespace GameEffects::Objects {

struct ProposedCombat final : ModifierObject, IGameInterface, IProposedCombatInterface, IPlotInterface,
        Simulation::Modifiers::Events::GameContext {
    explicit ProposedCombat(const GameEffects::ProposedCombat&, Simulation::Modifiers::Events::Objects* = nullptr);
    Simulation::Modifiers::Events::ObjectInterface* QueryInterface(const Simulation::Modifiers::ObjectTypeId&, bool report) override;
    GameCore::Game::Instance* EditGame() override;
    const GameCore::Game::Instance* GetGame() const override;
    Simulation::Initialization::Initializer* GetInitializer() const override;
    bool IsFixedLocation() const override;
    Simulation::Modifiers::ObjectTypeId GetTypeId() const override;
    std::string GetName() const;
    std::string GetTypeName() const;
    bool Less(const ModifierObject&) const override;
    bool Equal(const ModifierObject&) const override;
    bool IsTemporary() const;
    [[nodiscard]] const Simulation::Modifiers::Events::Objects* Objects() const;
    GameEffects::ProposedCombat* EditCombat() override;
    const GameEffects::ProposedCombat* GetCombat() const override;
    GameEffects::PlotReference GetPlot() const override;
    const GameCore::Map::IInstance::Plot* GeometryPlot() const;
    std::int32_t GetPlotIndex() const override;
    Simulation::PlotCoord GetPlotLocation() const override;
private:
    GameEffects::ProposedCombat info_;
    Simulation::Modifiers::Events::Objects* objects_;

public:
    ~ProposedCombat() override;
    // XP2 declaration 0x23ef400
    // DWARF: virtual std::__1::string ToString() const;
    std::string ToString() const;
};

} // namespace GameEffects::Objects

namespace GameEffects {

struct CombatProposals {
    using Id = std::uint32_t;
    using Event = Simulation::Requirements::Signal<const Simulation::Modifiers::Object&>;
    explicit CombatProposals(ModifierSystem* system = nullptr);
    Simulation::Modifiers::Events::Objects* objects = nullptr;
    ~CombatProposals();
    CombatProposals(const CombatProposals&) = delete;
    CombatProposals& operator=(const CombatProposals&) = delete;
    std::function<void(Id, ProposedCombat&)> proposed{}, destroyed{};
    Id ProposeCombat(const ProposedCombat&);
    [[nodiscard]] const ProposedCombat* GetCombatInfo(Id) const;
    [[nodiscard]] Simulation::Modifiers::Modifiers GetModifiers(Id) const;
    [[nodiscard]] const Simulation::Modifiers::Objects& GetCollection() const;
    Event& GetCombatProposedEvent();
    GameCore::Message::Handle WhenPlayerCombatProposed(GameCore::PlayerTypes, Event::Callback);
    GameCore::Message::Handle WhenUnitCombatProposed(GameCore::Player::ComponentID, Event::Callback);
    void ForgetCombat(Id);
    void ForgetAllCombat();

private:
    void Destroy(const Simulation::Modifiers::Object&);
    Id serial_ = 0;
    ModifierSystem* system_;
    Event event_{};
    struct ComponentOrder {
        bool operator()(GameCore::Player::ComponentID a, GameCore::Player::ComponentID b) const;
    };
    std::map<GameCore::PlayerTypes, Event> by_player_{};
    std::map<GameCore::Player::ComponentID, Event, ComponentOrder> by_unit_{};

    GameCore::Message::Handle m_PlayerCombatProposedRouterHandle, m_UnitCombatProposedRouterHandle;
    Simulation::Modifiers::Objects active_{};
};

} // namespace GameEffects
