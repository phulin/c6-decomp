#pragma once

#include "c6/production.hpp"
#include "c6/requirements.hpp"
#include "c6/variant_keys.hpp"

#include <array>
#include <set>
#include <span>

namespace c6 { struct NotificationTarget; }
namespace c6::village { struct Plot; }
namespace c6::eras { struct GameEras; }
namespace c6::initialization { struct StartingUnit; }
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
    [[nodiscard]] std::string GetCityName() const;
    void SetID(Id);
    [[nodiscard]] Id GetID() const;
    void SetEraScore(Id);
    [[nodiscard]] Id GetTurn() const;
    [[nodiscard]] Id GetGameEra() const;
    void SetHasEverBeenCommemorated(bool);
};

struct Definition {
    std::optional<Id> era_score{}, repeat_turn_cooldown{};
    Id minimum = -1, maximum = -1; // Era collection indices
    Hash obsolete = UINT32_MAX; // Era type hash, compared with the starting era
};

struct Manager;
struct Dispatcher {
    Manager& manager;
    void HandleMoment(Moment&) const;
    [[nodiscard]] bool HasMoment(Hash, Id player) const;
    [[nodiscard]] bool HasMomentWithData(Hash, Hash key, Id value, Id player) const;
    [[nodiscard]] bool HasMomentWithActionPlot(Hash, PlotCoord, Id player) const;
};

struct BuildingConstructedMomentDispatcher : Dispatcher {
    struct Pair { Id district, building; };
    std::array<Pair, 4> pairs{};
    bool Initialize();
    void OnBuildingConstructed(const found_city::Record*, Id building, Id plot, bool constructed) const;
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
};

// All views refer to the same game. Keep the manager and these worlds stable
// for the lifetime of the signal subscriptions.
struct Manager {
    eras::GameEras& eras;
    const teleport_operations::World& cities;
    const requirements::RelationQueries& diplomacy;
    std::map<Hash, Definition> definitions{};
    bool world_builder_generating = false;
    std::span<const Hash> government_tier_hashes{}; // In tier collection order.
    std::array<BuildingTraits, 64> traits{};
    std::function<bool(std::span<const BuildingDefinition>, Id, Id)> same_or_replacement{};
    std::function<const found_city::Record*(Id)> capital{};
    std::function<void(Hash event, Id id, Hash type)> report{};

    Manager(eras::GameEras&, const teleport_operations::World&, const requirements::RelationQueries&);
    Manager(const Manager&) = delete;
    Manager& operator=(const Manager&) = delete;
    ~Manager();
    void Initialize(VariantKeys&);
    void Uninitialize();
    void SubscribeToSignals();
    void UnsubscribeFromSignals();
    void Reset();
    [[nodiscard]] const std::vector<Moment>& GetMomentList() const;
    [[nodiscard]] const Moment* GetMomentByID(Id) const;
    [[nodiscard]] Moment* EditMomentByID(Id);
    [[nodiscard]] Id GetEraScore(Hash type, Id player) const;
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
    friend struct EraDispatchers;
    friend struct BuildingConstructedMomentDispatcher;
    void clear_handles();
    std::vector<Moment> moments{};
    Id next_id = 0;
    std::vector<requirements::Unsubscribe> listeners{}, dispatcher_listeners{};
};

} // namespace c6::history
