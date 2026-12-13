#pragma once

#include "c6/game_components.hpp"
#include "c6/production.hpp"
#include "c6/requirements.hpp"
#include "c6/variant_keys.hpp"

#include <array>
#include <set>
#include <span>

namespace c6 { struct NotificationTarget; }
namespace c6::village { struct Plot; }
namespace c6::emergency { struct Manager; }
namespace c6::congress { struct Manager; struct Resolution; }
namespace c6::eras { struct GameEras; }
namespace c6::initialization { struct Initializer; struct StartingUnit; }
namespace c6::map_turn { struct RiverDataModel; struct VolcanoManager; }
namespace c6::requirements { struct RelationQueries; }
namespace c6::teleport_operations { struct World; }

namespace c6::history {

using Hash = std::uint32_t;
using Id = std::int32_t;
inline constexpr Hash capability = 0xdf1fe6a1, subscription_capability = 0xf10572be;
inline constexpr Hash other_player = 0xa6fe45c4, player_era = 0x4de4292b,
                      city_state = 0xd49dbf8f, building_type = 0x66241e7b;

struct Moment {
    Hash type = UINT32_MAX;
    Id actor = -1;
    PlotCoord location = PlotCoord::Default();
    Id turn = -1, era = -1, id = -1, era_score = 0;
    bool commemorated = false;
    std::vector<std::pair<Hash, Id>> extra{};
    std::string city_name{}, other_city_name{}, unit_citizen_name{};

    Moment();
    Moment(Hash, Id, PlotCoord);
    // Linux XP2 RVA 0x29610b0
    Moment(const Moment&) = default;
    // Linux XP2 RVA 0x29dcc40
    Moment(Moment&&) noexcept = default;
    // Linux XP2 RVA 0x29ddf40
    Moment& operator=(const Moment&) = default;
    // Linux XP2 RVA 0x29dce40
    Moment& operator=(Moment&&) noexcept = default;
    // Linux XP2 RVA 0x2961280
    ~Moment() = default;

    // Import ordered pairs verbatim, including duplicate keys from supplied records.
    Moment(Hash type, Id actor, PlotCoord location, std::vector<std::pair<Hash, Id>> data)
        : Moment(type, actor, location) { extra = std::move(data); }
    [[nodiscard]] Hash GetType() const;
    [[nodiscard]] Id GetActingPlayerID() const;
    [[nodiscard]] PlotCoord GetActionPlot() const;
    [[nodiscard]] Id GetExtraData(Hash key) const;
    void SetExtraData(Hash key, Id value);
    void SetGameData(const eras::GameEras*);
    void SetCityName(const std::string&);
    void SetOtherCityName(const std::string&);
    void SetUnitCitizenName(const std::string&);
    [[nodiscard]] std::string GetCityName() const;
    void SetID(Id);
    [[nodiscard]] Id GetID() const;
    void SetEraScore(Id);
    [[nodiscard]] Id GetTurn() const;
    [[nodiscard]] Id GetGameEra() const;
    void SetHasEverBeenCommemorated(bool);

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Game::History::Moment
public:
    // XP2 declaration 0x29dfba0
    AutoVariableString toString() const;
    // No separate body
    int GetEraScore() const;
    // No separate body
    bool HasEverBeenCommemorated() const;
    // No separate body
    GameCore::LocalizationString GetOtherCityName() const;
    // No separate body
    GameCore::Unit::Experience::NameString GetUnitCitizenName() const;
    // XP2 declaration 0x29dfe70
    Localization::String GenerateInstanceDescription() const;
#endif // XP2 scaffold
};

struct Definition {
    std::optional<Id> era_score{}, repeat_turn_cooldown{};
    Id minimum = -1, maximum = -1; // Era collection indices
    Hash obsolete = UINT32_MAX; // Era type hash, compared with the starting era
};

struct PlayerMoments {
    Id era, player;
    [[nodiscard]] bool operator()(const Moment&) const;
};
struct RivalMoments {
    Id era;
    const initialization::Player* player;
    const requirements::RelationQueries& diplomacy;
    [[nodiscard]] bool operator()(const Moment&) const;
};
struct GlobalMoments {
    Id era;
    [[nodiscard]] bool operator()(const Moment&) const;
};

struct Manager;
struct Dispatcher {
    Manager& manager;
    void HandleMoment(Moment&) const;
    [[nodiscard]] bool HasMoment(Hash, Id player) const;
    [[nodiscard]] bool HasMomentWithData(Hash, Hash key, Id value, Id player) const;
    [[nodiscard]] bool HasMomentWithActionPlot(Hash, PlotCoord, Id player) const;

#if 0 // XP2 scaffold
// GameCore::Game::History::IHistoricMomentDispatcher
public:
    // XP2 declaration 0x29ee6a0
    Dispatcher();
    // XP2 declaration 0x29ed790
    // XP2 declaration 0x29eda10
    virtual ~Dispatcher();  // virtual slot 0
    // No separate body
    virtual bool Initialize() = 0;  // virtual slot 2
    // XP2 declaration 0x29ed4f0
    virtual void Shutdown();  // virtual slot 3
protected:
    // XP2 declaration 0x29eb750
    void Listen<GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes)> >(GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes)> slot);
    // XP2 declaration 0x29eb890
    void Listen<GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, GameCore::ResourceTypes)> >(GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::PlayerTypes, GameCore::ResourceTypes)> slot);
    // XP2 declaration 0x29eb980
    void Listen<GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes)> >(GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes)> slot);
    // XP2 declaration 0x29ebac0
    void Listen<GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)> >(GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)> slot);
    // XP2 declaration 0x29ebbe0
    void Listen<GameCore::Message::Signal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::City::Instance *, bool)> >(GameCore::Message::Signal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::City::Instance *, bool)> slot);
    // XP2 declaration 0x29ebd00
    void Listen<GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes)> >(GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes)> slot);
    // XP2 declaration 0x29ebe40
    void Listen<GameCore::Message::Signal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::City::Instance *, int)> >(GameCore::Message::Signal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::City::Instance *, int)> slot);
    // XP2 declaration 0x29ebf30
    void Listen<GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::City::Instance *, GameCore::ResourceTypes)> >(GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::City::Instance *, GameCore::ResourceTypes)> slot);
    // XP2 declaration 0x29ec020
    void Listen<GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes)> >(GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes)> slot);
    // XP2 declaration 0x29ec110
    void Listen<GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::Player::Instance *, GameCore::CivicTypes)> >(GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::Player::Instance *, GameCore::CivicTypes)> slot);
    // XP2 declaration 0x29ec200
    void Listen<GameCore::Message::Signal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)> >(GameCore::Message::Signal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)> slot);
    // XP2 declaration 0x29ec300
    void Listen<GameCore::Message::Signal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, int, bool)> >(GameCore::Message::Signal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::PlayerTypes, int, bool)> slot);
    // XP2 declaration 0x29ec3f0
    void Listen<GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, const GameCore::City::Instance *)> >(GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::PlayerTypes, const GameCore::City::Instance *)> slot);
    // XP2 declaration 0x29ec4f0
    void Listen<GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)> >(GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)> slot);
    // XP2 declaration 0x29ec5e0
    void Listen<GameCore::Message::Signal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)> >(GameCore::Message::Signal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)> slot);
    // XP2 declaration 0x29ec6e0
    void Listen<GameCore::Message::Signal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes)> >(GameCore::Message::Signal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes)> slot);
    // XP2 declaration 0x29ec7d0
    void Listen<GameCore::Message::Signal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::Governor::Instance *)> >(GameCore::Message::Signal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::Governor::Instance *)> slot);
    // XP2 declaration 0x29ec8f0
    void Listen<GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)> >(GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)> slot);
    // XP2 declaration 0x29ec9e0
    void Listen<GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord)> >(GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord)> slot);
    // XP2 declaration 0x29ecb00
    void Listen<GameCore::Message::Signal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::RandomEventTypes)> >(GameCore::Message::Signal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::RandomEventTypes)> slot);
    // XP2 declaration 0x29ecc50
    void Listen<GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)> >(GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)> slot);
    // XP2 declaration 0x29ecd50
    void Listen<GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::Player::Instance *, GameCore::TechTypes)> >(GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::Player::Instance *, GameCore::TechTypes)> slot);
    // XP2 declaration 0x29ece40
    void Listen<GameCore::Message::Signal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool)> >(GameCore::Message::Signal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool)> slot);
    // XP2 declaration 0x29ecf40
    void Listen<GameCore::Message::Signal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::Unit::Instance *)> >(GameCore::Message::Signal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::Unit::Instance *)> slot);
    // XP2 declaration 0x29ed080
    void Listen<GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::City::Instance *)> >(GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::City::Instance *)> slot);
    // XP2 declaration 0x29ed1c0
    void Listen<GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes)> >(GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes)> slot);
    // XP2 declaration 0x29ed300
    void Listen<GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes)> >(GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes)> slot);
    // XP2 declaration 0x29ed3f0
    void Listen<GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &)> >(GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &)> slot);
#endif // XP2 scaffold
};

struct BuildingConstructedMomentDispatcher : Dispatcher {
    struct Pair { Id district, building; };
    std::array<Pair, 4> pairs{};
    bool Initialize();
    void OnBuildingConstructed(const found_city::Record*, Id building, Id plot, bool constructed) const;

#if 0 // XP2 scaffold
// GameCore::Game::History::BuildingConstructedMomentDispatcher
public:
    // XP2 declaration 0x29ef690
    BuildingConstructedMomentDispatcher();
    // XP2 declaration 0x29ed5b0
    virtual ~BuildingConstructedMomentDispatcher();  // virtual slot 0
#endif // XP2 scaffold
};

struct ArtifactExtracted : Dispatcher {
    bool Initialize();
    void OnSignal(const initialization::StartingUnit* unit, const Map::Plot* plot, Id work) const;

#if 0 // XP2 scaffold
// GameCore::Game::History::ArtifactExtracted
public:
    // XP2 declaration 0x29eeed0
    ArtifactExtracted();
    // XP2 declaration 0x29ed570
    virtual ~ArtifactExtracted();  // virtual slot 0
#endif // XP2 scaffold
};

struct CongressDispatchers : Dispatcher {
    bool InitializeVictoryPoints();
    bool InitializeEmergencies();
    bool InitializeBids();
    bool InitializeVotes();
    void OnVictoryPoints(Id owner, Id delta, bool resolution) const;
    void OnEmergencyEnded(Id target, Id type, Id start) const;
    void OnSuccessfulBid(congress::Manager&, const congress::Resolution&, Id owner) const;
    void OnSuccessfulVote(congress::Manager&, const congress::Resolution&) const;

#if 0 // XP2 scaffold
// GameCore::Game::History::DiplomaticVPChanged
public:
    // XP2 declaration 0x29f11a0
    CongressDispatchers();
    // XP2 declaration 0x29ed6d0
    virtual ~CongressDispatchers();  // virtual slot 0
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::EmergencyEndedMomentDispatcher
public:
    // XP2 declaration 0x29f18d0
    CongressDispatchers();
    // XP2 declaration 0x29ed730
    virtual ~CongressDispatchers();  // virtual slot 0
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::WorldCongressResolutionBidSuccessful
public:
    // XP2 declaration 0x29f4d30
    CongressDispatchers();
    // XP2 declaration 0x29ed9d0
    virtual ~CongressDispatchers();  // virtual slot 0
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::WorldCongressResolutionVoteSuccessful
public:
    // XP2 declaration 0x29f4fa0
    CongressDispatchers();
    // XP2 declaration 0x29ed9f0
    virtual ~CongressDispatchers();  // virtual slot 0
#endif // XP2 scaffold
};

struct EraDispatchers : Dispatcher {
    std::array<Hash, 4> tiers{};
    bool InitializeCivics();
    bool InitializeTechnologies();
    bool InitializeEraChanges();
    bool InitializeGovernment();
    void OnCivicCompleted(Id owner, Id civic) const;
    void OnTechCompleted(Id owner, Id tech) const;
    void OnGameEraChanged(Id old, Id era) const;
    void OnGovernmentEnacted(Id owner, Id government) const;

#if 0 // XP2 scaffold
// GameCore::Game::History::CivicCompletedMomentDispatcher
public:
    // XP2 declaration 0x29f0a20
    EraDispatchers();
    // XP2 declaration 0x29ed670
    virtual ~EraDispatchers();  // virtual slot 0
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::GameEraChangedMomentDispatcher
public:
    // XP2 declaration 0x29f1b40
    EraDispatchers();
    // XP2 declaration 0x29ed750
    virtual ~EraDispatchers();  // virtual slot 0
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::GovernmentEnactedMomentDispatcher
public:
    // XP2 declaration 0x29f1db0
    EraDispatchers();
    // XP2 declaration 0x29ed770
    virtual ~EraDispatchers();  // virtual slot 0
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::TechCompletedMomentDispatcher
public:
    // XP2 declaration 0x29f3780
    EraDispatchers();
    // XP2 declaration 0x29ed8f0
    virtual ~EraDispatchers();  // virtual slot 0
#endif // XP2 scaffold
};

// All views refer to the same game. Keep the manager and these worlds stable
// for the lifetime of the signal subscriptions.
struct Manager final : components::Component {
    static const Manager* Get(const components::Game&);
    static Manager* Edit(components::Game&);
    static void RegisterComponent(components::Game&, const char*, components::Factory);
    static std::unique_ptr<Manager> CreateComponent(eras::GameEras&, const teleport_operations::World&,
                                                   const requirements::RelationQueries&, VariantKeys&);
    std::uint64_t archive_id;
    eras::GameEras& eras;
    const teleport_operations::World& cities;
    const requirements::RelationQueries& diplomacy;
    std::map<Hash, Definition> definitions{};
    bool world_builder_generating = false;
    emergency::Manager* emergencies = nullptr;
    std::span<const Hash> government_tier_hashes{}; // In tier collection order.
    const map_turn::RiverDataModel* rivers = nullptr;
    const map_turn::VolcanoManager* volcanoes = nullptr;
    std::array<BuildingTraits, 64> traits{};
    std::function<bool(std::span<const BuildingDefinition>, Id, Id)> same_or_replacement{};
    std::function<const found_city::Record*(Id)> capital{};
    std::function<void(Hash event, Id id, Hash type)> report{};

    Manager(eras::GameEras&, const teleport_operations::World&, const requirements::RelationQueries&);
    Manager(const Manager&) = delete;
    Manager& operator=(const Manager&) = delete;
    ~Manager() override;
    [[nodiscard]] const initialization::Initializer* GetParent() const;
    [[nodiscard]] initialization::Initializer* EditParent();
    void Initialize() override;
    void Initialize(VariantKeys&);
    void Uninitialize() override;
    void SubscribeToSignals();
    void UnsubscribeFromSignals();
    void Reset();
    [[nodiscard]] const std::vector<Moment>& GetMomentList() const;
    [[nodiscard]] const Moment* GetMomentByID(Id) const;
    [[nodiscard]] Moment* EditMomentByID(Id);
    [[nodiscard]] Id GetEraScore(Hash type, Id player) const;
    void FindTopMoments(Id limit, std::vector<Moment>&, const std::function<bool(const Moment&)>&) const;
    void FindPlayerTopMoments(Id era, Id player, Id limit, std::vector<Moment>&) const;
    void FindRivalTopMoments(Id era, Id player, Id limit, std::vector<Moment>&) const;
    void FindGlobalTopMoments(Id era, Id limit, std::vector<Moment>&) const;
    void HandleMoment(Moment&);

    // Resolved subtype indices with ShowMoment disabled on their parent hut.
    std::set<Id> hidden_hut_subtypes{};
    requirements::Unsubscribe SubscribeFindNewContinent();
    void OnFindNewContinent(Id player, Id continent);
    requirements::Unsubscribe SubscribeFindWonder();
    void OnFindWonder(Id player, Id feature, PlotCoord);
    requirements::Unsubscribe SubscribePantheonFounded();
    void OnPantheonFounded(Id player, Id belief);
    requirements::Unsubscribe SubscribePlayerGaveInfluenceToken();
    requirements::Unsubscribe SubscribeUnitTriggerGoodyHut();
    void OnUnitTriggerGoodyHut(const initialization::StartingUnit* unit, Id subtype);
    requirements::Unsubscribe SubscribePlotTriggerGoodyHut();
    void OnPlotTriggerGoodyHut(const village::Plot* plot, Id subtype);
    requirements::Unsubscribe SubscribeWarDeclared();
    void OnWarDeclared(Id owner, Id target, Hash type, bool);
    requirements::Unsubscribe SubscribeWorldCircumnavigated();
    void OnWorldCircumnavigated(Id player, PlotCoord location);
    requirements::Unsubscribe SubscribePlayersMet();
    requirements::Unsubscribe SubscribeImprovementDestroyedByUnit();
    requirements::Unsubscribe SubscribePlayerLevyMilitary();
    void OnPlayersMet(Id first, Id second);
    void VisitCampNeighbor(const Map::Plot*, Id owner, NotificationTarget& result) const;
    void OnImprovementDestroyedByUnit(Id type, const initialization::StartingUnit*);
    void VisitLevyNeighbor(const Map::Plot*, Id owner, Id& result) const;
    void OnPlayerLevyMilitary(Id owner, Id target);

private:
    friend struct ArtifactExtracted;
    friend struct CongressDispatchers;
    friend struct ReligionDispatchers;
    friend struct UnitDispatchers;
    friend struct EraDispatchers;
    friend struct BuildingConstructedMomentDispatcher;
    friend std::ostream& operator<<(std::ostream&, const Manager&);
    friend std::istream& operator>>(std::istream&, Manager&);
    VariantKeys* keys = nullptr;
    friend struct CityBuiltMomentDispatcher;
    friend struct CityPopulationChangedMomentDispatcher;
    friend struct CityTransferredMomentDispatcher;
    friend struct CombatOccurredMomentDispatcher;
    friend struct DisloyalCityKeptMomentDispatcher;
    friend struct ResourceMonopolyGained;
    friend struct NationalParkCreatedDispatcher;
    friend struct ProjectCompletedMomentDispatcher;
    friend struct DistrictConstructedMomentDispatcher;
    friend struct ImprovementConstructedMomentDispatcher;
    friend struct CoastalFloodMitigated;
    friend struct RiverFloodMitigated;
    friend struct RandomEventSeaLevelDispatcher;
    friend struct CityPowerGeneratedFromResource;
    friend struct TradingPostChangedDispatcher;
    friend struct RouteChangedDispatched;
    void clear_handles();
    std::vector<Moment> moments{};
    Id next_id = 0;
    std::vector<requirements::Unsubscribe> listeners{}, dispatcher_listeners{};

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Game::History::Manager
public:
    // XP2 declaration 0x29dbb70
    virtual ~Manager();  // virtual slot 0
    // No separate body
    Manager(const GameCore::Game::History::Manager &);
    // No separate body
    GameCore::Game::History::Manager & operator=(const GameCore::Game::History::Manager &);
#endif // XP2 scaffold
};

} // namespace c6::history
