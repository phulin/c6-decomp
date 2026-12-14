#pragma once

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

};

struct AllUnits final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;

};

struct MajorPlayers final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;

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

};

struct PlayerCapitalCity final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    void OnPlayerCapitalCityChanged(const City&);
    void OnCityDestroyed(const City&);

};

struct PlayerUnits final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;

};

struct AllCities final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;

};

struct AllDistricts final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;

};

struct CityDistricts final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;

};

struct CityTrainedUnits final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    bool IsStreamingCollection() const override;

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

};

struct PlayerCities final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;

};

struct PlayerCityStateUnits final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;

};

struct PlayerDistricts final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;

};

struct PlayerGovernors final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;

};

struct UnitNearestOwnerCity final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    void OnCityBuiltOrDestroyed(const City&);

};

struct PlayerTrainedUnits final : RosterCollection {
    using RosterCollection::RosterCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    bool IsStreamingCollection() const override;

};

} // namespace c6::modifiers::collections
