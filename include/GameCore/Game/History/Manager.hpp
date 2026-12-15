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
private:
    // A simulator signal can be replaced before the dispatcher shuts down.
    // Retain each endpoint until the last handle has been released.
    std::vector<std::shared_ptr<GameCore::Message::ISignal>> endpoints;
    std::vector<GameCore::Message::Handle> m_Handles;

public:
    Manager& manager;
    // Linux XP2 RVA 0x29ee6a0
    explicit IHistoricMomentDispatcher(Manager& owner) : manager(owner) {}
    // Simulator callbacks capture a snapshot of the dispatcher. Subscriptions
    // stay with the original owner even when its callback state is copied.
    IHistoricMomentDispatcher(const IHistoricMomentDispatcher& other) : IHistoricMomentDispatcher(other.manager) {}
    // Linux XP2 RVA 0x29ed790
    virtual ~IHistoricMomentDispatcher() {
        // XP2's libc++ vector destroys handles from the end (0x242f800).
        while (!m_Handles.empty()) m_Handles.pop_back();
    }
    virtual bool Initialize() = 0;
    virtual void Shutdown();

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

    template<class... Args, class Slot>
    void Listen(Simulation::Requirements::Signal<Args...>& signal, Slot slot) {
        std::shared_ptr<GameCore::Message::ISignal> endpoint;
        auto handle = signal.SubscribeHandle(std::move(slot), &endpoint);
        endpoints.push_back(std::move(endpoint));
        m_Handles.push_back(std::move(handle));
    }

    // XP2 declaration 0x29eda10
    void Destruct();
};

// Linux XP2 RVA 0x29ef690 0x29ed5b0
struct BuildingConstructedMomentDispatcher : IHistoricMomentDispatcher {
    using IHistoricMomentDispatcher::IHistoricMomentDispatcher;
    struct Pair { Simulation::History::Id district, building; };
    std::array<Pair, 4> pairs{};
    bool Initialize() override;
    void OnBuildingConstructed(const GameCore::City::Instance*, Simulation::History::Id building, Simulation::History::Id plot, bool constructed) const;
};

// Linux XP2 RVA 0x29eeed0 0x29ed570
struct ArtifactExtracted : IHistoricMomentDispatcher {
    using IHistoricMomentDispatcher::IHistoricMomentDispatcher;
    bool Initialize() override;
    virtual void OnSignal(const GameCore::Unit::Instance* unit, const GameCore::Map::IInstance::Plot* plot, Simulation::History::Id work) const;
};

// Linux XP2 RVA 0x29f4fa0 0x29ed9f0
struct WorldCongressResolutionVoteSuccessful : IHistoricMomentDispatcher {
    using IHistoricMomentDispatcher::IHistoricMomentDispatcher;
    bool Initialize() override;
    virtual void OnSignal(GameCore::Congress::Manager&, const GameCore::Congress::Resolution&) const;
};

// Linux XP2 RVA 0x29f1db0 0x29ed770
struct GovernmentEnactedMomentDispatcher : IHistoricMomentDispatcher {
    using IHistoricMomentDispatcher::IHistoricMomentDispatcher;
    std::array<Simulation::History::Hash, 4> tiers{};
    bool Initialize() override;
    void OnGovernmentEnacted(Simulation::History::Id owner, Simulation::History::Id government) const;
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
    friend std::ostream& operator<<(std::ostream&, const Manager&);
    friend std::istream& operator>>(std::istream&, Manager&);
    Simulation::VariantKeys* keys = nullptr;
    std::vector<Moment> moments{};
    Simulation::History::Id next_id = 0;
    // The host can release its signal table before destroying components.
    // Keep each direct endpoint alive until its handle has been destroyed.
    std::shared_ptr<GameCore::Game::Signals> signal_owner;
    std::vector<GameCore::Message::Handle> m_vSignalHandlers;
    std::vector<std::unique_ptr<IHistoricMomentDispatcher>> dispatchers;

public:
    // XP2 declaration 0x29dbb70
    void Destruct();
};

} // namespace GameCore::Game::History
