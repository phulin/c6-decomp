#pragma once

#include "c6/geometry.hpp"

#include <cstdint>
#include <functional>
#include <initializer_list>
#include <map>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <variant>
#include <vector>

namespace c6 { class Treasury; struct Map; }
namespace c6::visibility { struct Manager; }
namespace c6::great_people { struct GreatPeople; class GreatPeoplePoints; }
namespace c6::eras { struct GameEras; }
namespace c6::religion { struct GameReligion; struct PlayerReligion; struct FoundingEffects; }
namespace c6::world { struct Religion; struct Congress; }
namespace c6::research { struct GameTechs; struct PlayerTechs; enum class Report : std::uint32_t; }
namespace c6::civics { struct GameCulture; struct PlayerCulture; enum class Report : std::uint32_t; }
namespace c6::governors { struct Governors; }

namespace c6::archaeology { struct World; }
namespace c6::culture_operations { struct ActivationPlot; }
namespace c6::found_city { struct Record; }
namespace c6::initialization { struct StartingUnit; }
namespace c6::unit_lifetime { struct Manager; }

namespace c6::player_operations {

using Hash = std::uint32_t;
using Id = std::int32_t;

enum class Operation : Hash {
    research = 0x6e273371, declare_war = 0xb6e469af, make_peace = 0x19a71b70,
    progress_civic = 0x9fa5c528, found_pantheon = 0x9671c7d1, found_religion = 0xa4daffb5,
    add_belief = 0xf8828e24, give_influence_token = 0x99ec0bce,
    recruit_great_person = 0xe8e854ba, reject_great_person = 0x05ace248,
    patronize_great_person = 0xebdeb9f6, unlock_policies = 0xbd51f5f4,
    levy_military = 0xe6e2dbb2, return_levied_military = 0x61aee7dd,
    set_escape_route = 0x63737dc4, choose_artifact_player = 0x07247e03,
    move_great_work = 0x291d387e, appoint_governor = 0xa68659ab, assign_governor = 0xf97c278b,
    promote_governor = 0x7d3da99d, commemorate = 0x9e4ddfd9, compliment_pride_moment = 0x9fc14f7a,
    reject_emergency = 0xd57e9eb6, accept_emergency = 0xedbb0064, name_corporation = 0x14180186,
    execute_script = 0xc665ad08, start_observer_mode = 0xdaa47655,
    hire_clan = 0x93d53977, bribe_clan = 0x5229c613, ransom_clan = 0x3bcabf44, incite_clan = 0xd2a827ab,
    discussion_selection = 0xe4d75de3, discussion_vote = 0x456ca949, indicate_desire = 0x20260530,
    looked_at_available = 0x1b75025a, resolution_selection = 0x89885d57,
    resolution_vote = 0xb0cfd998, submit_turn = 0x35239b93
};

namespace key {
inline constexpr Hash tech = 0x14b7f8a8, civic = 0xa60f82f4, insert_mode = 0xac2fdc09,
    belief = 0xa44b2907, religion = 0x22a25b8b, religion_name = 0x0addd95f,
    player_one = 0x0483191c, player_two = 0x6f25158b, individual = 0x385fc342, yield = 0x2b8aba02,
    district = 0x5fae19ef, unit = 0xc26f6f5b, city_src = 0x262cb79e, city_dest = 0xe5f2cf9b,
    great_work = 0xdc6e26b0, building_src = 0x84dbad68, building_dest = 0xb18e6fa8, slot = 0x2baddf94,
    governor = 0xaf5e1625, promotion = 0x6d4bd4ea, commemoration = 0x6a475e64, moment = 0xdcbf23c7,
    emergency = 0x15323433, other_player = 0xba2f6c9f, resource = 0x1c32c6fc,
    corporation_name = 0x71730cc2, discussion = 0xfb44138c, flags = 0xc65a8ea6, votes = 0x4adaf2b8,
    resolution = 0x0ee7635d, selection = 0xf6c73455, option = 0xdf52dc5b;
}

// Scalar values retain their original 32 bits until the consumer converts them.
using Array = std::vector<Hash>;
using Value = std::variant<Hash, Array, std::string, std::vector<std::uint8_t>>;
// TypedVariantVectorMap keeps the first insertion position on replacement.
// The host's key names and signed integer tags do not change gameplay lookup.
class Parameters {
public:
    struct Entry {
        Hash first;
        Value second{};
        std::string name{};
        bool signed_integer = false;
        bool operator==(const Entry&) const = default;
    };

    Parameters() = default;
    Parameters(std::initializer_list<Entry>);
    auto begin() const { return entries.begin(); }
    auto end() const { return entries.end(); }
    auto size() const { return entries.size(); }
    bool empty() const { return entries.empty(); }
    void clear() { entries.clear(); }
    std::vector<Entry>::const_iterator find(Hash) const;
    bool contains(Hash key) const { return find(key) != end(); }
    const Value& at(Hash) const;
    Value& operator[](Hash);
    void set(Entry);
    void erase(Hash);
    bool operator==(const Parameters&) const = default;

private:
    std::vector<Entry> entries;
};

struct Request {
    Operation type;
    Id mode;
    Parameters parameters{};
    Request();
    Request(const Request&);
    Request(Request&&) noexcept;
    Request& operator=(const Request&);
    [[nodiscard]] const Parameters& GetParameters() const;
    Parameters& EditParameters();

#if 0 // XP2 scaffold
// GameCore::Player::Operations::Request
public:
    // XP2 declaration 0x203b620
    ~Request();
#endif // XP2 scaffold
};

struct BaseHandler {
    // Linux XP2 RVA 0x26a4db0
    [[nodiscard]] virtual bool CanBeInterrupted() const { return false; }
    // Linux XP2 RVA 0x2b56010
    virtual bool Deactivate() { return true; }
    Operation type;
    Id player = -1;
    Parameters parameters{};

    explicit BaseHandler(Operation operation) : type(operation) {}
    virtual ~BaseHandler() = default;
    void Initialize(Id, const Request&);
    [[nodiscard]] virtual bool MakeRequest(Id, const Parameters&, Request*) const;
    [[nodiscard]] virtual bool CanStart(bool visible_only, Parameters* results) const = 0;
    virtual void Start() = 0;

#if 0 // XP2 scaffold
// GameCore::Player::Operations::BaseHandler
public:
    // XP2 declaration 0x2b55fc0
    BaseHandler();
    // XP2 declaration 0x26a4d70
    // XP2 declaration 0x2b56080
    virtual ~BaseHandler();  // virtual slot 0
    // XP2 declaration 0x2b55fe0
    void Initialize(GameCore::PlayerTypes ePlayer, const GameCore::Player::Operations::ParameterMap & kParameters);
    // XP2 declaration 0x2b56070
    GameCore::Player::Operations::Types::TypeHash GetType() const;
    // No separate body
    virtual bool CanStart(bool, GameCore::Player::Operations::ResultsType *) const = 0;  // virtual slot 2
    // XP2 declaration 0x2b56090
    virtual void Start();  // virtual slot 4
    // XP2 declaration 0x2b56040
    virtual bool Write(Serialization::OStream & saveTo) const;  // virtual slot 7
    // XP2 declaration 0x2b56050
    virtual bool Read(Serialization::IStream & loadFrom);  // virtual slot 8
#endif // XP2 scaffold
};

using Handler = std::unique_ptr<BaseHandler>;
using Factory = std::function<Handler()>;

struct Factories {
    Factory script{}, observer{}, hire{}, bribe{}, ransom{}, incite{};
};

struct Registry {
    struct Entry {
        std::string name;
        Factory factory;
    };
    std::map<Hash, std::string> names{};
    std::map<Operation, Entry> handlers{};

    void RegisterName(const char*);
    [[nodiscard]] const char* GetKeyName(Hash) const;
    void RegisterHandler(Operation, const Factory&);
    void RegisterHandler(const char*, const Factory&);
    void Initialize(const Factories& = {});
    [[nodiscard]] Handler CreateHandler(Operation) const;
    [[nodiscard]] Handler CreateHandler(Id, const Request&) const;

#if 0 // XP2 scaffold
// GameCore::Player::Operations::Manager
public:
    // XP2 declaration 0x2b56d50
    static void Uninitialize();
    // XP2 declaration 0x2b562f0
    static AutoVariableString toString(const GameCore::Player::Operations::Request & kRequest);
    // XP2 declaration 0x2b56970
    static const char * GetSafeKeyName(uint uiKey);
    // XP2 declaration 0x2b567e0
    static const char * GetKeyNameOrNumber(uint uiKey, char * pszBuffer, uint uiBufferSize);
#endif // XP2 scaffold
};

struct Effects {
    virtual ~Effects() = default;
    virtual void ReportOperation(Id player, Hash operation) = 0;
    virtual void UpdateEndTurnBlockingState(Id player) = 0;
};

struct Religion {
    religion::GameReligion& game;
    world::Religion& world;
    religion::PlayerReligion& player;
    religion::FoundingEffects& effects;
    Id turn;
};

struct Technologies {
    const research::GameTechs& game;
    research::PlayerTechs& player;
    std::span<const Hash> hashes{};
    std::function<void(research::Report, Id)> report{};
};

struct Civics {
    const civics::GameCulture& game;
    civics::PlayerCulture& player;
    std::span<const Hash> hashes{};
    std::function<void(civics::Report, Id)> report{};
};

struct Unlock {
    Id cost;
    bool with_faith;
    Treasury* treasury;
    std::function<void(Id)> report_civic_completed;
};

struct Congress {
    world::Congress& world;
    Id current_turn;
    Id& considered_turn;
    Id& completed_turn;
    std::function<void(bool)> change_desire{};
    std::function<Hash(Id resolution)> target_kind{};
    std::function<void(Id player, Id resolution, Hash kind, Id selection, Id option)> decide{};
};

// Ordered units and building storage are supplied by the culture and unit managers.
struct Archaeology {
    Hash unit, home_city;
    Id home_building, artifact, work;
    bool choosing;
    bool can_extract_sea = false;
    std::function<void()> unsubscribe_home{};

    Archaeology();
    Archaeology(Hash parent, Hash city, Id building, Id record, Id great_work, bool pending, bool sea = false)
        : unit(parent), home_city(city), home_building(building), artifact(record), work(great_work),
          choosing(pending), can_extract_sea(sea) {}
    Archaeology(const Archaeology&) = default;
    Archaeology& operator=(const Archaeology&) = default;
    Archaeology(Archaeology&&) = default;
    Archaeology& operator=(Archaeology&&) noexcept;

    void SubscribeHome(unit_lifetime::Manager&, const initialization::StartingUnit&);
    void OnHomeCityDestroyed(unit_lifetime::Manager&, initialization::StartingUnit* parent,
                             const found_city::Record* city, Id building, Id plot, bool pillaged);
    [[nodiscard]] bool GetExtractArtifact(const archaeology::World&, const initialization::StartingUnit*,
                                          const Map::Plot*) const;
    void GetActivationPlots(const archaeology::World&, const initialization::StartingUnit&,
                            std::vector<culture_operations::ActivationPlot>&, Id range = -1) const;

    void Initialize(Hash unit_id);
    void Reset();

    [[nodiscard]] Hash GetHomeCityID() const;
    [[nodiscard]] Id GetHomeBuilding() const;
    [[nodiscard]] Id GetArtifactIndex() const;
    [[nodiscard]] Id GetGreatWorkIndex() const;
    [[nodiscard]] bool IsChoosingArtifact() const;
    [[nodiscard]] bool IsCanExtractSeaArtifacts() const;
    void SetArtifactIndex(Id);
    void SetGreatWorkIndex(Id);
    void SetChoosingArtifact(bool);
    void SetCanExtractSeaArtifacts(bool);

#if 0 // XP2 scaffold
// GameCore::Unit::Archaeology
public:
    // XP2 declaration 0x2c12520
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

struct Artifacts {
    std::function<Archaeology*()> next;
    std::function<void(Id work, Id owner)> set_player;
    std::function<void(Archaeology&)> add_to_building;
    std::function<void(Hash unit)> report_chosen;
    std::function<Id(Hash city, Id building)> free_slot;
    std::function<void(const std::function<void(const Archaeology&)>&)> for_each_unit;
    std::function<void(Hash unit, Id)> report_removal;
    std::function<void(Hash unit)> delayed_destroy;
};

struct WorkCity {
    std::function<Id(Id building, Id slot)> at;
    std::function<Id(Id work)> remove;
    std::function<void(Id work, Id building, Id slot)> add;
};

struct Works {
    std::function<WorkCity*(Id player, Hash city)> city;
    std::function<Id(Id work)> type;
    std::function<void(WorkCity&, Id type)> source_signal, destination_signal;
    std::function<void(WorkCity& from, WorkCity& to, Id work, Id building)> report;
};

// Callbacks are bound to this player except for diplomacy's explicit pair.
struct Calls {
    std::function<bool(Id)> valid_player{};
    std::function<void(Id, Id, Hash war, bool, bool, bool)> declare_war{};
    std::function<void(Id, Id, bool)> make_peace{};
    std::function<void(Id)> levy{}, return_levied{}, give_token{};
    std::function<void(Id player, Id resource, const char*)> name_corporation{};
    std::function<Id*(Hash unit)> find_escape_route{};
    std::function<Id*()> next_escape_route{};
    std::function<void(Id&)> resolve_escape{};
};

struct Manager {
    const Registry& registry;
    Effects& effects;
    Id player;
    bool turn_active, strategic_commands, human, paused;

    std::optional<Religion> faith{};
    std::optional<Technologies> technologies{};
    std::optional<Civics> culture{};
    std::span<const Hash> districts{};
    governors::Governors* governors = nullptr;
    Congress* congress = nullptr;
    great_people::GreatPeople* people = nullptr;
    great_people::GreatPeoplePoints* points = nullptr;
    eras::GameEras* eras = nullptr;
    Unlock* unlock = nullptr;
    Artifacts* artifacts = nullptr;
    Works* works = nullptr;
    Calls calls{};

    static bool GetInsertMode(const Parameters&, Request&);
    [[nodiscard]] bool MakeRequest(Operation, const Parameters&, Request&) const;
    [[nodiscard]] bool CanStart(Operation, const Parameters&, bool visible_only, Parameters* results = nullptr) const;
    [[nodiscard]] static bool CanStart(const BaseHandler*, bool visible_only, Parameters* results = nullptr);
    [[nodiscard]] bool CanStart(const Request&, bool visible_only) const;
    void Process(const Request&) const;
};

struct StartObserverMode : BaseHandler {
    const Map& map;
    visibility::Manager& sight;
    std::function<void(Id)> set_observer;

    StartObserverMode(const Map&, visibility::Manager&, std::function<void(Id)>);
    bool MakeRequest(Id, const Parameters&, Request*) const override;
    bool CanStart(bool, Parameters*) const override;
    void Start() override;

#if 0 // XP2 scaffold
// GameCore::Player::Operations::StartObserverMode
public:
    // XP2 declaration 0x2b5a600
    virtual ~StartObserverMode();  // virtual slot 0
    // XP2 declaration 0x2b5a570
    virtual bool Write(Serialization::OStream & saveTo) const;  // virtual slot 7
    // XP2 declaration 0x2b5a580
    virtual bool Read(Serialization::IStream & loadFrom);  // virtual slot 8
    // XP2 declaration 0x2b5a590
    static GameCore::Player::Operations::BaseHandler * Create();
protected:
    // No separate body
    bool TryScriptCallback(const char *);
#endif // XP2 scaffold
};

} // namespace c6::player_operations
