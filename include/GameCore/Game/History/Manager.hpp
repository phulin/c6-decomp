#pragma once

#include "GameCore/Message/Signal.hpp"
#include "Localization/String.hpp"

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"
#include "GameCore/Game/Components.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"
#include "Data/VariantKeys.hpp"

#include <array>
#include <functional>
#include <memory>
#include <set>
#include <span>
#include <utility>
#include <vector>

namespace GameCore::Player { struct ComponentID; }
namespace Simulation::Village { struct Plot; }
namespace GameCore::Emergency { struct Manager; }

namespace GameCore::Congress {

struct Manager;

struct Resolution;

} // namespace GameCore::Congress

namespace GameCore::Game { struct Eras; struct Signals; }
namespace Simulation::Initialization { struct Initializer; }
namespace GameCore::Unit { struct Instance; }
namespace GameCore::Map::River { struct RiverDataModel; }
namespace Simulation::MapTurn { struct VolcanoManager; }
namespace Simulation::Requirements { struct RelationQueries; }
namespace Simulation::TeleportOperations { struct World; }

namespace Simulation::History {

using Hash = std::uint32_t;
using Id = std::int32_t;
inline constexpr Hash capability = 0xdf1fe6a1, subscription_capability = 0xf10572be;
inline constexpr Hash other_player = 0xa6fe45c4, player_era = 0x4de4292b,
                      city_state = 0xd49dbf8f, building_type = 0x66241e7b;

}

namespace GameCore::Game::History {

struct Moment {
    Simulation::History::Hash type = UINT32_MAX;
    Simulation::History::Id actor = -1;
    Simulation::PlotCoord location = Simulation::PlotCoord::Default();
    Simulation::History::Id turn = -1, era = -1, id = -1, era_score = 0;
    bool commemorated = false;
    std::vector<std::pair<Simulation::History::Hash, Simulation::History::Id>> extra{};
    std::string city_name{}, other_city_name{}, unit_citizen_name{};

    Moment();
    Moment(Simulation::History::Hash, Simulation::History::Id, Simulation::PlotCoord);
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
    Moment(Simulation::History::Hash type, Simulation::History::Id actor, Simulation::PlotCoord location, std::vector<std::pair<Simulation::History::Hash, Simulation::History::Id>> data)
        : Moment(type, actor, location) { extra = std::move(data); }
    [[nodiscard]] Simulation::History::Hash GetType() const;
    [[nodiscard]] Simulation::History::Id GetActingPlayerID() const;
    [[nodiscard]] Simulation::PlotCoord GetActionPlot() const;
    [[nodiscard]] Simulation::History::Id GetExtraData(Simulation::History::Hash key) const;
    void SetExtraData(Simulation::History::Hash key, Simulation::History::Id value);
    void SetGameData(const GameCore::Game::Eras*);
    void SetCityName(const std::string&);
    void SetOtherCityName(const std::string&);
    void SetUnitCitizenName(const std::string&);
    [[nodiscard]] std::string GetCityName() const;
    void SetID(Simulation::History::Id);
    [[nodiscard]] Simulation::History::Id GetID() const;
    void SetEraScore(Simulation::History::Id);
    [[nodiscard]] Simulation::History::Id GetTurn() const;
    [[nodiscard]] Simulation::History::Id GetGameEra() const;
    void SetHasEverBeenCommemorated(bool);

public:
    // XP2 declaration 0x29dfba0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x29dfe70
    // DWARF: Localization::String GenerateInstanceDescription() const;
    Localization::String GenerateInstanceDescription() const;
};

} // namespace GameCore::Game::History

namespace Simulation::History {

struct Definition {
    std::optional<Id> era_score{}, repeat_turn_cooldown{};
    Id minimum = -1, maximum = -1; // Era collection indices
    Hash obsolete = UINT32_MAX; // Era type hash, compared with the starting era
};

struct PlayerMoments {
    Id era, player;
    [[nodiscard]] bool operator()(const GameCore::Game::History::Moment&) const;
};
struct RivalMoments {
    Id era;
    const GameCore::Player::Instance* player;
    const Requirements::RelationQueries& diplomacy;
    [[nodiscard]] bool operator()(const GameCore::Game::History::Moment&) const;
};
struct GlobalMoments {
    Id era;
    [[nodiscard]] bool operator()(const GameCore::Game::History::Moment&) const;
};

}

namespace GameCore::Game::History {

struct Manager;

struct IHistoricMomentDispatcher {
    Manager& manager;

private:
    std::vector<GameCore::Message::Handle> m_Handles;

public:
    // Linux XP2 RVA 0x29ee6a0
    IHistoricMomentDispatcher(Manager& owner) : manager(owner) {}
    // Simulator callbacks capture a snapshot of the dispatcher. Subscriptions
    // stay with the original owner even when its callback state is copied.
    IHistoricMomentDispatcher(const IHistoricMomentDispatcher& other) : IHistoricMomentDispatcher(other.manager) {}
    // Linux XP2 RVA 0x29ed790
    ~IHistoricMomentDispatcher() = default;

    void HandleMoment(Moment&) const;
    [[nodiscard]] bool HasMoment(Simulation::History::Hash, Simulation::History::Id player) const;
    [[nodiscard]] bool HasMomentWithData(Simulation::History::Hash, Simulation::History::Hash key, Simulation::History::Id value, Simulation::History::Id player) const;
    [[nodiscard]] bool HasMomentWithActionPlot(Simulation::History::Hash, Simulation::PlotCoord, Simulation::History::Id player) const;

    // Exact function slots, const-adapted slots and closures, respectively.
    // Linux XP2 RVA 0x29eb750 0x29eb890 0x29ebac0 0x29ebe40 0x29ebf30
    // Linux XP2 RVA 0x29ec020 0x29ec110 0x29ec200 0x29ec300 0x29ec3f0
    // Linux XP2 RVA 0x29ec4f0 0x29ec5e0 0x29ec6e0 0x29ec7d0 0x29ec8f0
    // Linux XP2 RVA 0x29ec9e0 0x29ecb00 0x29ecc50 0x29ecd50 0x29ece40
    // Linux XP2 RVA 0x29ecf40 0x29ed300 0x29ed3f0
    // Linux XP2 RVA 0x29eb980 0x29ebbe0 0x29ebd00 0x29ed080 0x29ed1c0
    // Linux XP2 RVA 0x29e3e20 0x29e5680 0x29e5ad0 0x29e6040 0x29e66a0
    // Linux XP2 RVA 0x29e6ac0 0x29e6f50 0x29e76a0
    template<class Signature, class Slot>
    void Listen(GameCore::Message::Signal<Signature>& signal, Slot slot) {
        auto handle = signal.Subscribe(slot);
        m_Handles.emplace_back(std::move(handle));
    }

    void Shutdown();
    // XP2 declaration 0x29eda10
    void Destruct();
};

struct BuildingConstructedMomentDispatcher : IHistoricMomentDispatcher {
    struct Pair { Simulation::History::Id district, building; };
    std::array<Pair, 4> pairs{};
    bool Initialize();
    void OnBuildingConstructed(const GameCore::City::Instance*, Simulation::History::Id building, Simulation::History::Id plot, bool constructed) const;

public:
    // XP2 declaration 0x29ed5b0
    void Destruct();
    // XP2 declaration 0x29ef690
    static void Construct();
};

struct ArtifactExtracted : IHistoricMomentDispatcher {
    bool Initialize();
    void OnSignal(const GameCore::Unit::Instance* unit, const GameCore::Map::IInstance::Plot* plot, Simulation::History::Id work) const;

public:
    // XP2 declaration 0x29ed570
    void Destruct();
    // XP2 declaration 0x29eeed0
    static void Construct();
};

struct WorldCongressResolutionVoteSuccessful : IHistoricMomentDispatcher {
    bool InitializeVictoryPoints();
    bool InitializeEmergencies();
    bool InitializeBids();
    bool InitializeVotes();
    void OnVictoryPoints(Simulation::History::Id owner, Simulation::History::Id delta, bool resolution) const;
    void OnEmergencyEnded(Simulation::History::Id target, Simulation::History::Id type, Simulation::History::Id start) const;
    void OnSuccessfulBid(GameCore::Congress::Manager&, const GameCore::Congress::Resolution&, Simulation::History::Id owner) const;
    void OnSuccessfulVote(GameCore::Congress::Manager&, const GameCore::Congress::Resolution&) const;

public:
    // XP2 declaration 0x29ed9f0
    void Destruct();
    // XP2 declaration 0x29f4fa0
    static void Construct();
};

struct GovernmentEnactedMomentDispatcher : IHistoricMomentDispatcher {
    std::array<Simulation::History::Hash, 4> tiers{};
    bool InitializeCivics();
    bool InitializeTechnologies();
    bool InitializeEraChanges();
    bool InitializeGovernment();
    void OnCivicCompleted(Simulation::History::Id owner, Simulation::History::Id civic) const;
    void OnTechCompleted(Simulation::History::Id owner, Simulation::History::Id tech) const;
    void OnGameEraChanged(Simulation::History::Id old, Simulation::History::Id era) const;
    void OnGovernmentEnacted(Simulation::History::Id owner, Simulation::History::Id government) const;

public:
    // XP2 declaration 0x29ed770
    void Destruct();
    // XP2 declaration 0x29f1db0
    static void Construct();
};

// All views refer to the same game. Keep the manager and these worlds stable
// for the lifetime of the signal subscriptions.
struct Manager final : Simulation::Components::Component {
    static const Manager* Get(const Simulation::Components::Game&);
    static Manager* Edit(Simulation::Components::Game&);
    static void RegisterComponent(Simulation::Components::Game&, const char*, Simulation::Components::Factory);
    static std::unique_ptr<Manager> CreateComponent(GameCore::Game::Eras&, const Simulation::TeleportOperations::World&,
                                                   const Simulation::Requirements::RelationQueries&, Simulation::VariantKeys&);
    std::uint64_t archive_id;
    GameCore::Game::Eras& eras;
    const Simulation::TeleportOperations::World& cities;
    const Simulation::Requirements::RelationQueries& diplomacy;
    std::map<Simulation::History::Hash, Simulation::History::Definition> definitions{};
    bool world_builder_generating = false;
    GameCore::Emergency::Manager* emergencies = nullptr;
    std::span<const Simulation::History::Hash> government_tier_hashes{}; // In tier collection order.
    const GameCore::Map::River::RiverDataModel* rivers = nullptr;
    const Simulation::MapTurn::VolcanoManager* volcanoes = nullptr;
    std::array<Simulation::BuildingTraits, 64> traits{};
    std::function<bool(std::span<const Simulation::BuildingDefinition>, Simulation::History::Id, Simulation::History::Id)> same_or_replacement{};
    std::function<const GameCore::City::Instance*(Simulation::History::Id)> capital{};
    std::function<void(Simulation::History::Hash event, Simulation::History::Id id, Simulation::History::Hash type)> report{};

    Manager(GameCore::Game::Eras&, const Simulation::TeleportOperations::World&, const Simulation::Requirements::RelationQueries&);
    Manager(const Manager&) = delete;
    Manager& operator=(const Manager&) = delete;
    ~Manager() override;
    [[nodiscard]] const Simulation::Initialization::Initializer* GetParent() const;
    [[nodiscard]] Simulation::Initialization::Initializer* EditParent();
    void Initialize() override;
    void Initialize(Simulation::VariantKeys&);
    void Uninitialize() override;
    void SubscribeToSignals();
    void UnsubscribeFromSignals();
    void Reset();
    [[nodiscard]] const std::vector<Moment>& GetMomentList() const;
    [[nodiscard]] const Moment* GetMomentByID(Simulation::History::Id) const;
    [[nodiscard]] Moment* EditMomentByID(Simulation::History::Id);
    [[nodiscard]] Simulation::History::Id GetEraScore(Simulation::History::Hash type, Simulation::History::Id player) const;
    void FindTopMoments(Simulation::History::Id limit, std::vector<Moment>&, const std::function<bool(const Moment&)>&) const;
    void FindPlayerTopMoments(Simulation::History::Id era, Simulation::History::Id player, Simulation::History::Id limit, std::vector<Moment>&) const;
    void FindRivalTopMoments(Simulation::History::Id era, Simulation::History::Id player, Simulation::History::Id limit, std::vector<Moment>&) const;
    void FindGlobalTopMoments(Simulation::History::Id era, Simulation::History::Id limit, std::vector<Moment>&) const;
    void HandleMoment(Moment&);

    // Resolved subtype indices with ShowMoment disabled on their parent hut.
    std::set<Simulation::History::Id> hidden_hut_subtypes{};
    [[nodiscard]] GameCore::Message::Handle SubscribeFindNewContinent();
    void OnFindNewContinent(Simulation::History::Id player, Simulation::History::Id continent);
    [[nodiscard]] GameCore::Message::Handle SubscribeFindWonder();
    void OnFindWonder(Simulation::History::Id player, Simulation::History::Id feature, Simulation::PlotCoord);
    [[nodiscard]] GameCore::Message::Handle SubscribePantheonFounded();
    void OnPantheonFounded(Simulation::History::Id player, Simulation::History::Id belief);
    [[nodiscard]] GameCore::Message::Handle SubscribePlayerGaveInfluenceToken();
    [[nodiscard]] GameCore::Message::Handle SubscribeUnitTriggerGoodyHut();
    void OnUnitTriggerGoodyHut(const GameCore::Unit::Instance* unit, Simulation::History::Id subtype);
    [[nodiscard]] GameCore::Message::Handle SubscribePlotTriggerGoodyHut();
    void OnPlotTriggerGoodyHut(const Simulation::Village::Plot* plot, Simulation::History::Id subtype);
    [[nodiscard]] GameCore::Message::Handle SubscribeWarDeclared();
    void OnWarDeclared(Simulation::History::Id owner, Simulation::History::Id target, Simulation::History::Hash type, bool);
    [[nodiscard]] GameCore::Message::Handle SubscribeWorldCircumnavigated();
    void OnWorldCircumnavigated(Simulation::History::Id player, Simulation::PlotCoord location);
    [[nodiscard]] GameCore::Message::Handle SubscribePlayersMet();
    [[nodiscard]] GameCore::Message::Handle SubscribeImprovementDestroyedByUnit();
    [[nodiscard]] GameCore::Message::Handle SubscribePlayerLevyMilitary();
    void OnPlayersMet(Simulation::History::Id first, Simulation::History::Id second);
    void VisitCampNeighbor(const GameCore::Map::IInstance::Plot*, Simulation::History::Id owner, GameCore::Player::ComponentID& result) const;
    void OnImprovementDestroyedByUnit(Simulation::History::Id type, const GameCore::Unit::Instance*);
    void VisitLevyNeighbor(const GameCore::Map::IInstance::Plot*, Simulation::History::Id owner, Simulation::History::Id& result) const;
    void OnPlayerLevyMilitary(Simulation::History::Id owner, Simulation::History::Id target);

private:
    friend struct ArtifactExtracted;
    friend struct WorldCongressResolutionVoteSuccessful;
    friend struct BeliefAddedToReligionMomentDispatcher;
    friend struct UnitCorpsFormedMomentDispatcher;
    friend struct GovernmentEnactedMomentDispatcher;
    friend struct BuildingConstructedMomentDispatcher;
    friend std::ostream& operator<<(std::ostream&, const Manager&);
    friend std::istream& operator>>(std::istream&, Manager&);
    Simulation::VariantKeys* keys = nullptr;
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
    std::vector<Moment> moments{};
    Simulation::History::Id next_id = 0;
    // The host can release its signal table before destroying components.
    // Keep each direct endpoint alive until its handle has been destroyed.
    std::shared_ptr<GameCore::Game::Signals> signal_owner;
    std::vector<GameCore::Message::Handle> m_vSignalHandlers;
    std::vector<Simulation::Requirements::Unsubscribe> dispatcher_listeners;

public:
    // XP2 declaration 0x29dbb70
    void Destruct();
};

} // namespace GameCore::Game::History
