#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "GameEffects/Requirements/Player.hpp"
#include "GameCore/Player/Processor.hpp"

#include <array>
#include <bitset>
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace Simulation::Components { struct Game; }
namespace GameCore::Game { struct Techs; }
namespace GameCore::Player { struct Techs; }
namespace GameCore::Game { struct Culture; }
namespace GameCore::Player { struct Culture; }

namespace Simulation::Quests {

using Id = std::int32_t;
using Hash = std::uint32_t;
using World::Quest;
inline constexpr Id none = -1;

}

namespace GameCore::Player {

struct Quests {
    Quests();
    const Simulation::Influence::Player* parent = nullptr;
    std::uint64_t archive_id = 0xffffffffu;

    void Initialize(const Simulation::Influence::Player& owner, bool participant);
    void Reset();
    void Uninitialize();
    [[nodiscard]] const Simulation::Influence::Player& GetPlayer() const;
    void DoTurn();
    [[nodiscard]] bool CanProposeQuests() const;
    [[nodiscard]] bool CanCompleteQuests() const;

public:
    // XP2 declaration 0x2b341c0
    void Destruct();
};

} // namespace GameCore::Player

namespace Simulation::Quests {

// Registration order. The position in Manager::definitions supplies the live type ID.
enum class Kind {
    conversion, trade_route, clear_camp, train_unit, district, tech_boost, civic_boost, great_person
};

struct Signals {
    Requirements::Signal<Id, Id> met, game_era, war, trade_route, unit, district,
        technology, civic, tech_boost, civic_boost;
    Requirements::Signal<Id, Id, Id> player_era;
    Requirements::Signal<Id> destroyed;
    Requirements::Signal<Id, bool, Id> religion, great_person;
    Requirements::Signal<Id, Id, PlotCoord> improvement;
};

struct Listeners {
    explicit Listeners(std::size_t count) : handles(count) {}
    Listeners(const Listeners&) = delete;
    Listeners& operator=(const Listeners&) = delete;
    ~Listeners();
    void Clear(std::size_t first = 0);
    std::vector<Requirements::Unsubscribe> handles;
};

struct BaseQuest : Listeners {
    BaseQuest();
    virtual ~BaseQuest() = default;
};

struct Registration : BaseQuest {
    explicit Registration(Kind type);
    const Kind kind;
};

struct TrainUnitType final : Registration { TrainUnitType(); };
struct TriggerTechBoost final : Registration { TriggerTechBoost(); };
struct TriggerCivicBoost final : Registration { TriggerCivicBoost(); };

struct Capital {
    PlotCoord location;
    Id majority = none;
};

struct Player {
    GameCore::Player::Quests quests{};
    GameCore::Player::Influence* influence = nullptr;
    std::bitset<64> met{}, at_war{}, blocked_from{};
    Id era = none;
    std::optional<Capital> capital{};
    bool created_religion = false;
    Id religion = none;
    const GameCore::Player::Techs* techs = nullptr;
    const GameCore::Player::Culture* culture = nullptr;
    const GameCore::Player::GreatPeoplePoints* points = nullptr;
    // Resolved CanEverTrain, CanEverZone and GetNumDistrictsOfType(true,true,true).
    std::vector<bool> trainable{}, zoneable{};
    std::vector<Id> district_counts{};
};

struct Unit {
    bool can_train;
    Id combat, ranged, bombard, prereq_era;
    Id tech = none, civic = none;
    std::vector<Id> upgrades{};
};

struct District {
    bool specialty;
    Id prereq_era;
    float max_per_player;
};

enum class EraSignal { disabled, game, player };

[[nodiscard]] Quest NewQuest();
Id RemoveAtRandom(std::vector<Id>& choices, GameCore::Random& gameplay);

}

namespace GameCore::Quests {

struct Manager {
    Manager(Simulation::World::Quests&, GameCore::Random&, Simulation::Influence::EnvoyEffects&);
    [[nodiscard]] static const Manager* Get(const Simulation::Components::Game&);
    [[nodiscard]] Simulation::Components::Game* EditParent();
    [[nodiscard]] std::vector<Simulation::World::Quest>& GetCurrentQuestData();
    [[nodiscard]] std::uint32_t size() const;
    [[nodiscard]] std::uint32_t GetCount() const;

    Simulation::Components::Game* parent = nullptr;
    Simulation::World::Quests& records;
    GameCore::Random& gameplay;
    Simulation::Influence::EnvoyEffects& envoys;
    Simulation::Quests::Id assigned = 0, turn = 0;
    std::uint64_t archive_id = 0x8ffffu;
    std::vector<Simulation::Quests::Hash> definitions{};
    Simulation::Quests::Signals signals{};
    Simulation::Quests::Listeners manager_listeners{3};
    std::vector<std::unique_ptr<Simulation::Quests::Registration>> logic{};
    std::unique_ptr<Simulation::Quests::Registration> fallback{};
    std::map<Simulation::Quests::Id, Simulation::Quests::Player> players{};
    std::vector<Simulation::Quests::Id> ever_alive{};
    bool meeting_signal = false;
    Simulation::Quests::EraSignal era_signal = Simulation::Quests::EraSignal::disabled;
    bool game_present = true, world_builder = false, game_eras = true;

    const GameCore::Game::Techs* techs = nullptr;
    const GameCore::Game::Culture* culture = nullptr;
    const GameCore::Game::GreatPeople* people = nullptr;
    std::span<const Simulation::GreatPeople::Era> eras{};
    std::span<const Simulation::Quests::Unit> units{};
    std::span<const Simulation::Quests::District> districts{};
    const GameCore::Map::IInstance* map = nullptr;
    Simulation::Quests::Id camp = Simulation::Quests::none;
    std::span<const Simulation::Quests::Id> improvements{}; // Indexed by plot
    std::function<Simulation::Quests::Id(Simulation::Quests::Id from, Simulation::Quests::Id to)> outgoing_routes{};
    std::function<void(const Simulation::World::Quest&)> report{}; // 0xd7111ffd
    std::function<void(const Simulation::World::Quest&)> notify{}; // Start or completion

    void Initialize(std::vector<Simulation::Quests::Hash> collection, bool present, Simulation::Components::Game* owner = nullptr);
    void Initialize(std::vector<Simulation::Quests::Kind> collection);
    [[nodiscard]] Simulation::Quests::Id GetIndex(Simulation::Quests::Hash) const;
    [[nodiscard]] Simulation::Quests::Id GetTypeIndex(Simulation::Quests::Hash) const;
    [[nodiscard]] const Simulation::Quests::Hash* Find(Simulation::Quests::Hash) const;
    [[nodiscard]] bool MatchesType(Simulation::Quests::Id type, const std::unique_ptr<Simulation::Quests::Registration>& quest) const;
    void ResetLogic();
    void AllocateAndRegisterConversion(Simulation::Quests::Id);
    void AllocateAndRegisterTradeRoute(Simulation::Quests::Id);
    void AllocateAndRegisterCamp(Simulation::Quests::Id);
    void AllocateAndRegisterUnit(Simulation::Quests::Id);
    void AllocateAndRegisterDistrict(Simulation::Quests::Id);
    void AllocateAndRegisterTechBoost(Simulation::Quests::Id);
    void AllocateAndRegisterCivicBoost(Simulation::Quests::Id);
    void AllocateAndRegisterGreatPerson(Simulation::Quests::Id);
    void SubscribeQuest(Simulation::Quests::Registration&);
    void SubscribeConversion(Simulation::Quests::Registration&);
    void SubscribeTradeRoute(Simulation::Quests::Registration&);
    void SubscribeCamp(Simulation::Quests::Registration&);
    void SubscribeUnit(Simulation::Quests::Registration&);
    void SubscribeDistrict(Simulation::Quests::Registration&);
    void SubscribeTechBoost(Simulation::Quests::Registration&);
    void SubscribeCivicBoost(Simulation::Quests::Registration&);
    void SubscribeGreatPerson(Simulation::Quests::Registration&);
    void UnsubscribeFromSignals();
    void Uninitialize();
    void Reset();
    void SubscribeToSignals();
    [[nodiscard]] Simulation::Quests::Id GetType(Simulation::Quests::Kind) const;
    [[nodiscard]] bool HasActiveQuestFromPlayer(Simulation::Quests::Id actor, Simulation::Quests::Id client, Simulation::Quests::Id type) const;
    [[nodiscard]] Simulation::Quests::Id CountActiveQuestsFromPlayer(Simulation::Quests::Id actor, Simulation::Quests::Id client) const;
    void AttemptNewQuests(Simulation::Quests::Id client, Simulation::Quests::Id actor);
    void OnPlayersMet(Simulation::Quests::Id first, Simulation::Quests::Id second);
    void OnGameEraChanged(Simulation::Quests::Id old_era, Simulation::Quests::Id new_era);
    void OnPlayerChangeEra(Simulation::Quests::Id actor, Simulation::Quests::Id old_era, Simulation::Quests::Id new_era);

    [[nodiscard]] bool IsValidToStartQuest(Simulation::Quests::Kind, Simulation::Quests::Id client, Simulation::Quests::Id actor) const;
    void StartQuest(Simulation::Quests::Kind, Simulation::World::Quest&, Simulation::Quests::Id client, Simulation::Quests::Id actor, Simulation::Quests::Id id);
    bool CompleteQuest(Simulation::World::Quest&);
    void GiveQuestReward(const Simulation::World::Quest&);
    void CancelQuest(Simulation::World::Quest&);
    void OnWarDeclared(Simulation::Quests::Kind, Simulation::Quests::Id first, Simulation::Quests::Id second);
    void OnPlayerDestroyed(Simulation::Quests::Kind, Simulation::Quests::Id player);

    [[nodiscard]] bool IsTradeRouteValid(Simulation::Quests::Id client, Simulation::Quests::Id actor) const;
    void OnTradeRouteStarted(Simulation::Quests::Id origin_owner, Simulation::Quests::Id destination_owner);
    [[nodiscard]] bool IsConversionValid(Simulation::Quests::Id client, Simulation::Quests::Id actor) const;
    void StartConversion(Simulation::World::Quest&, Simulation::Quests::Id actor) const;
    void OnCityChangesReligion(Simulation::Quests::Id owner, bool capital, Simulation::Quests::Id religion);
    [[nodiscard]] Simulation::Quests::Id GetMaximumCampDistance() const;
    [[nodiscard]] Simulation::PlotCoord GetClientLocation(Simulation::Quests::Id client) const;
    [[nodiscard]] bool IsAnyCampNearClient(Simulation::Quests::Id client) const;
    [[nodiscard]] bool IsCampNearClient(Simulation::Quests::Id client, Simulation::PlotCoord location) const;
    void OnImprovementDestroyedByUnit(Simulation::Quests::Id improvement, Simulation::Quests::Id owner, Simulation::PlotCoord location);

    [[nodiscard]] bool IsTechBoostValid(Simulation::Quests::Id actor, Simulation::Quests::Id technology) const;
    [[nodiscard]] bool IsAnyTechBoostValid(Simulation::Quests::Id actor) const;
    [[nodiscard]] std::vector<Simulation::Quests::Id> FindValidTechBoosts(Simulation::Quests::Id actor) const;
    void StartTechBoost(Simulation::World::Quest&, Simulation::Quests::Id actor);
    void OnTechnologyBoosted(Simulation::Quests::Id actor, Simulation::Quests::Id technology);
    void OnTechnologyResearched(Simulation::Quests::Id actor, Simulation::Quests::Id technology);
    [[nodiscard]] bool IsCivicBoostValid(Simulation::Quests::Id actor, Simulation::Quests::Id civic) const;
    [[nodiscard]] bool IsAnyCivicBoostValid(Simulation::Quests::Id actor) const;
    [[nodiscard]] std::vector<Simulation::Quests::Id> FindValidCivicBoosts(Simulation::Quests::Id actor) const;
    void StartCivicBoost(Simulation::World::Quest&, Simulation::Quests::Id actor);
    void OnCivicBoosted(Simulation::Quests::Id actor, Simulation::Quests::Id civic);
    void OnCivicCulturevated(Simulation::Quests::Id actor, Simulation::Quests::Id civic);

    [[nodiscard]] bool IsUnitUpgradeAvailable(Simulation::Quests::Id actor, Simulation::Quests::Id unit) const;
    [[nodiscard]] bool IsUnitValid(Simulation::Quests::Id actor, Simulation::Quests::Id unit) const;
    [[nodiscard]] bool IsAnyUnitValid(Simulation::Quests::Id actor) const;
    [[nodiscard]] std::vector<Simulation::Quests::Id> FindValidUnits(Simulation::Quests::Id actor) const;
    void StartTrainUnit(Simulation::World::Quest&, Simulation::Quests::Id actor);
    void OnUnitCreated(Simulation::Quests::Id actor, Simulation::Quests::Id unit);
    void OnTrainUnitTechnologyResearched(Simulation::Quests::Id actor, Simulation::Quests::Id technology);
    void OnTrainUnitCivicCulturevated(Simulation::Quests::Id actor, Simulation::Quests::Id civic);
    [[nodiscard]] bool IsDistrictValid(Simulation::Quests::Id actor, Simulation::Quests::Id district) const;
    [[nodiscard]] bool IsAnyDistrictValid(Simulation::Quests::Id actor) const;
    [[nodiscard]] std::vector<Simulation::Quests::Id> FindValidDistricts(Simulation::Quests::Id actor) const;
    void StartDistrict(Simulation::World::Quest&, Simulation::Quests::Id actor);
    void OnDistrictConstructed(Simulation::Quests::Id actor, Simulation::Quests::Id district);
    [[nodiscard]] bool IsClassValid(Simulation::Quests::Id actor, Simulation::Quests::Id person_class) const;
    [[nodiscard]] bool IsAnyClassValid(Simulation::Quests::Id actor) const;
    [[nodiscard]] std::vector<Simulation::Quests::Id> FindValidClasses(Simulation::Quests::Id actor) const;
    void StartGreatPerson(Simulation::World::Quest&, Simulation::Quests::Id actor);
    void OnGreatPersonCreated(Simulation::Quests::Id owner, bool great_person, Simulation::Quests::Id person_class);

private:
    GameCore::Game::Signals* game_signals();
    void register_quest(Simulation::Quests::Id, Simulation::Quests::Kind);
    void cancel_upgraded_units(Simulation::Quests::Id actor);

public:
    // XP2 declaration 0x26a6f10
    static GameCore::Quests::Manager * CreateComponent();
    // XP2 declaration 0x26a71e0
    // XP2 declaration 0x26a7260
    void Destruct();
    // XP2 declaration 0x26a78c0
    void GetActiveQuestName(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest, String::Basic & sText) const;
    // XP2 declaration 0x26a7a10
    void GetActiveQuestDescription(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest, String::Basic & sText) const;
    // XP2 declaration 0x26a7b60
    void GetActiveQuestReward(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest, String::Basic & sText) const;
};

} // namespace GameCore::Quests

namespace Simulation::Quests {

struct CommemorationDefinition {
    Hash hash;
    std::vector<std::string> modifier_ids;
};

struct CommemorationEffects {
    GameEffects::ModifierSystem& system;
    std::span<const CommemorationDefinition> definitions;
    std::function<Modifiers::Object(Id player, Id subtype, Id subvalue)> player_object;

    [[nodiscard]] const CommemorationDefinition* At(std::uint32_t index) const;
    [[nodiscard]] const CommemorationDefinition* Find(Hash type) const;
    [[nodiscard]] Modifiers::Object MakeObject(Id player, Id type) const;
    void OnCommemorationBegun_AttachGameEffects(Id type, Id player);
    void OnCommemorationEnded_DetachGameEffects(Id type, Id player);

};

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2435f90
struct AdjustPlayerAlwaysAllowCommemorationQuestCount {
    Simulation::Quests::Id amount = 0;
    bool Initialize(Simulation::Quests::Id amount_q8 = 0);
    bool Apply(GameCore::Game::Eras&, Simulation::Quests::Id player) const;
    bool Remove(GameCore::Game::Eras&, Simulation::Quests::Id player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2586010
    static void Construct();
};

} // namespace GameEffects::Effects

namespace GameCore::Reporting::Notification {

struct CommemorationAvailable {
    static void Unregister(PoolType&);
    Simulation::Quests::Id player;
    [[nodiscard]] bool IsExpired(const GameCore::Game::Eras&) const;
    [[nodiscard]] bool IsValidForPhase(const GameCore::Phase::Processor&) const;

public:
    // XP2 declaration 0x2d2abf0
    static void Construct();
    // XP2 declaration 0x2d2aca0
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
    // XP2 declaration 0x2d2acc0
    static void Register();
    // XP2 declaration 0x2d2ad80
    void Destruct();
};

} // namespace GameCore::Reporting::Notification

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b7240
// Linux XP2 RVA 0x23b72a0
class PlayerAlwaysAllowedCommemorationQuest final : public Simulation::Requirements::PlayerRequirement {
public:
    using Begun = Simulation::Requirements::Signal<std::int32_t, std::int32_t>;
    // Linux XP2 RVA 0x25b90d0
    PlayerAlwaysAllowedCommemorationQuest(Simulation::Requirements::PlayerQueries queries, Begun& begun)
        : Simulation::Requirements::PlayerRequirement(std::move(queries)), begun_(begun) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnCommemorationBegun(std::int32_t type, std::int32_t player);

private:
    Begun& begun_;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements
