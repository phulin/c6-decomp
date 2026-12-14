#pragma once

#include "xp2/types.hpp"

#include "c6/geometry.hpp"
#include "c6/great_people/great_people.hpp"
#include "c6/influence/influence.hpp"
#include "c6/modifiers/modifiers.hpp"
#include "c6/requirements/player.hpp"
#include "c6/turn.hpp"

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

namespace c6::components { struct Game; }
namespace c6::research { struct GameTechs; struct PlayerTechs; }
namespace c6::civics { struct GameCulture; struct PlayerCulture; }

namespace c6::quests {

using Id = std::int32_t;
using Hash = std::uint32_t;
using world::Quest;
inline constexpr Id none = -1;

struct PlayerQuests {
    PlayerQuests();
    const influence::Player* parent = nullptr;
    std::uint64_t archive_id = 0xffffffffu;

    void Initialize(const influence::Player& owner, bool participant);
    void Reset();
    void Uninitialize();
    [[nodiscard]] const influence::Player& GetPlayer() const;
    void DoTurn();
    [[nodiscard]] bool CanProposeQuests() const;
    [[nodiscard]] bool CanCompleteQuests() const;

public:
    // XP2 declaration 0x2b341c0
    void Destruct();
};

// Registration order. The position in Manager::definitions supplies the live type ID.
enum class Kind {
    conversion, trade_route, clear_camp, train_unit, district, tech_boost, civic_boost, great_person
};

struct Signals {
    requirements::Signal<Id, Id> met, game_era, war, trade_route, unit, district,
        technology, civic, tech_boost, civic_boost;
    requirements::Signal<Id, Id, Id> player_era;
    requirements::Signal<Id> destroyed;
    requirements::Signal<Id, bool, Id> religion, great_person;
    requirements::Signal<Id, Id, PlotCoord> improvement;
};

struct Listeners {
    explicit Listeners(std::size_t count) : handles(count) {}
    Listeners(const Listeners&) = delete;
    Listeners& operator=(const Listeners&) = delete;
    ~Listeners();
    void Clear(std::size_t first = 0);
    std::vector<requirements::Unsubscribe> handles;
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
    PlayerQuests quests{};
    influence::PlayerInfluence* influence = nullptr;
    std::bitset<64> met{}, at_war{}, blocked_from{};
    Id era = none;
    std::optional<Capital> capital{};
    bool created_religion = false;
    Id religion = none;
    const research::PlayerTechs* techs = nullptr;
    const civics::PlayerCulture* culture = nullptr;
    const great_people::GreatPeoplePoints* points = nullptr;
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
Id RemoveAtRandom(std::vector<Id>& choices, Random& gameplay);

struct Manager {
    Manager(world::Quests&, Random&, influence::EnvoyEffects&);
    [[nodiscard]] static const Manager* Get(const components::Game&);
    [[nodiscard]] components::Game* EditParent();
    [[nodiscard]] std::vector<Quest>& GetCurrentQuestData();
    [[nodiscard]] std::uint32_t size() const;
    [[nodiscard]] std::uint32_t GetCount() const;

    components::Game* parent = nullptr;
    world::Quests& records;
    Random& gameplay;
    influence::EnvoyEffects& envoys;
    Id assigned = 0, turn = 0;
    std::uint64_t archive_id = 0x8ffffu;
    std::vector<Hash> definitions{};
    Signals signals{};
    Listeners manager_listeners{3};
    std::vector<std::unique_ptr<Registration>> logic{};
    std::unique_ptr<Registration> fallback{};
    std::map<Id, Player> players{};
    std::vector<Id> ever_alive{};
    bool meeting_signal = false;
    EraSignal era_signal = EraSignal::disabled;
    bool game_present = true, world_builder = false, game_eras = true;

    const research::GameTechs* techs = nullptr;
    const civics::GameCulture* culture = nullptr;
    const great_people::GreatPeople* people = nullptr;
    std::span<const great_people::Era> eras{};
    std::span<const Unit> units{};
    std::span<const District> districts{};
    const Map* map = nullptr;
    Id camp = none;
    std::span<const Id> improvements{}; // Indexed by plot
    std::function<Id(Id from, Id to)> outgoing_routes{};
    std::function<void(const Quest&)> report{}; // 0xd7111ffd
    std::function<void(const Quest&)> notify{}; // Start or completion

    void Initialize(std::vector<Hash> collection, bool present, components::Game* owner = nullptr);
    void Initialize(std::vector<Kind> collection);
    [[nodiscard]] Id GetIndex(Hash) const;
    [[nodiscard]] Id GetTypeIndex(Hash) const;
    [[nodiscard]] const Hash* Find(Hash) const;
    [[nodiscard]] bool MatchesType(Id type, const std::unique_ptr<Registration>& quest) const;
    void ResetLogic();
    void AllocateAndRegisterConversion(Id);
    void AllocateAndRegisterTradeRoute(Id);
    void AllocateAndRegisterCamp(Id);
    void AllocateAndRegisterUnit(Id);
    void AllocateAndRegisterDistrict(Id);
    void AllocateAndRegisterTechBoost(Id);
    void AllocateAndRegisterCivicBoost(Id);
    void AllocateAndRegisterGreatPerson(Id);
    void SubscribeQuest(Registration&);
    void SubscribeConversion(Registration&);
    void SubscribeTradeRoute(Registration&);
    void SubscribeCamp(Registration&);
    void SubscribeUnit(Registration&);
    void SubscribeDistrict(Registration&);
    void SubscribeTechBoost(Registration&);
    void SubscribeCivicBoost(Registration&);
    void SubscribeGreatPerson(Registration&);
    void UnsubscribeFromSignals();
    void Uninitialize();
    void Reset();
    void SubscribeToSignals();
    [[nodiscard]] Id GetType(Kind) const;
    [[nodiscard]] bool HasActiveQuestFromPlayer(Id actor, Id client, Id type) const;
    [[nodiscard]] Id CountActiveQuestsFromPlayer(Id actor, Id client) const;
    void AttemptNewQuests(Id client, Id actor);
    void OnPlayersMet(Id first, Id second);
    void OnGameEraChanged(Id old_era, Id new_era);
    void OnPlayerChangeEra(Id actor, Id old_era, Id new_era);

    [[nodiscard]] bool IsValidToStartQuest(Kind, Id client, Id actor) const;
    void StartQuest(Kind, Quest&, Id client, Id actor, Id id);
    bool CompleteQuest(Quest&);
    void GiveQuestReward(const Quest&);
    void CancelQuest(Quest&);
    void OnWarDeclared(Kind, Id first, Id second);
    void OnPlayerDestroyed(Kind, Id player);

    [[nodiscard]] bool IsTradeRouteValid(Id client, Id actor) const;
    void OnTradeRouteStarted(Id origin_owner, Id destination_owner);
    [[nodiscard]] bool IsConversionValid(Id client, Id actor) const;
    void StartConversion(Quest&, Id actor) const;
    void OnCityChangesReligion(Id owner, bool capital, Id religion);
    [[nodiscard]] Id GetMaximumCampDistance() const;
    [[nodiscard]] PlotCoord GetClientLocation(Id client) const;
    [[nodiscard]] bool IsAnyCampNearClient(Id client) const;
    [[nodiscard]] bool IsCampNearClient(Id client, PlotCoord location) const;
    void OnImprovementDestroyedByUnit(Id improvement, Id owner, PlotCoord location);

    [[nodiscard]] bool IsTechBoostValid(Id actor, Id technology) const;
    [[nodiscard]] bool IsAnyTechBoostValid(Id actor) const;
    [[nodiscard]] std::vector<Id> FindValidTechBoosts(Id actor) const;
    void StartTechBoost(Quest&, Id actor);
    void OnTechnologyBoosted(Id actor, Id technology);
    void OnTechnologyResearched(Id actor, Id technology);
    [[nodiscard]] bool IsCivicBoostValid(Id actor, Id civic) const;
    [[nodiscard]] bool IsAnyCivicBoostValid(Id actor) const;
    [[nodiscard]] std::vector<Id> FindValidCivicBoosts(Id actor) const;
    void StartCivicBoost(Quest&, Id actor);
    void OnCivicBoosted(Id actor, Id civic);
    void OnCivicCulturevated(Id actor, Id civic);

    [[nodiscard]] bool IsUnitUpgradeAvailable(Id actor, Id unit) const;
    [[nodiscard]] bool IsUnitValid(Id actor, Id unit) const;
    [[nodiscard]] bool IsAnyUnitValid(Id actor) const;
    [[nodiscard]] std::vector<Id> FindValidUnits(Id actor) const;
    void StartTrainUnit(Quest&, Id actor);
    void OnUnitCreated(Id actor, Id unit);
    void OnTrainUnitTechnologyResearched(Id actor, Id technology);
    void OnTrainUnitCivicCulturevated(Id actor, Id civic);
    [[nodiscard]] bool IsDistrictValid(Id actor, Id district) const;
    [[nodiscard]] bool IsAnyDistrictValid(Id actor) const;
    [[nodiscard]] std::vector<Id> FindValidDistricts(Id actor) const;
    void StartDistrict(Quest&, Id actor);
    void OnDistrictConstructed(Id actor, Id district);
    [[nodiscard]] bool IsClassValid(Id actor, Id person_class) const;
    [[nodiscard]] bool IsAnyClassValid(Id actor) const;
    [[nodiscard]] std::vector<Id> FindValidClasses(Id actor) const;
    void StartGreatPerson(Quest&, Id actor);
    void OnGreatPersonCreated(Id owner, bool great_person, Id person_class);

private:
    initialization::GameSignals* game_signals();
    void register_quest(Id, Kind);
    void cancel_upgraded_units(Id actor);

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

struct CommemorationDefinition {
    Hash hash;
    std::vector<std::string> modifier_ids;
};

struct CommemorationEffects {
    modifiers::ModifierSystem& system;
    std::span<const CommemorationDefinition> definitions;
    std::function<modifiers::Object(Id player, Id subtype, Id subvalue)> player_object;

    [[nodiscard]] const CommemorationDefinition* At(std::uint32_t index) const;
    [[nodiscard]] const CommemorationDefinition* Find(Hash type) const;
    [[nodiscard]] modifiers::Object MakeObject(Id player, Id type) const;
    void OnCommemorationBegun_AttachGameEffects(Id type, Id player);
    void OnCommemorationEnded_DetachGameEffects(Id type, Id player);

};

struct AdjustPlayerAlwaysAllowCommemorationQuestCount {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(eras::GameEras&, Id player) const;
    bool Remove(eras::GameEras&, Id player) const;

public:
    // XP2 declaration 0x23a5a70
    static const char * GetTypeName();
    // XP2 declaration 0x23a5a80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435f90
    void Destruct();
    // XP2 declaration 0x2586010
    static void Construct();
};

struct CommemorationAvailable {
    static void Unregister(NotificationPool&);
    Id player;
    [[nodiscard]] bool IsExpired(const eras::GameEras&) const;
    [[nodiscard]] bool IsValidForPhase(const Processor&) const;

public:
    // XP2 declaration 0x2d2abf0
    static void Construct();
    // XP2 declaration 0x2d2aca0
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters);
    // XP2 declaration 0x2d2acc0
    static void Register();
    // XP2 declaration 0x2d2ad80
    void Destruct();
};

} // namespace c6::quests

namespace c6::requirements {

class PlayerAlwaysAllowedCommemorationQuest final : public PlayerRequirement {
public:
    using Begun = Signal<std::int32_t, std::int32_t>;
    // Linux XP2 RVA 0x25b90d0
    PlayerAlwaysAllowedCommemorationQuest(PlayerQueries queries, Begun& begun)
        : PlayerRequirement(std::move(queries)), begun_(begun) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCommemorationBegun(std::int32_t type, std::int32_t player);

private:
    Begun& begun_;

public:
    // XP2 declaration 0x23b7170
    static const char * GetTypeName();
    // XP2 declaration 0x23b7180
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b7240
    // XP2 declaration 0x23b72a0
    void Destruct();
};

} // namespace c6::requirements
