#pragma once

#include "c6/blocking.hpp"
#include "c6/growth.hpp"
#include "c6/movement.hpp"
#include "c6/random.hpp"

#include <cstdint>
#include <functional>
#include <optional>
#include <span>
#include <string_view>
#include <utility>
#include <vector>

namespace c6 {

namespace spy_operations { struct Types; struct World; }
namespace initialization { struct Player; }
namespace elimination { struct Captivity; }
namespace found_city { struct Record; }

struct AIControl;
struct TurnUnit;
namespace combat { struct MeleeUnit; }
namespace initialization { struct StartingUnit; struct StartingGrants; struct GrantPlayer; }

struct CityWithSources {
    WorkerCityID city;
    std::int32_t expires;
    bool operator==(const CityWithSources&) const = default;
};

struct OffMapSpy {
    std::uint32_t type_hash = 0;
    std::int32_t name = -1, level = 1, experience = 0, return_turn = 0;
    std::uint32_t controller = UINT32_MAX;
    PlotCoord destination{-9999, -9999};
    std::int32_t destination_owner = -1;
    std::vector<std::int32_t> promotions{};
    // The native default constructor leaves the old ID unwritten.
    movement::Id previous_id = UINT32_MAX;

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
              PlotCoord destination = {-9999, -9999}, std::int32_t owner = -1,
              std::vector<std::int32_t> promotions = {}, movement::Id previous = UINT32_MAX)
        : type_hash(type), name(name), level(level), experience(experience), return_turn(turn),
          controller(controller), destination(destination), destination_owner(owner),
          promotions(std::move(promotions)), previous_id(previous) {}
    bool operator==(const OffMapSpy&) const = default;
};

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
    movement::Id unit;
    [[nodiscard]] bool Matches(movement::Id, std::int32_t index) const;
    bool operator==(const ProposedPromotion&) const = default;
};

// Owned by the player's unit manager. Both definition spans use collection indices.
struct PlayerPromotions {
    Random& gameplay;
    std::int32_t level_multiplier;
    std::span<const PromotionUnitType> types;
    std::span<const PromotionType> definitions;
    std::vector<std::int32_t> unlimited{};
    std::vector<RandomPromotionSelection> selections{};
    std::vector<ProposedPromotion> proposed{};

    [[nodiscard]] bool IsPromotionOfValidClass(std::int32_t type, std::int32_t promotion) const;
    void ResetPromotionChoices(initialization::GrantPlayer&);
    bool AddRandomBasePromotion(initialization::StartingGrants&, std::int32_t owner, std::int32_t type);
    void AddUnlimitedPromotionChoiceUnitType(std::int32_t type);
    void RemoveUnlimitedPromotionChoiceUnitType(std::int32_t type);
    [[nodiscard]] bool UnitTypeReceievesUnlimitedPromotionChoices(std::int32_t type) const;
    static RandomPromotionSelection RemoveAtRandom(std::vector<RandomPromotionSelection>&, Random&);
    static void SortByCount(std::span<RandomPromotionSelection> pool);
    void GenerateRandomPromotions(std::int32_t type, movement::Id unit);
    [[nodiscard]] bool IsProposedPromotion(movement::Id unit, std::int32_t promotion) const;
    void SetPromotionSelected(movement::Id unit, std::int32_t promotion, bool clear);
    void SwapProposedPromotionUnitID(movement::Id previous, movement::Id current);
    [[nodiscard]] bool HasProposedPromotions(movement::Id unit) const;

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::Player::RandomPromotionSelection, 20>
public:
    // XP2 declaration 0x2baabb0
    WeightedVector();
    // XP2 declaration 0x2baad70
    ~WeightedVector();
    // No separate body
    const GameCore::Player::RandomPromotionSelection & GetElement(unsigned int) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // No separate body
    void SetWeight(unsigned int, int);
    // No separate body
    int GetTotalWeight();
    // XP2 declaration 0x2baabc0
    unsigned int push_back(const GameCore::Player::RandomPromotionSelection & element, int iWeight);
    // No separate body
    void clear();
    // No separate body
    void resize(uint);
    // No separate body
    void reserve(uint);
    // XP2 declaration 0x2baac20
    int size() const;
    // No separate body
    c6::PlayerPromotions::iterator begin();
    // No separate body
    c6::PlayerPromotions::const_iterator begin() const;
    // No separate body
    c6::PlayerPromotions::iterator end();
    // No separate body
    c6::PlayerPromotions::const_iterator end() const;
    // No separate body
    c6::PlayerPromotions::iterator erase(c6::PlayerPromotions::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    GameCore::Player::RandomPromotionSelection ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::Player::RandomPromotionSelection ChooseAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::Player::RandomPromotionSelection ChooseByWeight(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::Player::RandomPromotionSelection ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

// The argument processor supplies the resolved UnitType index.
struct GrantUnitTypeUnlimitedPromotionChoices {
    std::int32_t type = -1;
    bool Initialize(std::optional<std::int32_t> unit_type);
    bool Apply(PlayerPromotions&) const;
    bool Remove(PlayerPromotions&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices
public:
    // XP2 declaration 0x24349f0
    virtual ~GrantUnitTypeUnlimitedPromotionChoices();  // virtual slot 0
    // XP2 declaration 0x24f1a90
    GrantUnitTypeUnlimitedPromotionChoices();
    // XP2 declaration 0x236e7b0
    static const char * GetTypeName();
    // XP2 declaration 0x236e7c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlayerUnitsGrantRandomBasePromotion {
    std::int32_t type = -1;
    bool Initialize(std::optional<std::int32_t> unit_type);
    bool Apply(PlayerPromotions&, initialization::StartingGrants&, std::int32_t owner) const;
    bool Remove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion
public:
    // XP2 declaration 0x2434d10
    virtual ~PlayerUnitsGrantRandomBasePromotion();  // virtual slot 0
    // XP2 declaration 0x24f96c0
    PlayerUnitsGrantRandomBasePromotion();
    // XP2 declaration 0x2370e50
    static const char * GetTypeName();
    // XP2 declaration 0x2370e60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

// Share the unit's citizen name and promotion set. Bind the two flags to
// UnitStartActor when using the later promotion notification pass.
struct UnitExperience {
    // Existing roster views can also attach to populated units without resetting them.
    static UnitExperience Create(initialization::StartingUnit&, PlayerPromotions&, bool&, bool&);
    static UnitExperience Copy(const UnitExperience&, initialization::StartingUnit&, bool&, bool&);
    initialization::StartingUnit& unit;
    const combat::MeleeUnit& health;
    PlayerPromotions& player;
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

#if 0 // XP2 scaffold
// GameCore::Unit::Experience
public:
    // XP2 declaration 0x2c3b410
    GameCore::Unit::Experience & operator=(const GameCore::Unit::Experience &);
    // XP2 declaration 0x2c180e0
    ~UnitExperience();
    // No separate body
    int GetStoredPromotions() const;
    // No separate body
    int CalculateNonCombatExperience();
    // XP2 declaration 0x2c18dd0
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

struct SpyUnit {
    UnitExperience& experience;
    std::uint32_t controller = UINT32_MAX;
    void SetAiController(std::uint32_t value);
};

struct SpyDecisionUnit {
    const TurnUnit& unit;
    bool spy, escaping;
    std::int32_t plot_owner;
};

struct MissionHistoryRecord {
    std::int32_t name, operation;
    std::uint32_t city;
    std::int32_t target, plot, turn, result, escape_result, level, extra;
    MissionHistoryRecord();
    bool operator==(const MissionHistoryRecord&) const = default;

#if 0 // XP2 scaffold
// GameCore::Player::MissionHistoryRecord
public:
    // XP2 declaration 0x2af5460
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

struct PlayerEspionage {
    static PlayerEspionage Create(std::int32_t owner, elimination::Captivity&);
    static constexpr std::uint32_t escape_route = 0x23d49db5, dragnet_priority = 0x652183a2,
                                   mission_aborted = 0xc50ce99b;
    std::int32_t owner;
    std::vector<CityWithSources> sources{};
    std::vector<OffMapSpy> off_map{};
    const AIControl* control = nullptr;
    const movement::Relations* relations = nullptr;
    // The host supplies live city queries and unit creation/removal when reached.
    std::function<std::optional<WorkerCityID>(PlotCoord)> city_at{};
    std::function<std::optional<PlotCoord>()> capital{};
    std::function<SpyUnit*(std::int32_t owner, PlotCoord, std::uint32_t hash, bool)> init_unit{};
    std::function<void(SpyUnit&, bool, std::int32_t)> destroy{};
    std::function<void(SpyUnit&)> unit_created{};
    std::function<void(SpyUnit&, std::uint32_t event, std::uint32_t subtype)> report{};
    // Requests before subclass creation, phase, expiry and duplicate checks.
    std::function<void(std::int32_t, const Notification&)> notify{};

    std::vector<MissionHistoryRecord> history{};
    // Event type, subtype, owner and index into history.
    std::function<void(std::uint32_t, std::uint32_t, std::int32_t, std::int32_t)> report_mission{};
    [[nodiscard]] const std::vector<MissionHistoryRecord>& GetMissionHistories() const;
    void AddSpyMission(const spy_operations::Types&, std::int32_t turn, std::int32_t name,
                       std::uint32_t operation, WorkerCityID, std::int32_t plot,
                       std::int32_t result, std::int32_t level, std::int32_t extra);
    void UpdateWithEscapeResult(std::int32_t name, std::int32_t operation, WorkerCityID,
                                std::int32_t result, std::int32_t level);

    std::int32_t global_offense = 0, global_defense = 0, extra_boosts = 0;
    std::int32_t capacity = 0;
    bool major = true;
    struct CounterYield { std::int32_t yield, amount, divisor; };
    struct TargetYield { std::int32_t yield, percent; };
    std::vector<TargetYield> target_yields{};
    initialization::Player* parent = nullptr;
    std::uint64_t archive_id = UINT32_MAX;
    std::vector<std::function<void()>> subscriptions{};
    void Initialize(initialization::Player&, spy_operations::World&);
    void Uninitialize();
    void Reset(elimination::Captivity&);
    void Assign(const PlayerEspionage&, elimination::Captivity&, const elimination::Captivity&);
    [[nodiscard]] const initialization::Player& GetPlayer() const;
    [[nodiscard]] initialization::Player& EditPlayer();
    void OnCityCaptured(spy_operations::World&, std::int32_t previous, const found_city::Record&);
    void OnSpySuccessful(spy_operations::World&, std::int32_t player, const found_city::Record*, bool detected);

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
    void MoveSpyOffMap(SpyUnit&, std::uint32_t type_hash, std::int32_t return_turn, PlotCoord);
    SpyUnit* AddReturningSpy(const OffMapSpy&);
    [[nodiscard]] std::uint32_t GetNumSpiesOffMap() const;
    [[nodiscard]] const OffMapSpy& GetNthOffMapSpy(std::int32_t index) const;
    void AddCityWithSources(WorkerCityID, std::int32_t turn, std::int32_t operation_turns,
                            std::int32_t multiplier, const Economic&);
    [[nodiscard]] bool IsCityWithSources(WorkerCityID) const;
    [[nodiscard]] std::int32_t GetSourceTurnsRemaining(const WorkerCityID*, std::int32_t turn) const;

    // Own units and flattened living major rosters respectively, in native order.
    [[nodiscard]] bool HasEscapingSpy(std::span<const SpyDecisionUnit> own) const;
    [[nodiscard]] bool IsTrackingSpy(std::span<const SpyDecisionUnit> majors) const;
    [[nodiscard]] const TurnUnit* GetNextEscapingSpy(std::span<const SpyDecisionUnit> own) const;
    [[nodiscard]] const TurnUnit* GetNextPursuedSpy(std::span<const SpyDecisionUnit> majors) const;

#if 0 // XP2 scaffold
// GameCore::Player::Espionage
public:
    // XP2 declaration 0x2af0df0
    ~PlayerEspionage();
    // No separate body
    GameCore::Player::MissionHistoryList & EditMissionHistories();
#endif // XP2 scaffold
};

} // namespace c6

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::Player::RandomPromotionSelection, 20>::WeightedElement
namespace GameCore::Utilities {
struct WeightedVector<GameCore::Player::RandomPromotionSelection, 20>::WeightedElement {
public:
    // XP2 declaration 0x2bb94e0
    WeightedElement();
    // XP2 declaration 0x2bb96a0
    WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::Player::RandomPromotionSelection, 20>::WeightedElement & source);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
    GameCore::Player::RandomPromotionSelection m_Element;  // offset 0x0
    int m_iWeight;  // offset 0x8
    // No separate body
    bool operator<(const GameCore::Utilities::WeightedVector<GameCore::Player::RandomPromotionSelection, 20>::WeightedElement &) const;
};
}
#endif // XP2 scaffold
