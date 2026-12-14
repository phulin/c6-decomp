#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/Unit/Movement.hpp"
#include "GameCore/Random.hpp"

#include <cstdint>
#include <functional>
#include <optional>
#include <span>
#include <string_view>
#include <utility>
#include <vector>

namespace Simulation::SpyOperations { struct Types; }
namespace GameCore::Rules::Espionage::Shared { struct Instance; }
namespace GameCore::Player { struct Instance; }
namespace Simulation::Elimination { struct Captivity; }
namespace GameCore::City { struct Instance; }
namespace GameCore::AI::Control { struct Manager; }

namespace Simulation {
struct TurnUnit;
namespace Combat { struct MeleeUnit; }
}

namespace GameCore::Unit { struct Instance; }

namespace Simulation {
namespace Initialization { struct StartingGrants; struct GrantPlayer; }

struct CityWithSources {
    WorkerCityID city;
    std::int32_t expires;
    bool operator==(const CityWithSources&) const = default;
};

}

namespace GameCore::Player {

struct OffMapSpy {
    std::uint32_t type_hash = 0;
    std::int32_t name = -1, level = 1, experience = 0, return_turn = 0;
    std::uint32_t controller = UINT32_MAX;
    Simulation::PlotCoord destination{-9999, -9999};
    std::int32_t destination_owner = -1;
    std::vector<std::int32_t> promotions{};
    // The native default constructor leaves the old ID unwritten.
    Simulation::Movement::Id previous_id = UINT32_MAX;

    // Linux XP2 RVA 0x2af4a50
    OffMapSpy() = default;
    // Linux XP2 RVA 0x2afe740
    OffMapSpy(const OffMapSpy&) = default;
    // Linux XP2 RVA 0x2af8800
    OffMapSpy(OffMapSpy&&) noexcept = default;
    OffMapSpy& operator=(const OffMapSpy&) = default;
    OffMapSpy& operator=(OffMapSpy&&) noexcept = default;

    OffMapSpy(std::uint32_t type, std::int32_t name, std::int32_t level = 1,
              std::int32_t experience = 0, std::int32_t turn = 0, std::uint32_t controller = UINT32_MAX,
              Simulation::PlotCoord destination = {-9999, -9999}, std::int32_t owner = -1,
              std::vector<std::int32_t> promotions = {}, Simulation::Movement::Id previous = UINT32_MAX)
        : type_hash(type), name(name), level(level), experience(experience), return_turn(turn),
          controller(controller), destination(destination), destination_owner(owner),
          promotions(std::move(promotions)), previous_id(previous) {}
    bool operator==(const OffMapSpy&) const = default;

public:
    // XP2 declaration 0x2af4b60
    void Destruct();
    // XP2 declaration 0x2af5340
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2af8990
    GameCore::Player::OffMapSpy & Assign(GameCore::Player::OffMapSpy &&);
    // XP2 declaration 0x2afe670
    GameCore::Player::OffMapSpy & Assign(const GameCore::Player::OffMapSpy &);
};

} // namespace GameCore::Player

namespace Simulation {

struct PromotionUnitType {
    std::uint32_t promotion_class;
    std::int32_t random_choices;
    std::string_view class_name{};
};

struct PromotionType {
    std::uint32_t promotion_class;
    std::vector<std::int32_t> prerequisites{};
    std::string_view class_name{};
};

struct RandomPromotionSelection {
    std::int32_t promotion, count;
    static bool LessByCount(RandomPromotionSelection, RandomPromotionSelection);
    [[nodiscard]] bool Matches(std::int32_t index) const;
    bool operator==(const RandomPromotionSelection&) const = default;
};

struct ProposedPromotion {
    std::int32_t promotion;
    Simulation::Movement::Id unit;
    [[nodiscard]] bool Matches(Simulation::Movement::Id, std::int32_t index) const;
    bool operator==(const ProposedPromotion&) const = default;
};

// Owned by the player's unit manager. Both definition spans use collection indices.
struct PlayerPromotions {
    GameCore::Random& gameplay;
    std::int32_t level_multiplier;
    std::span<const PromotionUnitType> types;
    std::span<const PromotionType> definitions;
    std::vector<std::int32_t> unlimited{};
    std::vector<RandomPromotionSelection> selections{};
    std::vector<ProposedPromotion> proposed{};

    [[nodiscard]] bool IsPromotionOfValidClass(std::int32_t type, std::int32_t promotion) const;
    void ResetPromotionChoices(Initialization::GrantPlayer&);
    bool AddRandomBasePromotion(Initialization::StartingGrants&, std::int32_t owner, std::int32_t type);
    void AddUnlimitedPromotionChoiceUnitType(std::int32_t type);
    void RemoveUnlimitedPromotionChoiceUnitType(std::int32_t type);
    [[nodiscard]] bool UnitTypeReceievesUnlimitedPromotionChoices(std::int32_t type) const;
    static RandomPromotionSelection RemoveAtRandom(std::vector<RandomPromotionSelection>&, GameCore::Random&);
    static void SortByCount(std::span<RandomPromotionSelection> pool);
    void GenerateRandomPromotions(std::int32_t type, Simulation::Movement::Id unit);
    [[nodiscard]] bool IsProposedPromotion(Simulation::Movement::Id unit, std::int32_t promotion) const;
    void SetPromotionSelected(Simulation::Movement::Id unit, std::int32_t promotion, bool clear);
    void SwapProposedPromotionUnitID(Simulation::Movement::Id previous, Simulation::Movement::Id current);
    [[nodiscard]] bool HasProposedPromotions(Simulation::Movement::Id unit) const;

};

}

namespace GameEffects::Effects {

// The argument processor supplies the resolved UnitType index.
// Linux XP2 RVA 0x24349f0
struct GrantUnitTypeUnlimitedPromotionChoices {
    std::int32_t type = -1;
    bool Initialize(std::optional<std::int32_t> unit_type);
    bool Apply(Simulation::PlayerPromotions&) const;
    bool Remove(Simulation::PlayerPromotions&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24f1a90
    static void Construct();
};

// Linux XP2 RVA 0x2434d10
struct PlayerUnitsGrantRandomBasePromotion {
    std::int32_t type = -1;
    bool Initialize(std::optional<std::int32_t> unit_type);
    bool Apply(Simulation::PlayerPromotions&, Simulation::Initialization::StartingGrants&, std::int32_t owner) const;
    bool Remove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24f96c0
    static void Construct();
};

} // namespace GameEffects::Effects

namespace GameCore::Unit {

// Share the unit's citizen name and promotion set. Bind the two flags to
// UnitStartActor when using the later promotion notification pass.
struct Experience {
    // Existing roster views can also attach to populated units without resetting them.
    static Experience Create(Instance&, Simulation::PlayerPromotions&, bool&, bool&);
    static Experience Copy(const Experience&, Instance&, bool&, bool&);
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
    [[nodiscard]] bool CanEarnPromotion(std::int32_t promotion, bool ignore_choices) const;
    [[nodiscard]] bool HasPromotion(std::int32_t promotion) const;
    [[nodiscard]] std::vector<std::int32_t> GetPromotions() const;
    void SetPromotion(std::int32_t promotion);
    void GrantPromotion(std::int32_t promotion, bool ignore_choices);
    [[nodiscard]] std::int32_t GetExperienceForNextLevel() const;
    [[nodiscard]] std::int32_t GetExperiencePoints() const;
    void ChangeExperience(std::int32_t delta);
    [[nodiscard]] std::int32_t GetLevel() const;
    void SetVeteranName(std::int32_t name);
    void SetLevelAndExperience(std::int32_t new_level, std::int32_t experience);

public:
    // XP2 declaration 0x2c180e0
    void Destruct();
    // XP2 declaration 0x2c18dd0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2c3b410
    GameCore::Unit::Experience & Assign(const GameCore::Unit::Experience &);
};

} // namespace GameCore::Unit

namespace Simulation {

struct SpyUnit {
    GameCore::Unit::Experience& experience;
    std::uint32_t controller = UINT32_MAX;
    void SetAiController(std::uint32_t value);
};

struct SpyDecisionUnit {
    const TurnUnit& unit;
    bool spy, escaping;
    std::int32_t plot_owner;
};

}

namespace GameCore::Player {

struct MissionHistoryRecord {
    std::int32_t name, operation;
    std::uint32_t city;
    std::int32_t target, plot, turn, result, escape_result, level, extra;
    MissionHistoryRecord();
    bool operator==(const MissionHistoryRecord&) const = default;

public:
    // XP2 declaration 0x2af5460
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

struct Espionage {
    static Espionage Create(std::int32_t owner, Simulation::Elimination::Captivity&);
    static constexpr std::uint32_t escape_route = 0x23d49db5, dragnet_priority = 0x652183a2,
                                   mission_aborted = 0xc50ce99b;
    std::int32_t owner;
    std::vector<Simulation::CityWithSources> sources{};
    std::vector<OffMapSpy> off_map{};
    const GameCore::AI::Control::Manager* control = nullptr;
    const Simulation::Movement::Relations* relations = nullptr;
    // The host supplies live city queries and unit creation/removal when reached.
    std::function<std::optional<Simulation::WorkerCityID>(Simulation::PlotCoord)> city_at{};
    std::function<std::optional<Simulation::PlotCoord>()> capital{};
    std::function<Simulation::SpyUnit*(std::int32_t owner, Simulation::PlotCoord, std::uint32_t hash, bool)> init_unit{};
    std::function<void(Simulation::SpyUnit&, bool, std::int32_t)> destroy{};
    std::function<void(Simulation::SpyUnit&)> unit_created{};
    std::function<void(Simulation::SpyUnit&, std::uint32_t event, std::uint32_t subtype)> report{};
    // Requests before subclass creation, phase, expiry and duplicate checks.
    std::function<void(std::int32_t, const GameCore::Reporting::Notification::Instance&)> notify{};

    std::vector<MissionHistoryRecord> history{};
    // Event type, subtype, owner and index into history.
    std::function<void(std::uint32_t, std::uint32_t, std::int32_t, std::int32_t)> report_mission{};
    [[nodiscard]] const std::vector<MissionHistoryRecord>& GetMissionHistories() const;
    void AddSpyMission(const Simulation::SpyOperations::Types&, std::int32_t turn, std::int32_t name,
                       std::uint32_t operation, Simulation::WorkerCityID, std::int32_t plot,
                       std::int32_t result, std::int32_t level, std::int32_t extra);
    void UpdateWithEscapeResult(std::int32_t name, std::int32_t operation, Simulation::WorkerCityID,
                                std::int32_t result, std::int32_t level);

    std::int32_t global_offense = 0, global_defense = 0, extra_boosts = 0;
    std::int32_t capacity = 0;
    bool major = true;
    struct CounterYield { std::int32_t yield, amount, divisor; };
    struct TargetYield { std::int32_t yield, percent; };
    std::vector<TargetYield> target_yields{};
    Instance* parent = nullptr;
    std::uint64_t archive_id = UINT32_MAX;
    std::vector<std::function<void()>> subscriptions{};
    void Initialize(Instance&, GameCore::Rules::Espionage::Shared::Instance&);
    void Uninitialize();
    void Reset(Simulation::Elimination::Captivity&);
    void Assign(const Espionage&, Simulation::Elimination::Captivity&, const Simulation::Elimination::Captivity&);
    [[nodiscard]] const Instance& GetPlayer() const;
    [[nodiscard]] Instance& EditPlayer();
    void OnCityCaptured(GameCore::Rules::Espionage::Shared::Instance&, std::int32_t previous, const GameCore::City::Instance&);
    void OnSpySuccessful(GameCore::Rules::Espionage::Shared::Instance&, std::int32_t player, const GameCore::City::Instance*, bool detected);

    void ChangeSpyCapacity(std::int32_t);
    void ChangeGlobalOffenseBonus(std::int32_t);
    void ChangeGlobalDefenseBonus(std::int32_t);
    [[nodiscard]] std::int32_t GetGlobalOffenseBonus() const;
    [[nodiscard]] std::int32_t GetGlobalDefenseBonus() const;
    void ChangeExtraStealTechBoosts(std::int32_t);
    // Yield types are resolved collection indices.
    void ChangeTargetCitySpyYieldPercent(std::int32_t yield, std::int32_t percent);
    [[nodiscard]] std::int32_t GetTargetCitySpyYieldPercent(std::int32_t yield) const;
    void AddCounterSpyYieldAwardPerLevel(std::int32_t yield, std::int32_t amount, std::int32_t divisor);
    void RemoveCounterSpyYieldAwardPerLevel(std::int32_t yield, std::int32_t amount, std::int32_t divisor);
    std::vector<CounterYield> counter_yields{};
    [[nodiscard]] std::int32_t GetCounterSpyYieldAwardPerLevel(std::int32_t yield) const;
    [[nodiscard]] std::int32_t GetExtraStealTechBoosts() const;

    void DoTurn(std::int32_t turn);
    void TurnStartExpireSources(std::int32_t turn);
    void TurnStartReturnSpies(std::int32_t turn);
    void CheckNotifications() const;
    void MoveSpyOffMap(Simulation::SpyUnit&, std::uint32_t type_hash, std::int32_t return_turn, Simulation::PlotCoord);
    Simulation::SpyUnit* AddReturningSpy(const OffMapSpy&);
    [[nodiscard]] std::uint32_t GetNumSpiesOffMap() const;
    [[nodiscard]] const OffMapSpy& GetNthOffMapSpy(std::int32_t index) const;
    void AddCityWithSources(Simulation::WorkerCityID, std::int32_t turn, std::int32_t operation_turns,
                            std::int32_t multiplier, const Simulation::Economic&);
    [[nodiscard]] bool IsCityWithSources(Simulation::WorkerCityID) const;
    [[nodiscard]] std::int32_t GetSourceTurnsRemaining(const Simulation::WorkerCityID*, std::int32_t turn) const;

    // Own units and flattened living major rosters respectively, in native order.
    [[nodiscard]] bool HasEscapingSpy(std::span<const Simulation::SpyDecisionUnit> own) const;
    [[nodiscard]] bool IsTrackingSpy(std::span<const Simulation::SpyDecisionUnit> majors) const;
    [[nodiscard]] const Simulation::TurnUnit* GetNextEscapingSpy(std::span<const Simulation::SpyDecisionUnit> own) const;
    [[nodiscard]] const Simulation::TurnUnit* GetNextPursuedSpy(std::span<const Simulation::SpyDecisionUnit> majors) const;

public:
    // XP2 declaration 0x2af0df0
    void Destruct();
};

} // namespace GameCore::Player
