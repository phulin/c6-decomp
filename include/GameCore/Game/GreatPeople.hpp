#pragma once

#include "FAutoArchive.hpp"
#include "GameCore/ParentPtr.hpp"
#include "FixedPointT.hpp"

#include "GameCore/Game/Component/IInstance.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Player/YieldChangePerEarnedGreatPersonClassOnResourceType.hpp"
#include "GameCore/Player/GreatPersonEarnedBoost.hpp"
#include <EASTL/vector.h>
#include "XP2/Types.hpp"

#include "GameCore/Definition/Collections.hpp"
#include "Simulation/PlotYield/GreatPeople.hpp"
#include "Simulation/PlotYield/Player.hpp"
#include "Simulation/Economic.hpp"
#include "GameCore/Random.hpp"

#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <span>
#include <vector>

namespace Simulation { struct DistrictWork; }
namespace GameCore::Unit { struct Instance; }
namespace Simulation::Initialization { struct Initializer; }
namespace GameCore::Game { struct Signals; }
namespace Simulation::Initialization { struct GreatPeoplePointsStream; }
namespace Simulation { struct PlayerUpkeep; }

namespace Simulation::GreatPeople {

using Int = std::int32_t;
using Q8 = std::int32_t;
using Entry = PlotYield::TimelineEntry;
inline constexpr Int none = -1;

// Era IDs are resolved collection indexes. Techs, civics and Great People
// use the same chronology comparison, including the tie in favor of first.
// Linux XP2 RVA 0x26ade70
template<class Eras>
[[nodiscard]] Int GetMaxEra(const Eras& eras, Int first, Int second) {
    if (first < 0 || second < 0 || std::size_t(first) >= eras.size()
        || std::size_t(second) >= eras.size()) return none;
    return eras[first].chronology >= eras[second].chronology ? first : second;
}

// The shared era rule uses the same collection indices across gameplay systems.
template<class Eras>
[[nodiscard]] Int GetNextEra(const Eras& eras, Int current) {
    if (current < 0 || std::size_t(current) >= eras.size()) return current;
    Int next = current, lowest = std::numeric_limits<Int>::max();
    for (Int id = 0; std::size_t(id) < eras.size(); ++id) {
        if (eras[id].chronology > eras[current].chronology && eras[id].chronology < lowest) {
            lowest = eras[id].chronology;
            next = id;
        }
    }
    return next;
}

struct Era {
    Int chronology, base_cost;
};

struct PersonClass {
    Int pseudo_yield = none;
    std::vector<Int> exclusions{};
    std::optional<Int> max_player_instances{};
    bool available_in_timeline = true;
    bool generate_duplicates = false;
    bool has_unit = true;
    bool found_religion = false;
    Int unit = none, district = none; // Collection indices for grants
};

struct Individual {
    Int person_class, era;
    Int action_charges = 0;
    bool birth_modifiers = false; // Resolved nonempty birth modifier query
    std::optional<std::uint32_t> hash{};
};

struct MapLimit {
    Int person_class;
    std::optional<Int> max_world_instances;
};

struct PointRule {
    Int source, person_class, points; // Resolved district or building and whole points
};

struct ProjectPointRule {
    Int project, person_class, points;
    Int model = none, parameter = 0;
};

struct District {
    Int type;
    bool complete = true, pillaged = false;
    Int plot_index = none; // Resolved city plot index
    std::vector<Q8> changes{};
    Int multiplier = 0, adjuster = 0;
    DistrictWork* instance = nullptr; // Live construction and point state, when bound.

    [[nodiscard]] Q8 GetGreatPersonPointChange(Int type) const;
    [[nodiscard]] Int GetGreatPersonPointMultiplier() const;
    [[nodiscard]] Int GetGreatPersonPointAdjuster() const;
};

struct HappinessBonus {
    Happiness happiness;
    Int person_class, amount;
};

struct CityView {
    std::span<const District> districts{};
    const GameCore::City::Citizens* citizens = nullptr;
    const GameCore::City::Buildings* buildings = nullptr;
    Int bonus_percent = 0;
    Happiness happiness = Happiness::None;
    std::span<const HappinessBonus> happiness_bonuses{};
    // Null for a city without CityBuild AI.
    std::vector<Q8>* pseudo_yields = nullptr;
    GameCore::City::Instance* record = nullptr; // Live bonus percent and happiness entries.

    [[nodiscard]] Int GetGreatPersonPointBonusPercent() const;
    [[nodiscard]] Q8 GetCityHappinessGreatPersonModifier(Happiness state, Int type) const;
};

struct Player {
    Int id = none;
    bool alive = false;
    std::optional<bool> can_earn_great_people{}; // Absent civilization level
    bool human = true;
    Int government_percent = 0; // Government bonus 0xf8705d00
    std::span<const CityView> cities{};
    // Missing leader or civilization definitions skip both trait tests.
    std::optional<std::vector<Int>> leader_traits{}, civilization_traits{};
    std::function<bool(Int type)> has_spawn_location{};
    PlotYield::Player* plot_player = nullptr;
    GameCore::Player::Instance* instance = nullptr;
};

}

namespace GameCore::Game { struct GreatPeople; }

namespace Simulation::GreatPeople {
struct GreatGrants;

using GreatPersonEarnedBoost = GameCore::Player::GreatPersonEarnedBoost;

}

namespace GameCore::Player {

class GreatPeoplePoints {
public:
    explicit GreatPeoplePoints(GameCore::Game::GreatPeople& game);
    GreatPeoplePoints(GameCore::Game::GreatPeople& game, Simulation::ArchiveSync& sync); // Unattached, before Initialize.
    // Keep definition counts stable between resets.
    GreatPeoplePoints(GameCore::Game::GreatPeople& game, Simulation::GreatPeople::Player* owner);
    std::uint64_t archive_id = UINT32_MAX;
    void Initialize(Simulation::GreatPeople::Player& owner);
    void Uninitialize();
    void Reset();
    [[nodiscard]] Simulation::GreatPeople::Player* GetPlayer() const;
    [[nodiscard]] Simulation::GreatPeople::Player& EditPlayer();
    void OnProjectAdvanced(Simulation::GreatPeople::Int project, std::uint32_t city, const Instance& listener);
    void OnGreatPersonCreated(const GameCore::Unit::Instance& unit, Simulation::GreatPeople::Int person, Simulation::GreatPeople::Int yield, Simulation::GreatPeople::Int percent,
                              Simulation::PlayerUpkeep&, GameCore::Random& gameplay);
    [[nodiscard]] std::vector<Simulation::GreatPeople::GreatPersonEarnedBoost> GetGreatPersonEarnedBoosts(Simulation::GreatPeople::Int type) const;

    void AddGreatPersonEarnedBoost(Simulation::GreatPeople::Int type, bool tech_boost, bool other_players);
    void RemoveGreatPersonEarnedBoost(Simulation::GreatPeople::Int type, bool tech_boost, bool other_players);
    [[nodiscard]] bool CanEarnPoints() const;
    [[nodiscard]] bool IsGreatPersonClassNoPoints(Simulation::GreatPeople::Int type) const;
    void SetGreatPersonClassNoPoints(Simulation::GreatPeople::Int type, bool blocked);
    [[nodiscard]] Simulation::GreatPeople::Int GetFreeGreatPersonPoints() const;
    void ChangeFreeGreatPersonPoints(Simulation::GreatPeople::Int delta);
    [[nodiscard]] Simulation::GreatPeople::Int GetPointsRefundPercent() const;
    void ChangePointsRefundPercent(Simulation::GreatPeople::Int delta);
    [[nodiscard]] Simulation::GreatPeople::Int GetPatronageDiscountPercent(Simulation::GreatPeople::Int yield) const;
    void ChangePatronageDiscountPercent(Simulation::GreatPeople::Int yield, Simulation::GreatPeople::Int delta);
    [[nodiscard]] bool IsNoPatronageWith(Simulation::GreatPeople::Int yield) const;
    void SetNoPatronageWith(Simulation::GreatPeople::Int yield, bool blocked);
    [[nodiscard]] Simulation::GreatPeople::Q8 GetPointsTotal(Simulation::GreatPeople::Int type) const;
    void SetPointsTotal(Simulation::GreatPeople::Int type, Simulation::GreatPeople::Q8 amount);
    void ChangePointsTotal(Simulation::GreatPeople::Int type, Simulation::GreatPeople::Q8 delta);
    [[nodiscard]] Simulation::GreatPeople::Q8 GetPointsEarnedThisTurn(Simulation::GreatPeople::Int type) const;
    [[nodiscard]] Simulation::GreatPeople::Q8 GetBonusPointsPerTurn(Simulation::GreatPeople::Int type) const;
    void SetBonusPointsPerTurn(Simulation::GreatPeople::Int type, Simulation::GreatPeople::Q8 amount);
    void ChangeBonusPointsPerTurn(Simulation::GreatPeople::Int type, Simulation::GreatPeople::Q8 delta);
    [[nodiscard]] Simulation::GreatPeople::Int GetBonusPointsPerTurnPercent(Simulation::GreatPeople::Int type) const;
    void ChangeBonusPointsPerTurnPercent(Simulation::GreatPeople::Int type, Simulation::GreatPeople::Int delta);
    [[nodiscard]] Simulation::GreatPeople::Q8 CalculatePointsPerTurn(Simulation::GreatPeople::Int type);
    [[nodiscard]] Simulation::GreatPeople::Q8 GetCachedPointsPerTurn(Simulation::GreatPeople::Int type) const;
    void DoTurn();
    [[nodiscard]] Simulation::GreatPeople::Q8 GetFaithFromUnusedGreatPeoplePoints() const;
    [[nodiscard]] Simulation::GreatPeople::Q8 GetYieldModifierPerEarnedGreatPerson(Simulation::GreatPeople::Int yield) const;
    void SetYieldModifierPerEarnedGreatPerson(Simulation::GreatPeople::Int yield, Simulation::GreatPeople::Q8 amount);
    void ChangeYieldModifierPerEarnedGreatPerson(Simulation::GreatPeople::Int yield, Simulation::GreatPeople::Q8 delta);
    [[nodiscard]] Simulation::GreatPeople::Q8 GetYieldModifierFromEarnedGreatPeople(Simulation::GreatPeople::Int yield) const;

private:
    friend struct Simulation::Initialization::GreatPeoplePointsStream;
    GameCore::Game::GreatPeople& game;
    Simulation::GreatPeople::Player* player;
    GreatPeoplePoints(Simulation::ArchiveSync*, GameCore::Game::GreatPeople&);
    FAutoArchiveClassContainer<GreatPeoplePoints> m_syncArchive;
    FAutoVariable<eastl::vector<FixedPointT<8>>, GreatPeoplePoints> m_axPointsTotal{"m_axPointsTotal", m_syncArchive};
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0>>, GreatPeoplePoints> m_axPointsEarnedThisTurn{"m_axPointsEarnedThisTurn", m_syncArchive};
    FAutoVariable<eastl::vector<FixedPointT<8>>, GreatPeoplePoints> m_axBonusPointsPerTurn{"m_axBonusPointsPerTurn", m_syncArchive};
    FAutoVariable<eastl::vector<int>, GreatPeoplePoints> m_aiBonusPointsPerTurnPercent{"m_aiBonusPointsPerTurnPercent", m_syncArchive};
    FAutoVariable<int, GreatPeoplePoints> m_iFreeGreatPersonPoints{"m_iFreeGreatPersonPoints", m_syncArchive};
    FAutoVariable<int, GreatPeoplePoints> m_iPointsRefundPercent{"m_iPointsRefundPercent", m_syncArchive};
    FAutoVariable<eastl::vector<int>, GreatPeoplePoints> m_aiPatronageDiscountPercent{"m_aiPatronageDiscountPercent", m_syncArchive};
    FAutoVariable<eastl::vector<FixedPointT<8>>, GreatPeoplePoints> m_axYieldModifierPerEarnedGreatPerson{"m_axYieldModifierPerEarnedGreatPerson", m_syncArchive};
    FAutoVariable<eastl::vector<YieldChangePerEarnedGreatPersonClassOnResourceType>, GreatPeoplePoints> m_aYieldChangePerEarnedGreatPersonClass{"m_aYieldChangePerEarnedGreatPersonClass", m_syncArchive};
    FAutoVariable<bool, GreatPeoplePoints> m_bNoPatronageFaith{"m_bNoPatronageFaith", m_syncArchive};
    FAutoVariable<bool, GreatPeoplePoints> m_bNoPatronageGold{"m_bNoPatronageGold", m_syncArchive};
    FAutoVariable<eastl::vector<GreatPersonEarnedBoost>, GreatPeoplePoints> m_aGreatPersonBoostList{"m_aGreatPersonBoostList", m_syncArchive};
    FAutoVariable<eastl::vector<GreatPersonClassTypes>, GreatPeoplePoints> m_aGreatPersonClassNoPoints{"m_aGreatPersonClassNoPoints", m_syncArchive};
    ParentPtr<Instance> m_pPlayer;
    std::shared_ptr<Simulation::PlotYield::ResourceModifiers> modifier_view;
    eastl::vector<FixedPointT<8>>& totals = m_axPointsTotal.m_value;
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0>>& earned = m_axPointsEarnedThisTurn.m_value;
    eastl::vector<FixedPointT<8>>& bonus = m_axBonusPointsPerTurn.m_value;
    eastl::vector<int>& bonus_percent = m_aiBonusPointsPerTurnPercent.m_value;
    int& free_points = m_iFreeGreatPersonPoints.m_value;
    int& refund_percent = m_iPointsRefundPercent.m_value;
    eastl::vector<int>& patronage_discounts = m_aiPatronageDiscountPercent.m_value;
    eastl::vector<FixedPointT<8>>& yield_modifiers = m_axYieldModifierPerEarnedGreatPerson.m_value;
    eastl::vector<YieldChangePerEarnedGreatPersonClassOnResourceType>& resource_modifiers = m_aYieldChangePerEarnedGreatPersonClass.m_value;
    bool& no_faith = m_bNoPatronageFaith.m_value;
    bool& no_gold = m_bNoPatronageGold.m_value;
public:
    eastl::vector<GreatPersonEarnedBoost>& earned_boosts = m_aGreatPersonBoostList.m_value;
private:
    eastl::vector<GreatPersonClassTypes>& blocked_classes = m_aGreatPersonClassNoPoints.m_value;

    [[nodiscard]] Simulation::GreatPeople::Q8 apply_bonuses(Simulation::GreatPeople::Int type, Simulation::GreatPeople::Q8 total) const;

public:
    // XP2 declaration 0x2b33f70
    ~GreatPeoplePoints();
};

} // namespace GameCore::Player

namespace Simulation::GreatPeople {

struct Rejection {
    Int individual, player;
    Rejection();
    Rejection(Int person, Int owner);
    [[nodiscard]] bool MatchesIndividual(Int person) const;

    public:
        // XP2 declaration 0x29ce450
        // DWARF: AutoVariableString toString() const;
        AutoVariableString toString() const;
    };

struct NewPersonInitializationParameters {
    bool finish_moves, outside_timeline;
    Int yield, percent;
    NewPersonInitializationParameters();
};

struct GuaranteeEntry {
    Int person_class, player, era;
    GuaranteeEntry();
    GuaranteeEntry(Int type, Int recipient, Int required_era);

    public:
        // XP2 declaration 0x29ce4d0
        // DWARF: AutoVariableString toString() const;
        AutoVariableString toString() const;
    };

struct Listeners {
    Listeners() = default;
    Listeners(const Listeners&) = delete;
    Listeners& operator=(const Listeners&) = delete;
    ~Listeners();
    std::function<void()> points{}, game_era{}, player_era{};
    void Clear();
};

using Individuals = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>;

}

namespace GameCore::Game {

struct GreatPeople final : Component::IInstance {
    GreatPeople();
    ~GreatPeople() override;
    static const GreatPeople* Get(const Simulation::Components::Game&);
    static GreatPeople* Edit(Simulation::Components::Game&);
    static void RegisterComponent(Simulation::Components::Game&, const char*, GameCore::Game::CreateComponentFunc);
    static std::unique_ptr<GreatPeople> CreateComponent();

    std::uint64_t archive_id;
    bool timeline_initialized = false;
    Simulation::PlotYield::GreatPeople past{};
    std::vector<Simulation::GreatPeople::Entry> present{};
    std::vector<Simulation::GreatPeople::Rejection> rejections{};
    std::vector<Simulation::GreatPeople::GuaranteeEntry> guarantees{};
    Simulation::GreatPeople::Listeners listeners{};

    static GreatPeople& Edit();
    void LoadIndividuals(const Simulation::GreatPeople::Individuals&, std::function<bool(Simulation::GreatPeople::Int)> has_birth_modifiers = {});
    // Class, individual and era definitions in collection order.
    std::vector<Simulation::GreatPeople::PersonClass> classes{};
    std::vector<Simulation::GreatPeople::Individual> individuals{};
    std::vector<Simulation::GreatPeople::Era> eras{};
    std::vector<Simulation::GreatPeople::PointRule> district_rules{}, citizen_rules{}, building_rules{};
    std::vector<Simulation::GreatPeople::MapLimit> map_limits{};
    std::span<const GameCore::Definition::Project> projects{};
    std::vector<Simulation::GreatPeople::ProjectPointRule> project_rules{}; // Reference order, null class for unresolved rows.
    std::vector<Simulation::GreatPeople::Int> belief_classes{};
    bool has_game = true, has_map_definition = true;
    Simulation::GreatPeople::Int start_era = Simulation::GreatPeople::none, current_era = Simulation::GreatPeople::none, turn = Simulation::GreatPeople::none;
    Simulation::Economic economic{100};
    Simulation::GreatPeople::Int purchase_divisor = 5, yield_modifier_cap = 30;
    float faith_per_unused_point = 1.0f;
    std::size_t yield_count = 6;
    GameCore::Random* gameplay = nullptr;

    std::vector<GameCore::Player::GreatPeoplePoints*> alive{}; // Player manager order
    std::function<void(Simulation::GreatPeople::Int player, Simulation::GreatPeople::Int type, Simulation::GreatPeople::Q8 total, Simulation::GreatPeople::Q8 delta)> points_changed{};
    std::function<void(Simulation::GreatPeople::Int player)> report_points{}; // 0x884c48ce
    std::function<void(Simulation::GreatPeople::Int player)> notify_claim{}; // 0xeb9cfe56
    std::function<void()> report_timeline{}; // 0x49ebbfc5
    // With no live roster the legacy spawn and recruitment callbacks remain available.
    Simulation::GreatPeople::GreatGrants* grants = nullptr;
    bool has_game_effects = true;
    std::function<bool(Simulation::GreatPeople::Entry&, Simulation::GreatPeople::Int player)> grant_person{};

    Simulation::Initialization::Initializer* session = nullptr;
    std::function<void()> initialize_logging{};
    void Initialize(GameCore::Game::IInstance*) override;
    void Initialize(Simulation::Initialization::Initializer*, bool has_game_eras);
    void Reset();
    void Uninitialize() override;
    void SubscribeToSignals(bool has_game_eras);
    void UnsubscribeFromSignals();
    void OnGameEraChanged(Simulation::GreatPeople::Int previous, Simulation::GreatPeople::Int next);
    void OnPlayerEraChanged(Simulation::GreatPeople::Int player, Simulation::GreatPeople::Int previous, Simulation::GreatPeople::Int next);

    [[nodiscard]] const Simulation::GreatPeople::Individual* IndividualAt(std::uint32_t key) const;
    [[nodiscard]] const Simulation::GreatPeople::Individual* FindIndividual(std::uint32_t key) const;
    [[nodiscard]] Simulation::GreatPeople::Int GetIndividualTypeIndex(std::uint32_t key) const;
    [[nodiscard]] Simulation::GreatPeople::Int GetIndividualIndex(std::uint32_t key) const;
    [[nodiscard]] Simulation::GreatPeople::Int CountPeopleReceivedByPlayerInEra(Simulation::GreatPeople::Int era, Simulation::GreatPeople::Int player) const;
    [[nodiscard]] Simulation::GreatPeople::Int GetPersonBeenRecruitedBy(Simulation::GreatPeople::Int person) const;
    [[nodiscard]] Simulation::GreatPeople::Int GetLastEra() const;
    [[nodiscard]] Simulation::GreatPeople::Int GetNextEra(Simulation::GreatPeople::Int era) const;
    [[nodiscard]] Simulation::GreatPeople::Int AdjustForGameSpeed(Simulation::GreatPeople::Int cost) const;
    [[nodiscard]] Simulation::GreatPeople::Int CalculatePersonCost(Simulation::GreatPeople::Int type, Simulation::GreatPeople::Int era) const;
    [[nodiscard]] Simulation::GreatPeople::Int CalculateNewPersonEra() const;
    [[nodiscard]] bool IsPersonAnywhereInTimeline(Simulation::GreatPeople::Int person) const;
    [[nodiscard]] bool IsPersonClaimedAnywhereInTimeline(Simulation::GreatPeople::Int person, Simulation::GreatPeople::Int player) const;
    [[nodiscard]] Simulation::GreatPeople::Int CountPeopleAnywhereInTimeline(Simulation::GreatPeople::Int type) const;
    [[nodiscard]] Simulation::GreatPeople::Int GetMaximumPeopleAllowedInTimeline(Simulation::GreatPeople::Int type, bool ignore_map) const;
    void FindNewPeopleCandidates(Simulation::GreatPeople::Int type, Simulation::GreatPeople::Int era, bool ignore_map, Simulation::GreatPeople::Int player,
                                 std::vector<Simulation::GreatPeople::Int>& candidates) const;
    [[nodiscard]] Simulation::GreatPeople::Entry RollNewPerson(Simulation::GreatPeople::Int type, Simulation::GreatPeople::Int era, bool ignore_map, Simulation::GreatPeople::Int player);
    void InitializeTimeline(bool already_initialized);
    bool RemoveAndReplacePerson(Simulation::GreatPeople::Entry& entry);
    [[nodiscard]] const Simulation::GreatPeople::Entry* GetAvailablePersonForClass(Simulation::GreatPeople::Int type) const;
    [[nodiscard]] Simulation::GreatPeople::Entry* EditAvailablePersonForClass(Simulation::GreatPeople::Int type);
    [[nodiscard]] const Simulation::GreatPeople::Entry* GetAvailablePerson(Simulation::GreatPeople::Int person) const;
    [[nodiscard]] Simulation::GreatPeople::Entry* EditAvailablePerson(Simulation::GreatPeople::Int person);
    [[nodiscard]] bool IsClassAvailable(GameCore::GreatPersonClassTypes eClass) const;
    [[nodiscard]] Simulation::GreatPeople::Int GetAvailablePersonByClass(Simulation::GreatPeople::Int type) const;
    [[nodiscard]] Simulation::GreatPeople::Int GetAvailablePersonEraByClass(Simulation::GreatPeople::Int type) const;
    [[nodiscard]] Simulation::GreatPeople::Int GetNumActiveClaims(Simulation::GreatPeople::Int player) const;
    [[nodiscard]] Simulation::GreatPeople::Int GetClassOfIndividual(Simulation::GreatPeople::Int person) const;
    [[nodiscard]] bool CanEverEarnClass(const GameCore::Player::GreatPeoplePoints& points, Simulation::GreatPeople::Int type, bool spawn) const;
    [[nodiscard]] bool CanEverEarnIndividual(const GameCore::Player::GreatPeoplePoints& points, Simulation::GreatPeople::Int person) const;
    [[nodiscard]] Simulation::GreatPeople::Int GetRecruitCost(const GameCore::Player::GreatPeoplePoints& points, Simulation::GreatPeople::Int person) const;
    [[nodiscard]] Simulation::GreatPeople::Int GetRejectCost(const GameCore::Player::GreatPeoplePoints& points, Simulation::GreatPeople::Int person) const;
    [[nodiscard]] bool CanRecruitPerson(const GameCore::Player::GreatPeoplePoints& points, Simulation::GreatPeople::Int person) const;
    [[nodiscard]] bool CanClaimPerson(const GameCore::Player::GreatPeoplePoints& points, Simulation::GreatPeople::Int person) const;
    [[nodiscard]] bool CanRejectPerson(const GameCore::Player::GreatPeoplePoints& points, Simulation::GreatPeople::Int person) const;
    void OnGreatPersonPointsChanged(GameCore::Player::GreatPeoplePoints* points, Simulation::GreatPeople::Int type, Simulation::GreatPeople::Q8 total, Simulation::GreatPeople::Q8 delta);
    void ClaimPerson(GameCore::Player::GreatPeoplePoints& points, Simulation::GreatPeople::Int person);
    void RecruitPerson(GameCore::Player::GreatPeoplePoints& points, Simulation::GreatPeople::Int person);
    [[nodiscard]] Simulation::PlotCoord GetBestSpawnLocation(Simulation::GreatPeople::Int type, Simulation::GreatPeople::Int player) const;
    [[nodiscard]] bool HasPassiveEffect(Simulation::GreatPeople::Int person) const;
    bool CreatePerson(Simulation::GreatPeople::Int player, std::uint32_t key, const Simulation::PlotCoord& location);
    bool GrantPerson(Simulation::GreatPeople::Entry& entry, Simulation::GreatPeople::Int player, Simulation::GreatPeople::NewPersonInitializationParameters parameters = {});
    bool AwardFreePersonByClass(Simulation::GreatPeople::Int player, Simulation::GreatPeople::Int type);
    void AddGuarantee(Simulation::GreatPeople::Int player, Simulation::GreatPeople::Int type, Simulation::GreatPeople::Int era);
    void CheckGuarantees(Simulation::GreatPeople::Int era, Simulation::GreatPeople::Int player);
    [[nodiscard]] Simulation::GreatPeople::Int GetPatronizeCost(const GameCore::Player::GreatPeoplePoints&, Simulation::GreatPeople::Int person, Simulation::GreatPeople::Int yield) const;
    [[nodiscard]] bool CanPatronizePerson(const GameCore::Player::GreatPeoplePoints&, Simulation::GreatPeople::Int person, Simulation::GreatPeople::Int yield) const;
    void PatronizePerson(GameCore::Player::GreatPeoplePoints&, Simulation::GreatPeople::Int person, Simulation::GreatPeople::Int yield);
    void RejectPerson(GameCore::Player::GreatPeoplePoints& points, Simulation::GreatPeople::Int person);
    void CheckLapsedClaims();

public:
    class TimelineEntry;
    // XP2 declaration 0x29ceaa0
    void InitializeLogging() const;
    // XP2 declaration 0x29d0d70
    void GetEarnConditionsText(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual, String::Basic & sText) const;
    // XP2 declaration 0x29d0e10
    void GetActionNameText(GameCore::GreatPersonIndividualTypes eIndividual, String::Basic & sText, bool bIncludePastGreatWorks) const;
    // XP2 declaration 0x29d0fb0
    void GetActionUsageText(GameCore::GreatPersonIndividualTypes eIndividual, String::Basic & sText, bool bIncludePastGreatWorks) const;
    // XP2 declaration 0x29d1c90
    void GetActionEffectText(GameCore::GreatPersonIndividualTypes eIndividual, String::Basic & sText, bool bIncludePastGreatWorks) const;
    // XP2 declaration 0x29d20e0
    void GetPassiveNameText(GameCore::GreatPersonIndividualTypes eIndividual, String::Basic & sText) const;
    // XP2 declaration 0x29d2240
    void GetPassiveEffectText(GameCore::GreatPersonIndividualTypes eIndividual, String::Basic & sText) const;
    // XP2 declaration 0x29d2e40
    // DWARF: void LogPersonAddedToPresentTimeline(const GameCore::Game::GreatPeople::TimelineEntry & kEntry) const;
    void LogPersonAddedToPresentTimeline(const TimelineEntry & kEntry) const;
    // XP2 declaration 0x29d3040
    // DWARF: void LogPersonGrantedToPlayer(const GameCore::Game::GreatPeople::TimelineEntry & kEntry) const;
    void LogPersonGrantedToPlayer(const TimelineEntry & kEntry) const;
    // XP2 declaration 0x29d32c0
    // DWARF: void LogEvent(const char * sEvent, const GameCore::Game::GreatPeople::TimelineEntry & kEntry) const;
    void LogEvent(const char * sEvent, const TimelineEntry & kEntry) const;
};

} // namespace GameCore::Game

namespace Simulation::GreatPeople {

// Native construction order differs from the shared aggregate's storage order.
[[nodiscard]] Entry NewTimelineEntry();
[[nodiscard]] Entry NewTimelineEntry(Int person, Int type, Int era, Int cost);
[[nodiscard]] Int ChooseAtRandom(std::span<const Int> candidates, GameCore::Random& gameplay);

} // namespace Simulation::GreatPeople

namespace GameCore::Game {

class GreatPeople::TimelineEntry {
public:
    // XP2 declaration 0x29ce2d0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x29ce340
    String::Basic toLogString() const;
private:
    GameCore::GreatPersonIndividualTypes m_eIndividual;  // 0x0
    GameCore::GreatPersonClassTypes m_eClass;  // 0x4
    GameCore::EraTypes m_eEra;  // 0x8
    int m_iCost;  // 0xc
    GameCore::PlayerTypes m_eClaimant;  // 0x10
    int m_iTurnGranted;  // 0x14
};

} // namespace GameCore::Game
