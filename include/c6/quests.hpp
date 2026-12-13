#pragma once

#include "c6/geometry.hpp"
#include "c6/great_people.hpp"
#include "c6/influence.hpp"
#include "c6/modifiers.hpp"
#include "c6/player_requirements.hpp"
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

namespace c6::research { struct GameTechs; struct PlayerTechs; }
namespace c6::civics { struct GameCulture; struct PlayerCulture; }

namespace c6::quests {

using Id = std::int32_t;
using Hash = std::uint32_t;
using world::Quest;
inline constexpr Id none = -1;

struct PlayerQuests {
    const influence::Player* parent = nullptr;
    std::uint64_t archive_id = 0xffffffffu;

    void Initialize(const influence::Player& owner, bool participant);
    void Reset();
    void Uninitialize();
    [[nodiscard]] const influence::Player& GetPlayer() const;
    void DoTurn();
    [[nodiscard]] bool CanProposeQuests() const;
    [[nodiscard]] bool CanCompleteQuests() const;

#if 0 // XP2 scaffold
// GameCore::Player::Quests
public:
    // XP2 declaration 0x2b341c0
    ~PlayerQuests();
    // XP2 declaration 0x2b5ccc0  stock constructor
    PlayerQuests();
    // No separate body
    GameCore::Player::Instance & EditPlayer();
#endif // XP2 scaffold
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
    Listeners() = default;
    Listeners(const Listeners&) = delete;
    Listeners& operator=(const Listeners&) = delete;
    ~Listeners();
    void Clear(std::size_t first = 0);
    std::array<requirements::Unsubscribe, 5> handles{};
};

struct Registration : Listeners {
    explicit Registration(Kind type) : kind(type) {}
    Kind kind;
};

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
    world::Quests& records;
    Random& gameplay;
    influence::EnvoyEffects& envoys;
    Id assigned = 0, turn = 0;
    std::uint64_t archive_id = 0x8ffffu;
    std::vector<Hash> definitions{};
    Signals signals{};
    Listeners manager_listeners{};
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

    void Initialize(std::vector<Hash> collection, bool present);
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
    void register_quest(Id, Kind);
    void cancel_upgraded_units(Id actor);

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>
public:
    // XP2 declaration 0x22471a0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest> &&);
    // XP2 declaration 0x22484d0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a3af0
    void clear();
    // XP2 declaration 0x22f5910
    void reserve(uint32_t count);
    // XP2 declaration 0x22f5960
    void push_back(GameCore::Definition::Quest * value);
    // XP2 declaration 0x231d820
    c6::quests::Manager::iterator begin();
    // No separate body
    c6::quests::Manager::const_iterator begin() const;
    // No separate body
    c6::quests::Manager::const_iterator cbegin() const;
    // XP2 declaration 0x231d830
    c6::quests::Manager::iterator end();
    // No separate body
    c6::quests::Manager::const_iterator end() const;
    // No separate body
    c6::quests::Manager::const_iterator cend() const;
    // XP2 declaration 0x295cd80
    const GameCore::Definition::Quest * At(uint32_t index) const;
    // No separate body
    const GameCore::Definition::Quest * AtRow(int32_t) const;
    // No separate body
    const GameCore::Definition::Quest * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22f5950  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x26ab520  stock catalog-lookup
    uint32_t GetCount() const;
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>, &GameCore::Definitions::GetQuestDefinitions, void>
public:
    // XP2 declaration 0x26a8430
    ~IndexList();
    // XP2 declaration 0x26a8410
    IndexList();
    // No separate body
    IndexList(const std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > &);
    // No separate body
    void Initialize(const std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > &);
    // XP2 declaration 0x26a8bf0
    void Reset();
    // No separate body
    void Reset(const std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > &);
    // XP2 declaration 0x26a8c00
    const Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1, 0> > & get() const;
    // XP2 declaration 0x26a8bc0
    Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1, 0> > & edit();
    // XP2 declaration 0x26a8240
    const std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > & operator[](int i) const;
    // XP2 declaration 0x26a8320
    std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > & operator[](int i);
    // No separate body
    bool IsValidIndex(uint) const;
    // No separate body
    Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // No separate body
    Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // No separate body
    Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // No separate body
    Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::Logic::BaseQuest
public:
    // XP2 declaration 0x2c94c30  stock constructor
    Manager();
    // XP2 declaration 0x2c94c80
    // XP2 declaration 0x2c94cf0
    virtual ~Manager();  // virtual slot 0
    // No separate body
    virtual const char * GetTypeName() const = 0;  // virtual slot 2
    // XP2 declaration 0x2c94d50
    virtual void GetName(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const;  // virtual slot 3
    // XP2 declaration 0x2c94df0
    virtual void GetDescription(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const;  // virtual slot 4
    // XP2 declaration 0x2c94e90
    virtual void GetReward(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const;  // virtual slot 5
    // No separate body
    virtual void WriteParameterData(Serialization::OStream &, const GameCore::Quests::QuestData &) = 0;  // virtual slot 6
    // No separate body
    virtual void ReadParameterData(Serialization::IStream &, GameCore::Quests::QuestData &) = 0;  // virtual slot 7
private:
    // No separate body
    virtual void SubscribeToSignals_Impl() = 0;  // virtual slot 8
    // No separate body
    virtual bool IsValidToStartQuest_Impl(GameCore::PlayerTypes, GameCore::PlayerTypes) const = 0;  // virtual slot 9
    // No separate body
    virtual void StartQuest_Impl(GameCore::Quests::QuestData &, GameCore::PlayerTypes, GameCore::PlayerTypes) = 0;  // virtual slot 10
    // No separate body
    virtual void CompleteQuest_Impl(GameCore::Quests::QuestData &) = 0;  // virtual slot 11
    // No separate body
    virtual void CancelQuest_Impl(GameCore::Quests::QuestData &) = 0;  // virtual slot 12
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::Logic::ClearBarbarianCamp
public:
    // XP2 declaration 0x26ab1e0
    Manager();
    // XP2 declaration 0x2c95dd0
    // XP2 declaration 0x2c95e30
    virtual ~Manager();  // virtual slot 0
    // XP2 declaration 0x2c96350
    virtual const char * GetTypeName() const;  // virtual slot 2
    // XP2 declaration 0x2c96360
    virtual void WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data);  // virtual slot 6
    // XP2 declaration 0x2c96370
    virtual void ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data);  // virtual slot 7
private:
    // XP2 declaration 0x2c96020
    virtual bool IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const;  // virtual slot 9
    // XP2 declaration 0x2c960f0
    virtual void StartQuest_Impl(GameCore::Quests::QuestData & kQuestData, GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor);  // virtual slot 10
    // XP2 declaration 0x2c96100
    virtual void CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData);  // virtual slot 11
    // XP2 declaration 0x2c96120
    virtual void CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData);  // virtual slot 12
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::Logic::ConvertCapitalToReligion
public:
    // XP2 declaration 0x26ab160
    Manager();
    // XP2 declaration 0x2c964a0
    // XP2 declaration 0x2c96500
    virtual ~Manager();  // virtual slot 0
    // XP2 declaration 0x2c96810
    virtual const char * GetTypeName() const;  // virtual slot 2
    // XP2 declaration 0x2c96520
    virtual void WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data);  // virtual slot 6
    // XP2 declaration 0x2c96560
    virtual void ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data);  // virtual slot 7
private:
    // XP2 declaration 0x2c967a0
    virtual void CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData);  // virtual slot 11
    // XP2 declaration 0x2c967c0
    virtual void CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData);  // virtual slot 12
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::Logic::RecruitGreatPersonClass
public:
    // XP2 declaration 0x26ab3a0
    Manager();
    // XP2 declaration 0x2c96940
    // XP2 declaration 0x2c969a0
    virtual ~Manager();  // virtual slot 0
    // XP2 declaration 0x2c97060
    virtual const char * GetTypeName() const;  // virtual slot 2
    // XP2 declaration 0x2c96a50
    virtual void GetName(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const;  // virtual slot 3
    // XP2 declaration 0x2c96b40
    virtual void GetDescription(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const;  // virtual slot 4
    // XP2 declaration 0x2c969c0
    virtual void WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data);  // virtual slot 6
    // XP2 declaration 0x2c96a10
    virtual void ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data);  // virtual slot 7
private:
    // XP2 declaration 0x2c96dc0
    virtual bool IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const;  // virtual slot 9
    // XP2 declaration 0x2c96f70
    virtual void CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData);  // virtual slot 11
    // XP2 declaration 0x2c96f90
    virtual void CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData);  // virtual slot 12
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::Logic::SendTradeRoute
public:
    // XP2 declaration 0x26ab1a0
    Manager();
    // XP2 declaration 0x2c97820
    // XP2 declaration 0x2c97880
    virtual ~Manager();  // virtual slot 0
    // XP2 declaration 0x2c97ae0
    virtual const char * GetTypeName() const;  // virtual slot 2
    // XP2 declaration 0x2c97af0
    virtual void WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data);  // virtual slot 6
    // XP2 declaration 0x2c97b00
    virtual void ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data);  // virtual slot 7
private:
    // XP2 declaration 0x2c97a60
    virtual void StartQuest_Impl(GameCore::Quests::QuestData & kQuestData, GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor);  // virtual slot 10
    // XP2 declaration 0x2c97a90
    virtual void CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData);  // virtual slot 12
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::Logic::TrainUnitType
public:
    // XP2 declaration 0x26ab220  stock constructor
    Manager();
    // XP2 declaration 0x2c97c30
    // XP2 declaration 0x2c97cd0
    virtual ~Manager();  // virtual slot 0
    // XP2 declaration 0x2c986e0
    virtual const char * GetTypeName() const;  // virtual slot 2
    // XP2 declaration 0x2c97d80
    virtual void GetName(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const;  // virtual slot 3
    // XP2 declaration 0x2c97e70
    virtual void GetDescription(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const;  // virtual slot 4
    // XP2 declaration 0x2c97cf0
    virtual void WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data);  // virtual slot 6
    // XP2 declaration 0x2c97d40
    virtual void ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data);  // virtual slot 7
private:
    // XP2 declaration 0x2c982e0
    virtual bool IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const;  // virtual slot 9
    // XP2 declaration 0x2c98480
    virtual void CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData);  // virtual slot 11
    // XP2 declaration 0x2c984a0
    virtual void CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData);  // virtual slot 12
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::Logic::TriggerCivicBoost
public:
    // XP2 declaration 0x26ab340  stock constructor
    Manager();
    // XP2 declaration 0x2c98cc0
    // XP2 declaration 0x2c98d30
    virtual ~Manager();  // virtual slot 0
    // XP2 declaration 0x2c99440
    virtual const char * GetTypeName() const;  // virtual slot 2
    // XP2 declaration 0x2c98de0
    virtual void GetName(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const;  // virtual slot 3
    // XP2 declaration 0x2c98ed0
    virtual void GetDescription(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const;  // virtual slot 4
    // XP2 declaration 0x2c98d50
    virtual void WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data);  // virtual slot 6
    // XP2 declaration 0x2c98da0
    virtual void ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data);  // virtual slot 7
private:
    // XP2 declaration 0x2c991e0
    virtual bool IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const;  // virtual slot 9
    // XP2 declaration 0x2c99380
    virtual void CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData);  // virtual slot 11
    // XP2 declaration 0x2c993a0
    virtual void CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData);  // virtual slot 12
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::Logic::TriggerTechBoost
public:
    // XP2 declaration 0x26ab2e0  stock constructor
    Manager();
    // XP2 declaration 0x2c995f0
    // XP2 declaration 0x2c99660
    virtual ~Manager();  // virtual slot 0
    // XP2 declaration 0x2c99da0
    virtual const char * GetTypeName() const;  // virtual slot 2
    // XP2 declaration 0x2c99710
    virtual void GetName(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const;  // virtual slot 3
    // XP2 declaration 0x2c99800
    virtual void GetDescription(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const;  // virtual slot 4
    // XP2 declaration 0x2c99680
    virtual void WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data);  // virtual slot 6
    // XP2 declaration 0x2c996d0
    virtual void ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data);  // virtual slot 7
private:
    // XP2 declaration 0x2c99b40
    virtual bool IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const;  // virtual slot 9
    // XP2 declaration 0x2c99ce0
    virtual void CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData);  // virtual slot 11
    // XP2 declaration 0x2c99d00
    virtual void CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData);  // virtual slot 12
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::Logic::ZoneDistrictType
public:
    // XP2 declaration 0x26ab2a0
    Manager();
    // XP2 declaration 0x2c99f50
    // XP2 declaration 0x2c99fb0
    virtual ~Manager();  // virtual slot 0
    // XP2 declaration 0x2c9a640
    virtual const char * GetTypeName() const;  // virtual slot 2
    // XP2 declaration 0x2c9a060
    virtual void GetName(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const;  // virtual slot 3
    // XP2 declaration 0x2c9a150
    virtual void GetDescription(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const;  // virtual slot 4
    // XP2 declaration 0x2c99fd0
    virtual void WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data);  // virtual slot 6
    // XP2 declaration 0x2c9a020
    virtual void ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data);  // virtual slot 7
private:
    // XP2 declaration 0x2c9a380
    virtual bool IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const;  // virtual slot 9
    // XP2 declaration 0x2c9a520
    virtual void CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData);  // virtual slot 11
    // XP2 declaration 0x2c9a540
    virtual void CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData);  // virtual slot 12
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Quests::Manager
public:
    // XP2 declaration 0x26a6e50
    static const GameCore::Quests::Manager & Get();
    // XP2 declaration 0x26a6f10
    static GameCore::Quests::Manager * CreateComponent();
    // No separate body
    const GameCore::Game::Instance & GetParent() const;
    // XP2 declaration 0x26a8d10  stock game-access
    GameCore::Game::Instance & EditParent();
    // XP2 declaration 0x26a6f80  stock constructor
    Manager();
    // XP2 declaration 0x26a71e0
    // XP2 declaration 0x26a7260
    virtual ~Manager();  // virtual slot 0
    // No separate body
    Manager(const GameCore::Quests::Manager &);
    // No separate body
    GameCore::Quests::Manager & operator=(const GameCore::Quests::Manager &);
    // XP2 declaration 0x26a78c0
    void GetActiveQuestName(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest, String::Basic & sText) const;
    // XP2 declaration 0x26a7a10
    void GetActiveQuestDescription(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest, String::Basic & sText) const;
    // XP2 declaration 0x26a7b60
    void GetActiveQuestReward(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest, String::Basic & sText) const;
    // XP2 declaration 0x2c958b0  stock game-access
    eastl::vector<GameCore::Quests::QuestData, eastl::allocator> & GetCurrentQuestData();
    // No separate body
    const eastl::vector<GameCore::Quests::QuestData, eastl::allocator> & GetCurrentQuestData() const;
    // No separate body
    const eastl::vector<GameCore::Quests::QuestData, eastl::allocator> & GetCompletedQuestData() const;
#endif // XP2 scaffold
};

struct CommemorationDefinition {
    Hash hash;
    std::vector<std::string> modifier_ids;
};

struct CommemorationEffects {
    modifiers::ModifierSystem& system;
    std::span<const CommemorationDefinition> definitions;
    std::function<modifiers::Object(Id player, Id subtype, Id subvalue)> player_object;

    [[nodiscard]] const CommemorationDefinition* Find(Hash type) const;
    [[nodiscard]] modifiers::Object MakeObject(Id player, Id type) const;
    void OnCommemorationBegun_AttachGameEffects(Id type, Id player);
    void OnCommemorationEnded_DetachGameEffects(Id type, Id player);

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>
public:
    // XP2 declaration 0x2246780
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType> &&);
    // XP2 declaration 0x2249910
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229f410
    void clear();
    // XP2 declaration 0x22b9940
    void reserve(uint32_t count);
    // XP2 declaration 0x22b9980
    void push_back(GameCore::Definition::CommemorationType * value);
    // XP2 declaration 0x228b370
    c6::quests::CommemorationEffects::iterator begin();
    // XP2 declaration 0x21042e0
    c6::quests::CommemorationEffects::const_iterator begin() const;
    // No separate body
    c6::quests::CommemorationEffects::const_iterator cbegin() const;
    // XP2 declaration 0x228b380
    c6::quests::CommemorationEffects::iterator end();
    // XP2 declaration 0x21042f0
    c6::quests::CommemorationEffects::const_iterator end() const;
    // No separate body
    c6::quests::CommemorationEffects::const_iterator cend() const;
    // XP2 declaration 0x295d410  stock catalog-lookup
    const GameCore::Definition::CommemorationType * At(uint32_t index) const;
    // XP2 declaration 0x2112800
    const GameCore::Definition::CommemorationType * AtRow(int32_t rowid) const;
    // No separate body
    const GameCore::Definition::CommemorationType * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x21127f0
    uint32_t size() const;
    // XP2 declaration 0x21042d0
    uint32_t GetCount() const;
#endif // XP2 scaffold
};

struct AdjustPlayerAlwaysAllowCommemorationQuestCount {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(eras::GameEras&, Id player) const;
    bool Remove(eras::GameEras&, Id player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount
public:
    // XP2 declaration 0x2435f90
    virtual ~AdjustPlayerAlwaysAllowCommemorationQuestCount();  // virtual slot 0
    // XP2 declaration 0x2586010
    AdjustPlayerAlwaysAllowCommemorationQuestCount();
    // XP2 declaration 0x23a5a70
    static const char * GetTypeName();
    // XP2 declaration 0x23a5a80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct CommemorationAvailable {
    Id player;
    [[nodiscard]] bool IsExpired(const eras::GameEras&) const;
    [[nodiscard]] bool IsValidForPhase(const Processor&) const;
};

} // namespace c6::quests

namespace c6::requirements {

class PlayerAlwaysAllowedCommemorationQuest final : public PlayerRequirement {
public:
    using Begun = Signal<std::int32_t, std::int32_t>;
    PlayerAlwaysAllowedCommemorationQuest(PlayerQueries queries, Begun& begun)
        : PlayerRequirement(std::move(queries)), begun_(begun) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCommemorationBegun(std::int32_t type, std::int32_t player);

private:
    Begun& begun_;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest
public:
    // XP2 declaration 0x25b90d0
    PlayerAlwaysAllowedCommemorationQuest();
    // XP2 declaration 0x23b7240
    // XP2 declaration 0x23b72a0
    virtual ~PlayerAlwaysAllowedCommemorationQuest();  // virtual slot 0
    // XP2 declaration 0x23b7170
    static const char * GetTypeName();
    // XP2 declaration 0x23b7180
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::requirements

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Quests::QuestData
namespace GameCore::Quests {
class QuestData {
public:
    // XP2 declaration 0x2c9aa80
    AutoVariableString toString() const;
    GameCore::Quests::QuestStates m_eState;  // offset 0x0
    GameCore::PlayerTypes m_eClient;  // offset 0x4
    GameCore::PlayerTypes m_eActor;  // offset 0x8
    GameCore::QuestTypes m_eType;  // offset 0xc
    int m_iID;  // offset 0x10
    int m_iTurnStarted;  // offset 0x14
    int m_iTurnCompleted;  // offset 0x18
    int m_iPrimaryParameter;  // offset 0x1c
    int m_iSecondaryParameter;  // offset 0x20
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Reporting::Notification::CommemorationAvailable
namespace GameCore::Reporting::Notification {
class CommemorationAvailable : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2ad80
    virtual ~CommemorationAvailable();  // virtual slot 0
    // XP2 declaration 0x2d2abf0
    CommemorationAvailable();
    // XP2 declaration 0x2d2acc0
    static void Register();
    // XP2 declaration 0x2d2acf0
    static void Unregister();
protected:
    // XP2 declaration 0x2d2aca0
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>
namespace GameCore::Utilities {
class WeightedVector<GameCore::QuestTypes, 1> {
private:
    /* template argument T = GameCore::QuestTypes */
    /* template argument Nui = 1 */
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::WeightedElement, 1>;
    using iterator = GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::WeightedElement *;
public:
    // XP2 declaration 0x26a8cb0
    WeightedVector();
    // XP2 declaration 0x26a8d90
    ~WeightedVector();
    // No separate body
    const GameCore::QuestTypes & GetElement(unsigned int) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // No separate body
    void SetWeight(unsigned int, int);
    // No separate body
    int GetTotalWeight();
    // XP2 declaration 0x26a8cc0
    unsigned int push_back(const GameCore::QuestTypes & element, int iWeight);
    // No separate body
    void clear();
    // No separate body
    void resize(uint);
    // No separate body
    void reserve(uint);
    // XP2 declaration 0x26a8d00
    int size() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::iterator begin();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::const_iterator begin() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::iterator end();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::iterator erase(GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    GameCore::QuestTypes ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::QuestTypes ChooseAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::QuestTypes ChooseByWeight(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::QuestTypes ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::WeightedElement
namespace GameCore::Utilities {
struct WeightedVector<GameCore::QuestTypes, 1>::WeightedElement {
public:
    // XP2 declaration 0x26ab970
    WeightedElement();
    // XP2 declaration 0x26abaf0
    WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::WeightedElement & source);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
    GameCore::QuestTypes m_Element;  // offset 0x0
    int m_iWeight;  // offset 0x4
    // No separate body
    bool operator<(const GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::WeightedElement &) const;
};
}
#endif // XP2 scaffold
