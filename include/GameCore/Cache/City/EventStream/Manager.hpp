#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Cache/System/EventStream/IComponentManager.hpp"

#include <span>

namespace Simulation { struct BorderExpansion; struct PowerRules; }
namespace Simulation::CityTransfer { struct World; }
namespace Simulation::Deals { struct Treaties; }
namespace GameCore::Player { struct Diplomacy; }
namespace GameCore::Trade { struct Manager; }

namespace GameCore::Cache::City::EventStream {

// Borrow the simulation and playback owners used by XP2's static delegates.
struct Owners {
    GameCore::Map::Instance& live;
    Map::Instance& map;
    std::span<Player::Instance* const> players;
    std::span<const PlayerTypes> alive;
    const PlayerTypes& localPlayer;
    const Simulation::PowerRules& power;
    const Simulation::BorderExpansion& border;
    const Simulation::CityTransfer::World& transfers;
    GameCore::Trade::Manager& trade;
    int populationPerDistrict;
    std::span<const GameCore::Player::Diplomacy> diplomacy{};
    const Simulation::Deals::Treaties* treaties = nullptr;
};

const Owners& GetOwners();
const GameCore::City::Instance* liveCity(const GameCore::Player::ComponentID& id);

extern KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 21504> ms_aEventInstances;

// Linux XP2 RVA 0x2717850 (implicit default constructor)
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // DWARF: static void Initialize();
    static void Initialize(const Owners& owners);
protected:
    static void RegisterEvents();
public:
    static void Uninitialize();
protected:
    static void UnregisterEvents();
public:
    const char* GetName() const override;
    void GetStatus(System::EventStream::EntryStatusList& list) const override;
    static unsigned Add(Command command, const GameCore::City::Instance* city, bool childObjects);
    static void Process(unsigned int uiID);
    static void Destroy(unsigned int uiID);
    static void Clear();
protected:
    static void OnBuildingChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnCityCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
    static void OnBuildingAddedToMap(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnCityAddedToMap(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnCityFocusChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnCityRemovedFromMap(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnCityWorkerChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnCityNameChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnCityPropertyChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnCityPopulationChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnReligionChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnReligionFollowersChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnCityMadePurchase(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnCityYieldModifiersChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnImprovementChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnDistrictChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnCapitalCityChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnCityCommandStarted(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnTradeRouteActivityChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnWarDeclared(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnPeaceMade(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnResearchCompleted(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnPolicyChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnGreatPersonActivated(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnAiAdvisorUpdated(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnGoodyHutReward(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnCityOccupationChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnPlayerResourceChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnCityTransfered(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnGovernorAssigned(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnGovernorEstablished(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnGovernorChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnGovernorPromoted(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnCityLoyaltyChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnCulturalIdentityConversionOutcomeChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnCulturalIdentityPerturnFromModifiersChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnPlayerAgeChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnPlayerDarkAgeChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnEmergencyUpdate(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnRandomEvent(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnCityPowerChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnGreatWorkChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void OnPlayerTurnEnd(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*);
    static void PublishDestroy(unsigned int hEvent, const GameCore::Player::ComponentID & kID);
};

} // namespace GameCore::Cache::City::EventStream
