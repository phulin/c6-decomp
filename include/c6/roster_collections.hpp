#pragma once

#include "c6/growth.hpp"
#include "c6/modifiers.hpp"

#include <span>

namespace c6::modifiers::events { struct Objects; }

namespace c6::modifiers::collections {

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

struct Roster {
    std::vector<const Player*> alive{}, majors{}, minors{};
    std::function<std::optional<Id>(const Object&)> player_id;
    std::function<const Player*(Id)> player;
    std::function<std::optional<WorkerCityID>(const Object&)> city_id;
    std::function<const City*(WorkerCityID)> city;
    // Resolve the unit or city subject via village::UnitNearestOwnerCity::GetItems.
    std::function<Object(const Object&)> nearest_owner_city{};

    requirements::Signal<const Player&> player_initialized, player_destroyed, revived;
    requirements::Signal<const City&, bool> built;
    requirements::Signal<const City&> city_destroyed, capital_changed;
    requirements::Signal<const District&, bool> constructed;
    requirements::Signal<const District&> district_destroyed;
    requirements::Signal<const Unit&, const City*> unit_created, unit_initialized;
    requirements::Signal<const Unit&> unit_destroyed;
    requirements::Signal<const Governor&> appointed;
    requirements::Signal<const Player&, const Player&, Id, Id, bool> token;

    events::Objects* team_objects = nullptr;

    [[nodiscard]] std::optional<CollectionFactory> Factory(std::uint32_t type, std::string_view name);
};

class RosterCollection : public SimpleCollection {
public:
    explicit RosterCollection(Roster& data) : data_(data) {}
    ~RosterCollection() override;
protected:
    void Disconnect();
    const Player* OwnerPlayer() const;
    const City* LiveCity() const;
    Roster& data_;
    std::array<Unsubscribe, 5> handles_{};
};

struct AllPlayers final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;

#if 0 // XP2 scaffold
// GameEffects::Collections::AllPlayers
public:
    // XP2 declaration 0x2459290
    AllPlayers();
    // XP2 declaration 0x233e730
    // XP2 declaration 0x233e7d0
    virtual ~AllPlayers();  // virtual slot 0
    // XP2 declaration 0x233e800
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AllUnits final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;

#if 0 // XP2 scaffold
// GameEffects::Collections::AllUnits
public:
    // XP2 declaration 0x245b970
    AllUnits();
    // XP2 declaration 0x233f340
    // XP2 declaration 0x233f3b0
    virtual ~AllUnits();  // virtual slot 0
    // XP2 declaration 0x233f3e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct MajorPlayers final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;

#if 0 // XP2 scaffold
// GameEffects::Collections::MajorPlayers
public:
    // XP2 declaration 0x245f410
    MajorPlayers();
    // XP2 declaration 0x23404c0
    // XP2 declaration 0x2340560
    virtual ~MajorPlayers();  // virtual slot 0
    // XP2 declaration 0x2340590
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct MajorOpposingPlayers final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
private:
    Id team_ = -1;
};

struct MajorTeams final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    void OnPlayerRemovedFromOrAddedToGame(const Player& player);
};

struct TeamPlayers final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    void OnPlayerRemovedFromOrAddedToGame();
};

struct OwnerCity final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
private:
    Object cached_;

#if 0 // XP2 scaffold
// GameEffects::Collections::OwnerCity
public:
    // XP2 declaration 0x2430d20
    // XP2 declaration 0x2430d50
    virtual ~OwnerCity();  // virtual slot 0
    // XP2 declaration 0x2460600
    OwnerCity();
    // XP2 declaration 0x2340c10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlayerCapitalCity final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    void OnPlayerCapitalCityChanged(const City&);
    void OnCityDestroyed(const City&);

#if 0 // XP2 scaffold
// GameEffects::Collections::PlayerCapitalCity
public:
    // XP2 declaration 0x2461fb0
    PlayerCapitalCity();
    // XP2 declaration 0x2340f60
    // XP2 declaration 0x2340fd0
    virtual ~PlayerCapitalCity();  // virtual slot 0
    // XP2 declaration 0x2341000
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlayerUnits final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;

#if 0 // XP2 scaffold
// GameEffects::Collections::PlayerUnits
public:
    // XP2 declaration 0x2464970
    PlayerUnits();
    // XP2 declaration 0x2341fc0
    // XP2 declaration 0x2342030
    virtual ~PlayerUnits();  // virtual slot 0
    // XP2 declaration 0x2342060
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // No separate body
    void OnUnitCreatedOrDestroyed(const GameCore::Unit::Instance *);
#endif // XP2 scaffold
};

struct AllCities final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;

#if 0 // XP2 scaffold
// GameEffects::Collections::AllCities
public:
    // XP2 declaration 0x2560a10
    AllCities();
    // XP2 declaration 0x2398b60
    // XP2 declaration 0x2398bd0
    virtual ~AllCities();  // virtual slot 0
    // XP2 declaration 0x2398c00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AllDistricts final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;

#if 0 // XP2 scaffold
// GameEffects::Collections::AllDistricts
public:
    // XP2 declaration 0x25612e0
    AllDistricts();
    // XP2 declaration 0x2398ea0
    // XP2 declaration 0x2398f10
    virtual ~AllDistricts();  // virtual slot 0
    // XP2 declaration 0x2398f40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct CityDistricts final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;

#if 0 // XP2 scaffold
// GameEffects::Collections::CityDistricts
public:
    // XP2 declaration 0x2566090
    CityDistricts();
    // XP2 declaration 0x239b280
    // XP2 declaration 0x239b2f0
    virtual ~CityDistricts();  // virtual slot 0
    // XP2 declaration 0x239b320
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct CityTrainedUnits final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    bool IsStreamingCollection() const override;

#if 0 // XP2 scaffold
// GameEffects::Collections::CityTrainedUnits
public:
    // XP2 declaration 0x2566960
    CityTrainedUnits();
    // XP2 declaration 0x239b6f0
    // XP2 declaration 0x239b750
    virtual ~CityTrainedUnits();  // virtual slot 0
    // XP2 declaration 0x239b780
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlayerBuiltCities final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    bool IsStreamingCollection() const override;
    void OnCityCreated(const City&, bool);
private:
    Id owner_ = -1;

#if 0 // XP2 scaffold
// GameEffects::Collections::PlayerBuiltCities
public:
    // XP2 declaration 0x256b930
    PlayerBuiltCities();
    // XP2 declaration 0x239e4d0
    // XP2 declaration 0x239e530
    virtual ~PlayerBuiltCities();  // virtual slot 0
    // XP2 declaration 0x239e560
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlayerCities final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;

#if 0 // XP2 scaffold
// GameEffects::Collections::PlayerCities
public:
    // XP2 declaration 0x256ccb0
    PlayerCities();
    // XP2 declaration 0x239eaf0
    // XP2 declaration 0x239eb60
    virtual ~PlayerCities();  // virtual slot 0
    // XP2 declaration 0x239eb90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlayerCityStateUnits final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;

#if 0 // XP2 scaffold
// GameEffects::Collections::PlayerCityStateUnits
public:
    // XP2 declaration 0x256d5a0
    PlayerCityStateUnits();
    // XP2 declaration 0x239ee40
    // XP2 declaration 0x239ef30
    virtual ~PlayerCityStateUnits();  // virtual slot 0
    // XP2 declaration 0x239ef60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlayerDistricts final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;

#if 0 // XP2 scaffold
// GameEffects::Collections::PlayerDistricts
public:
    // XP2 declaration 0x256dee0
    PlayerDistricts();
    // XP2 declaration 0x239f430
    // XP2 declaration 0x239f4a0
    virtual ~PlayerDistricts();  // virtual slot 0
    // XP2 declaration 0x239f4d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlayerGovernors final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;

#if 0 // XP2 scaffold
// GameEffects::Collections::PlayerGovernors
public:
    // XP2 declaration 0x256e7b0
    PlayerGovernors();
    // XP2 declaration 0x239f770
    // XP2 declaration 0x239f7d0
    virtual ~PlayerGovernors();  // virtual slot 0
    // XP2 declaration 0x239f800
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct UnitNearestOwnerCity final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    void OnCityBuiltOrDestroyed(const City&);

#if 0 // XP2 scaffold
// GameEffects::Collections::UnitNearestOwnerCity
public:
    // XP2 declaration 0x2571660
    UnitNearestOwnerCity();
    // XP2 declaration 0x23a0660
    // XP2 declaration 0x23a06d0
    virtual ~UnitNearestOwnerCity();  // virtual slot 0
    // XP2 declaration 0x23a0650
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlayerTrainedUnits final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    bool IsStreamingCollection() const override;

#if 0 // XP2 scaffold
// GameEffects::Collections::PlayerTrainedUnits
public:
    // XP2 declaration 0x256f270
    PlayerTrainedUnits();
    // XP2 declaration 0x239fa40
    // XP2 declaration 0x239faa0
    virtual ~PlayerTrainedUnits();  // virtual slot 0
    // XP2 declaration 0x239fad0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::modifiers::collections
