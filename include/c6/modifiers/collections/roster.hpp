#pragma once

#include "xp2/types.hpp"

#include "c6/growth.hpp"
#include "c6/modifiers/modifiers.hpp"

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

public:
    // XP2 declaration 0x233e730
    // XP2 declaration 0x233e7d0
    void Destruct();
    // XP2 declaration 0x233e800
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2459290
    static void Construct();
};

struct AllUnits final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;

public:
    // XP2 declaration 0x233f340
    // XP2 declaration 0x233f3b0
    void Destruct();
    // XP2 declaration 0x233f3e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x245b970
    static void Construct();
};

struct MajorPlayers final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;

public:
    // XP2 declaration 0x23404c0
    // XP2 declaration 0x2340560
    void Destruct();
    // XP2 declaration 0x2340590
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x245f410
    static void Construct();
};

struct MajorOpposingPlayers final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
private:
    Id team_ = -1;

public:
    // XP2 declaration 0x233fc50
    // XP2 declaration 0x233fcf0
    void Destruct();
    // XP2 declaration 0x233fd20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x245d5d0
    static void Construct();
};

struct MajorTeams final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    void OnPlayerRemovedFromOrAddedToGame(const Player& player);

public:
    // XP2 declaration 0x2340850
    // XP2 declaration 0x23408f0
    void Destruct();
    // XP2 declaration 0x2340920
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x245fd10
    static void Construct();
};

struct TeamPlayers final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    void OnPlayerRemovedFromOrAddedToGame();

public:
    // XP2 declaration 0x2342b90
    // XP2 declaration 0x2342c30
    void Destruct();
    // XP2 declaration 0x2342c60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2466d90
    static void Construct();
};

struct OwnerCity final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
private:
    Object cached_;

public:
    // XP2 declaration 0x2340c10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430d20
    // XP2 declaration 0x2430d50
    void Destruct();
    // XP2 declaration 0x2460600
    static void Construct();
};

struct PlayerCapitalCity final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    void OnPlayerCapitalCityChanged(const City&);
    void OnCityDestroyed(const City&);

public:
    // XP2 declaration 0x2340f60
    // XP2 declaration 0x2340fd0
    void Destruct();
    // XP2 declaration 0x2341000
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2461fb0
    static void Construct();
};

struct PlayerUnits final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;

public:
    // XP2 declaration 0x2341fc0
    // XP2 declaration 0x2342030
    void Destruct();
    // XP2 declaration 0x2342060
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2464970
    static void Construct();
};

struct AllCities final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;

public:
    // XP2 declaration 0x2398b60
    // XP2 declaration 0x2398bd0
    void Destruct();
    // XP2 declaration 0x2398c00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2560a10
    static void Construct();
};

struct AllDistricts final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;

public:
    // XP2 declaration 0x2398ea0
    // XP2 declaration 0x2398f10
    void Destruct();
    // XP2 declaration 0x2398f40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25612e0
    static void Construct();
};

struct CityDistricts final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;

public:
    // XP2 declaration 0x239b280
    // XP2 declaration 0x239b2f0
    void Destruct();
    // XP2 declaration 0x239b320
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2566090
    static void Construct();
};

struct CityTrainedUnits final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    bool IsStreamingCollection() const override;

public:
    // XP2 declaration 0x239b6f0
    // XP2 declaration 0x239b750
    void Destruct();
    // XP2 declaration 0x239b780
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2566960
    static void Construct();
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

public:
    // XP2 declaration 0x239e4d0
    // XP2 declaration 0x239e530
    void Destruct();
    // XP2 declaration 0x239e560
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x256b930
    static void Construct();
};

struct PlayerCities final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;

public:
    // XP2 declaration 0x239eaf0
    // XP2 declaration 0x239eb60
    void Destruct();
    // XP2 declaration 0x239eb90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x256ccb0
    static void Construct();
};

struct PlayerCityStateUnits final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;

public:
    // XP2 declaration 0x239ee40
    // XP2 declaration 0x239ef30
    void Destruct();
    // XP2 declaration 0x239ef60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x256d5a0
    static void Construct();
};

struct PlayerDistricts final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;

public:
    // XP2 declaration 0x239f430
    // XP2 declaration 0x239f4a0
    void Destruct();
    // XP2 declaration 0x239f4d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x256dee0
    static void Construct();
};

struct PlayerGovernors final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;

public:
    // XP2 declaration 0x239f770
    // XP2 declaration 0x239f7d0
    void Destruct();
    // XP2 declaration 0x239f800
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x256e7b0
    static void Construct();
};

struct UnitNearestOwnerCity final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    void OnCityBuiltOrDestroyed(const City&);

public:
    // XP2 declaration 0x23a0650
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a0660
    // XP2 declaration 0x23a06d0
    void Destruct();
    // XP2 declaration 0x2571660
    static void Construct();
};

struct PlayerTrainedUnits final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    bool IsStreamingCollection() const override;

public:
    // XP2 declaration 0x239fa40
    // XP2 declaration 0x239faa0
    void Destruct();
    // XP2 declaration 0x239fad0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x256f270
    static void Construct();
};

} // namespace c6::modifiers::collections
