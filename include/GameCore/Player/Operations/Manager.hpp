#pragma once

#include "GameCore/Player/Operations/HandlerEntry.hpp"
#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include "GameCore/Map/IInstance.hpp"

#include <cstdint>
#include <functional>
#include <initializer_list>
#include <iosfwd>
#include <map>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <variant>
#include <vector>

namespace GameCore::Lua { struct Host; }
namespace GameCore::Player { class Treasury; }
namespace GameCore::Map { struct IInstance; }
namespace GameCore::Map::Player::Visibility { struct Manager; }
namespace GameCore::Game { struct GreatPeople; }
namespace GameCore::Player { class GreatPeoplePoints; }

namespace GameCore::Game {

struct Eras;

struct Religion;

} // namespace GameCore::Game

namespace GameCore::Player { struct Religion; }
namespace Simulation::Religion { struct FoundingEffects; }
namespace Simulation::World { struct Religion; struct Congress; }
namespace GameCore::Game { struct Techs; }
namespace GameCore::Player { struct Techs; }
namespace Simulation::Research { enum class Report : std::uint32_t; }
namespace GameCore::Game { struct Culture; }
namespace GameCore::Player { struct Culture; }
namespace Simulation::Civics { enum class Report : std::uint32_t; }
namespace GameCore::Player { struct Governors; }
namespace GameCore::Game { struct Archaeology; }
namespace Simulation::CultureOperations { using ActivationPlot = GameCore::Unit::Movement::PlotEntry; }
namespace GameCore::City { struct Instance; }

namespace GameCore::Unit {

struct Instance;

struct Manager;

} // namespace GameCore::Unit

namespace Simulation::PlayerOperations {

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

namespace Key {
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

}

namespace GameCore::Player::Operations {

struct Request {
    Simulation::PlayerOperations::Operation type;
    Simulation::PlayerOperations::Id mode;
    Simulation::PlayerOperations::Parameters parameters{};
    Request();
    ~Request();
    Request(const Request&);
    Request(Request&&) noexcept;
    Request& operator=(const Request&);
    [[nodiscard]] const Simulation::PlayerOperations::Parameters& GetParameters() const;
    Simulation::PlayerOperations::Parameters& EditParameters();
};

struct BaseHandler {
    // Linux XP2 RVA 0x26a4db0
    [[nodiscard]] virtual bool CanBeInterrupted() const { return false; }
    // Linux XP2 RVA 0x2b56010
    virtual bool Deactivate() { return true; }
    Simulation::PlayerOperations::Operation type;
    Simulation::PlayerOperations::Id player = -1;
    Simulation::PlayerOperations::Parameters parameters{};

    BaseHandler();
    explicit BaseHandler(Simulation::PlayerOperations::Operation operation) : BaseHandler() { type = operation; }
    virtual ~BaseHandler();
    Simulation::PlayerOperations::Operation GetType() const;
    void Initialize(Simulation::PlayerOperations::Id, const Simulation::PlayerOperations::Parameters&);
    void Initialize(Simulation::PlayerOperations::Id, const Request&);
    [[nodiscard]] virtual bool MakeRequest(Simulation::PlayerOperations::Id, const Simulation::PlayerOperations::Parameters&, Request*) const;
    [[nodiscard]] virtual bool CanStart(bool visible_only, Simulation::PlayerOperations::Parameters* results) const = 0;
    virtual void Start();
    virtual bool Write(std::ostream&) const;
    virtual bool Read(std::istream&);

    // XP2 declaration 0x2b56080
    void Destruct();
};

} // namespace GameCore::Player::Operations

namespace Simulation::PlayerOperations {

struct Factories {
    Factory script{}, observer{}, hire{}, bribe{}, ransom{}, incite{};

    // The host must outlive this binding and all handlers it creates.
    void BindScript(GameCore::Lua::Host&);
};

}

namespace GameCore::Player::Operations {

struct Manager {
    std::map<Simulation::PlayerOperations::Hash, std::string> names{};
    std::map<Simulation::PlayerOperations::Operation, GameCore::Player::Operations::HandlerEntry> handlers{};

    void RegisterName(const char*);
    [[nodiscard]] const char* GetKeyName(Simulation::PlayerOperations::Hash) const;
    void RegisterHandler(Simulation::PlayerOperations::Operation, const Simulation::PlayerOperations::Factory&);
    void RegisterHandler(const char*, const Simulation::PlayerOperations::Factory&);
    void Initialize(const Simulation::PlayerOperations::Factories& = {});
    [[nodiscard]] Simulation::PlayerOperations::Handler CreateHandler(Simulation::PlayerOperations::Operation) const;
    [[nodiscard]] Simulation::PlayerOperations::Handler CreateHandler(Simulation::PlayerOperations::Id, const Request&) const;

public:
    // XP2 declaration 0x2b562f0
    // DWARF: static AutoVariableString toString(const GameCore::Player::Operations::Request & kRequest);
    static AutoVariableString toString(const GameCore::Player::Operations::Request & kRequest);
    // XP2 declaration 0x2b567e0
    static const char * GetKeyNameOrNumber(unsigned int uiKey, char * pszBuffer, unsigned int uiBufferSize);
    // XP2 declaration 0x2b56970
    static const char * GetSafeKeyName(unsigned int uiKey);
    static void Uninitialize();
};

} // namespace GameCore::Player::Operations

namespace Simulation::PlayerOperations {

struct Effects {
    virtual ~Effects() = default;
    virtual void ReportOperation(Id player, Hash operation) = 0;
    virtual void UpdateEndTurnBlockingState(Id player) = 0;
};

struct Religion {
    GameCore::Game::Religion& game;
    World::Religion& world;
    GameCore::Player::Religion& player;
    Simulation::Religion::FoundingEffects& effects;
    Id turn;
};

struct Technologies {
    const GameCore::Game::Techs& game;
    GameCore::Player::Techs& player;
    std::span<const Hash> hashes{};
    std::function<void(Research::Report, Id)> report{};
};

struct Civics {
    const GameCore::Game::Culture& game;
    GameCore::Player::Culture& player;
    std::span<const Hash> hashes{};
    std::function<void(Simulation::Civics::Report, Id)> report{};
};

struct Unlock {
    Id cost;
    bool with_faith;
    GameCore::Player::Treasury* treasury;
    std::function<void(Id)> report_civic_completed;
};

struct Congress {
    World::Congress& world;
    Id current_turn;
    Id& considered_turn;
    Id& completed_turn;
    std::function<void(bool)> change_desire{};
    std::function<Hash(Id resolution)> target_kind{};
    std::function<void(Id player, Id resolution, Hash kind, Id selection, Id option)> decide{};
};

}

namespace GameCore::Unit {

// Ordered units and building storage are supplied by the culture and unit managers.
struct Archaeology {
    Simulation::PlayerOperations::Hash unit, home_city;
    Simulation::PlayerOperations::Id home_building, artifact, work;
    bool choosing;
    bool can_extract_sea = false;
    std::function<void()> unsubscribe_home{};

    Archaeology();
    Archaeology(Simulation::PlayerOperations::Hash parent, Simulation::PlayerOperations::Hash city, Simulation::PlayerOperations::Id building, Simulation::PlayerOperations::Id record, Simulation::PlayerOperations::Id great_work, bool pending, bool sea = false)
        : unit(parent), home_city(city), home_building(building), artifact(record), work(great_work),
          choosing(pending), can_extract_sea(sea) {}
    Archaeology(const Archaeology&) = default;
    Archaeology& operator=(const Archaeology&) = default;
    Archaeology(Archaeology&&) = default;
    Archaeology& operator=(Archaeology&&) noexcept;

    void SubscribeHome(Manager&, const Instance&);
    void OnHomeCityDestroyed(Manager&, Instance* parent,
                             const GameCore::City::Instance* city, Simulation::PlayerOperations::Id building, Simulation::PlayerOperations::Id plot, bool pillaged);
    [[nodiscard]] bool GetExtractArtifact(const GameCore::Game::Archaeology&, const Instance*,
                                          const GameCore::Map::IInstance::Plot*) const;
    void GetActivationPlots(const GameCore::Game::Archaeology&, const Instance&,
                            std::vector<Simulation::CultureOperations::ActivationPlot>&, Simulation::PlayerOperations::Id range = -1) const;

    void Initialize(Simulation::PlayerOperations::Hash unit_id);
    void Reset();

    [[nodiscard]] GameCore::IDType GetHomeCityID() const;
    [[nodiscard]] Simulation::PlayerOperations::Id GetHomeBuilding() const;
    [[nodiscard]] Simulation::PlayerOperations::Id GetArtifactIndex() const;
    [[nodiscard]] Simulation::PlayerOperations::Id GetGreatWorkIndex() const;
    [[nodiscard]] bool IsChoosingArtifact() const;
    [[nodiscard]] bool IsCanExtractSeaArtifacts() const;
    void SetArtifactIndex(Simulation::PlayerOperations::Id);
    void SetGreatWorkIndex(Simulation::PlayerOperations::Id);
    void SetChoosingArtifact(bool);
    void SetCanExtractSeaArtifacts(bool);

public:
    // XP2 declaration 0x2c12520
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit

namespace Simulation::PlayerOperations {

struct Artifacts {
    std::function<GameCore::Unit::Archaeology*()> next;
    std::function<void(Id work, Id owner)> set_player;
    std::function<void(GameCore::Unit::Archaeology&)> add_to_building;
    std::function<void(Hash unit)> report_chosen;
    std::function<Id(Hash city, Id building)> free_slot;
    std::function<void(const std::function<void(const GameCore::Unit::Archaeology&)>&)> for_each_unit;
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
    const GameCore::Player::Operations::Manager& registry;
    Effects& effects;
    Id player;
    bool turn_active, strategic_commands, human, paused;

    std::optional<Religion> faith{};
    std::optional<Technologies> technologies{};
    std::optional<Civics> culture{};
    std::span<const Hash> districts{};
    GameCore::Player::Governors* governors = nullptr;
    Congress* congress = nullptr;
    GameCore::Game::GreatPeople* people = nullptr;
    GameCore::Player::GreatPeoplePoints* points = nullptr;
    GameCore::Game::Eras* eras = nullptr;
    Unlock* unlock = nullptr;
    Artifacts* artifacts = nullptr;
    Works* works = nullptr;
    Calls calls{};

    static bool GetInsertMode(const Parameters&, GameCore::Player::Operations::Request&);
    [[nodiscard]] bool MakeRequest(Operation, const Parameters&, GameCore::Player::Operations::Request&) const;
    [[nodiscard]] bool CanStart(Operation, const Parameters&, bool visible_only, Parameters* results = nullptr) const;
    [[nodiscard]] static bool CanStart(const GameCore::Player::Operations::BaseHandler*, bool visible_only, Parameters* results = nullptr);
    [[nodiscard]] bool CanStart(const GameCore::Player::Operations::Request&, bool visible_only) const;
    void Process(const GameCore::Player::Operations::Request&) const;
};

}

namespace GameCore::Player::Operations {

struct StartObserverMode : BaseHandler {
    const GameCore::Map::IInstance& map;
    GameCore::Map::Player::Visibility::Manager& sight;
    std::function<void(Simulation::PlayerOperations::Id)> set_observer;

    using BaseHandler::Read;
    using BaseHandler::Write;
    StartObserverMode(const GameCore::Map::IInstance&, GameCore::Map::Player::Visibility::Manager&, std::function<void(Simulation::PlayerOperations::Id)>);
    bool MakeRequest(Simulation::PlayerOperations::Id, const Simulation::PlayerOperations::Parameters&, Request*) const override;
    bool CanStart(bool, Simulation::PlayerOperations::Parameters*) const override;
    void Start() override;

public:
    // XP2 declaration 0x2b5a570
    bool Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2b5a580
    bool Read(Serialization::IStream & loadFrom);
    // XP2 declaration 0x2b5a590
    static GameCore::Player::Operations::BaseHandler * Create();
    // XP2 declaration 0x2b5a600
    void Destruct();
};

} // namespace GameCore::Player::Operations
