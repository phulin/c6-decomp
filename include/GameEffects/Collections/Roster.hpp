#pragma once

#include "XP2/Types.hpp"

#include "GameCore/City/Growth.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"

#include <span>

namespace Simulation::Modifiers::Events { struct Objects; }

namespace Simulation::Modifiers::Collections {

// The owner interfaces and wrappers are shared with the modifier registry.
// Views remain valid for the duration of enumeration and synchronous dispatch.
struct Unit {
    Object object;
    Id owner;
    bool delayed_death = false;
};
struct District {
    Object object;
    WorkerCityID city;
    bool complete = true, marked_for_delete = false;
};
struct City {
    Object object;
    WorkerCityID key;
    bool capital = false, delayed_death = false, transferring = false;
    std::vector<const District*> districts{};
};
struct Governor {
    Object object;
    Id owner;
};
struct Player {
    Object object;
    Id id;
    bool major = true, minor = false, alive = true;
    Id suzerain = -1;
    std::vector<const City*> cities{};
    std::vector<const Unit*> units{};
    std::vector<const District*> districts{};
    std::vector<const Governor*> governors{};
    Id team = -1;
};

std::optional<Id> ResolvePlayerID(const Object&);

struct Roster {
    std::vector<const Player*> alive{}, majors{}, minors{};
    std::function<const Player*(Id)> player;
    std::function<const City*(WorkerCityID)> city;
    // Resolve the unit or city subject via village::UnitNearestOwnerCity::GetItems.
    std::function<Object(const Object&)> nearest_owner_city{};

    Requirements::Signal<const Player&> player_initialized, player_destroyed, revived;
    Requirements::Signal<const City&, bool> built;
    Requirements::Signal<const City&> city_destroyed, capital_changed;
    Requirements::Signal<const District&, bool> constructed;
    Requirements::Signal<const District&> district_destroyed;
    Requirements::Signal<const Unit&, const City*> unit_created, unit_initialized;
    Requirements::Signal<const Unit&> unit_destroyed;
    Requirements::Signal<const Governor&> appointed;
    Requirements::Signal<const Player&, const Player&, Id, Id, bool> token;

    Events::Objects* team_objects = nullptr;

    const Player* OwnerPlayer(const Object&) const;
    const City* LiveCity(const Object&) const;
    [[nodiscard]] std::optional<CollectionFactory> Factory(std::uint32_t type, std::string_view name);
};

class RosterCollection : public GameEffects::Collections::SimpleCollection {
public:
    explicit RosterCollection(Roster& data) : data_(data) {}
    ~RosterCollection() override;
protected:
    void Disconnect();
    std::optional<Id> OwnerPlayerID() const;
    const Player* OwnerPlayer() const;
    const City* LiveCity() const;
    Roster& data_;
    std::array<Unsubscribe, 5> handles_{};
};

}

namespace GameEffects::Collections {

struct AllPlayers final : Simulation::Modifiers::Collections::RosterCollection {
    explicit AllPlayers(Simulation::Modifiers::Collections::Roster&);
    AllPlayers(const AllPlayers&) = delete;
    AllPlayers& operator=(const AllPlayers&) = delete;
    ~AllPlayers() override;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects& out) override;
    bool OnInitialize() override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

struct AllUnits final : Simulation::Modifiers::Collections::RosterCollection {
    explicit AllUnits(Simulation::Modifiers::Collections::Roster&);
    AllUnits(const AllUnits&) = delete;
    AllUnits& operator=(const AllUnits&) = delete;
    ~AllUnits() override;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects& out) override;
    bool OnInitialize() override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

struct MajorPlayers final : SimpleCollection {
    explicit MajorPlayers(Simulation::Modifiers::Collections::Roster&);
    ~MajorPlayers() override;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects& out) override;
    bool OnInitialize() override;
    static void GetTypeInfo(GameEffects::TypeInfo & info);

private:
    void Disconnect();
    Simulation::Modifiers::Collections::Roster& data_;
    GameCore::Message::Handle m_OnPlayerAddedToGameEventHandle;
    GameCore::Message::Handle m_OnPlayerRemovedFromGameEventHandle;
    GameCore::Message::Handle m_OnPlayerRevivedEventHandle;
};

struct MajorOpposingPlayers final : SimpleCollection {
    explicit MajorOpposingPlayers(Simulation::Modifiers::Collections::Roster&);
    ~MajorOpposingPlayers() override;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects& out) override;
    bool OnInitialize() override;
    static void GetTypeInfo(GameEffects::TypeInfo & info);

private:
    void Disconnect();
    Simulation::Modifiers::Collections::Roster& data_;
    GameCore::TeamTypes m_eTeam{};
    GameCore::Message::Handle m_OnPlayerAddedToGameEventHandle;
    GameCore::Message::Handle m_OnPlayerRemovedFromGameEventHandle;
    GameCore::Message::Handle m_OnPlayerRevivedEventHandle;
};

struct MajorTeams final : SimpleCollection {
    explicit MajorTeams(Simulation::Modifiers::Collections::Roster&);
    ~MajorTeams() override;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects& out) override;
    bool OnInitialize() override;
    void OnPlayerRemovedFromOrAddedToGame(const Simulation::Modifiers::Collections::Player& player);
    static void GetTypeInfo(GameEffects::TypeInfo & info);

private:
    void Disconnect();
    Simulation::Modifiers::Collections::Roster& data_;
    GameCore::Message::Handle m_OnPlayerAddedToGameEventHandle;
    GameCore::Message::Handle m_OnPlayerRemovedFromGameEventHandle;
    GameCore::Message::Handle m_OnPlayerRevivedEventHandle;
};

struct TeamPlayers final : SimpleCollection {
    explicit TeamPlayers(Simulation::Modifiers::Collections::Roster&);
    ~TeamPlayers() override;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects& out) override;
    bool OnInitialize() override;
    void OnPlayerRemovedFromOrAddedToGame();
    static void GetTypeInfo(GameEffects::TypeInfo & info);

private:
    void Disconnect();
    Simulation::Modifiers::Collections::Roster& data_;
    GameCore::Message::Handle m_OnPlayerAddedToGameEventHandle;
    GameCore::Message::Handle m_OnPlayerRemovedFromGameEventHandle;
    GameCore::Message::Handle m_OnPlayerRevivedEventHandle;
};

struct OwnerCity final : Simulation::Modifiers::Collections::RosterCollection {
    using Simulation::Modifiers::Collections::RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects& out) override;
    bool OnInitialize() override;
private:
    Simulation::Modifiers::Object cached_;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430d20
    // XP2 declaration 0x2430d50
    void Destruct();
    // XP2 declaration 0x2460600
    static void Construct();
};

struct PlayerCapitalCity final : SimpleCollection {
    explicit PlayerCapitalCity(Simulation::Modifiers::Collections::Roster&);
    ~PlayerCapitalCity() override;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects& out) override;
    bool OnInitialize() override;
    void OnPlayerCapitalCityChanged(const Simulation::Modifiers::Collections::City&);
    void OnCityDestroyed(const Simulation::Modifiers::Collections::City&);
    static void GetTypeInfo(GameEffects::TypeInfo & info);

private:
    void Disconnect();
    Simulation::Modifiers::Collections::Roster& data_;
    GameCore::Message::Handle m_CityDestroyedEventHandle;
    GameCore::Message::Handle m_PlayerCapitalCityChangedEventHandle;
};

struct PlayerUnits final : SimpleCollection {
    explicit PlayerUnits(Simulation::Modifiers::Collections::Roster&);
    ~PlayerUnits() override;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects& out) override;
    bool OnInitialize() override;
    static void GetTypeInfo(GameEffects::TypeInfo & info);

private:
    void Disconnect();
    Simulation::Modifiers::Collections::Roster& data_;
    GameCore::Message::Handle m_OnUnitCreatedEventHandle;
    GameCore::Message::Handle m_OnUnitDestroyedEventHandle;
};

struct AllCities final : Simulation::Modifiers::Collections::RosterCollection {
    explicit AllCities(Simulation::Modifiers::Collections::Roster&);
    AllCities(const AllCities&) = delete;
    AllCities& operator=(const AllCities&) = delete;
    ~AllCities() override;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects& out) override;
    bool OnInitialize() override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

struct AllDistricts final : Simulation::Modifiers::Collections::RosterCollection {
    explicit AllDistricts(Simulation::Modifiers::Collections::Roster&);
    AllDistricts(const AllDistricts&) = delete;
    AllDistricts& operator=(const AllDistricts&) = delete;
    ~AllDistricts() override;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects& out) override;
    bool OnInitialize() override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

struct CityDistricts final : SimpleCollection {
    explicit CityDistricts(Simulation::Modifiers::Collections::Roster&);
    ~CityDistricts() override;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects& out) override;
    bool OnInitialize() override;
    static void GetTypeInfo(GameEffects::TypeInfo & info);

private:
    void Disconnect();
    Simulation::Modifiers::Collections::Roster& data_;
    GameCore::Message::Handle m_OnDistrictBuiltEventHandle;
    GameCore::Message::Handle m_OnDistrictDestroyedEventHandle;
};

struct CityTrainedUnits final : Simulation::Modifiers::Collections::RosterCollection {
    using Simulation::Modifiers::Collections::RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects& out) override;
    bool OnInitialize() override;
    bool IsStreamingCollection() const override;

public:
    // XP2 declaration 0x239b6f0
    // XP2 declaration 0x239b750
    void Destruct();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2566960
    static void Construct();
};

struct PlayerBuiltCities final : Simulation::Modifiers::Collections::RosterCollection {
    using Simulation::Modifiers::Collections::RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects& out) override;
    bool OnInitialize() override;
    bool IsStreamingCollection() const override;
    void OnCityCreated(const Simulation::Modifiers::Collections::City&, bool);
private:
    Simulation::Modifiers::Id owner_ = -1;

public:
    // XP2 declaration 0x239e4d0
    // XP2 declaration 0x239e530
    void Destruct();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x256b930
    static void Construct();
};

struct PlayerCities final : SimpleCollection {
    explicit PlayerCities(Simulation::Modifiers::Collections::Roster&);
    ~PlayerCities() override;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects& out) override;
    bool OnInitialize() override;
    static void GetTypeInfo(GameEffects::TypeInfo & info);

private:
    void Disconnect();
    Simulation::Modifiers::Collections::Roster& data_;
    GameCore::Message::Handle m_OnCityBuiltEventHandle;
    GameCore::Message::Handle m_OnCityDestroyedEventHandle;
};

struct PlayerCityStateUnits final : SimpleCollection {
    explicit PlayerCityStateUnits(Simulation::Modifiers::Collections::Roster&);
    ~PlayerCityStateUnits() override;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects& out) override;
    bool OnInitialize() override;
    static void GetTypeInfo(GameEffects::TypeInfo & info);

private:
    void Disconnect();
    Simulation::Modifiers::Collections::Roster& data_;
    GameCore::Message::Handle m_OnUnitCreatedEventHandle;
    GameCore::Message::Handle m_OnUnitDestroyedEventHandle;
    GameCore::Message::Handle m_OnInfluenceTokenEventHandle;
    GameCore::Message::Handle m_OnPlayerMurderedEventHandle;
    GameCore::Message::Handle m_OnPlayerRevivedEventHandle;
};

struct PlayerDistricts final : SimpleCollection {
    explicit PlayerDistricts(Simulation::Modifiers::Collections::Roster&);
    ~PlayerDistricts() override;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects& out) override;
    bool OnInitialize() override;
    static void GetTypeInfo(GameEffects::TypeInfo & info);

private:
    void Disconnect();
    Simulation::Modifiers::Collections::Roster& data_;
    GameCore::Message::Handle m_OnDistrictBuiltEventHandle;
    GameCore::Message::Handle m_OnDistrictDestroyedEventHandle;
};

struct PlayerGovernors final : Simulation::Modifiers::Collections::RosterCollection {
    using Simulation::Modifiers::Collections::RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects& out) override;
    bool OnInitialize() override;

public:
    // XP2 declaration 0x239f770
    // XP2 declaration 0x239f7d0
    void Destruct();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x256e7b0
    static void Construct();
};

struct UnitNearestOwnerCity final : SimpleCollection {
    explicit UnitNearestOwnerCity(Simulation::Modifiers::Collections::Roster&);
    ~UnitNearestOwnerCity() override;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects& out) override;
    bool OnInitialize() override;
    void OnCityBuiltOrDestroyed(const Simulation::Modifiers::Collections::City&);
    static void GetTypeInfo(GameEffects::TypeInfo & info);

private:
    void Disconnect();
    Simulation::Modifiers::Collections::Roster& data_;
    GameCore::Message::Handle m_OnCityBuiltEventHandle;
    GameCore::Message::Handle m_OnCityDestroyedEventHandle;
};

struct PlayerTrainedUnits final : Simulation::Modifiers::Collections::RosterCollection {
    using Simulation::Modifiers::Collections::RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects& out) override;
    bool OnInitialize() override;
    bool IsStreamingCollection() const override;

public:
    // XP2 declaration 0x239fa40
    // XP2 declaration 0x239faa0
    void Destruct();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x256f270
    static void Construct();
};

} // namespace GameEffects::Collections
