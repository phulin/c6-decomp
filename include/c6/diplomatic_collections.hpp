#pragma once

#include "c6/congress.hpp"
#include "c6/roster_collections.hpp"

namespace c6::diplomacy { struct DiplomaticRelations; enum class RelationSignal; }

namespace c6::modifiers::collections {

struct AllianceReference {
    Id first = -1, second = -1, type = -1;
    bool Contains(Id id) const { return id == first || id == second; }
    bool operator==(const AllianceReference&) const = default;
};

AllianceReference MakeAllianceReference(const Player&, const Player&, Id type);

struct DiplomaticRoster {
    Roster& roster;
    congress::EmergencyStore& emergencies;
    const diplomacy::DiplomaticRelations& relations;
    std::function<std::optional<AllianceReference>(const Object&)> alliance{};
    std::function<Object(AllianceReference)> alliance_object{};
    std::function<std::optional<congress::EmergencyStore::Key>(const Object&)> emergency{};
    requirements::Signal<const Player&, const Player&, Id> declared{}, ended{};

    void OnRelationSignal(diplomacy::RelationSignal, Id first, Id second, Id value);
    [[nodiscard]] std::optional<CollectionFactory> Factory(std::uint32_t type, std::string_view name);
};

class DiplomaticCollection : public RosterCollection {
public:
    explicit DiplomaticCollection(DiplomaticRoster& groups)
        : RosterCollection(groups.roster), groups_(groups) {}
protected:
    DiplomaticRoster& groups_;
    const congress::Emergency* Event() const;
    congress::Emergency* EditEvent() const;
    std::array<const Player*, 2> Allies() const;
};

struct AllianceCities final : DiplomaticCollection {
    using DiplomaticCollection::DiplomaticCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    void OnCityBuildOrDestroyed(const City& city);

#if 0 // XP2 scaffold
// GameEffects::Collections::AllianceCities
public:
    // XP2 declaration 0x2561dc0
    AllianceCities();
    // XP2 declaration 0x2399200
    // XP2 declaration 0x2399270
    virtual ~AllianceCities();  // virtual slot 0
    // XP2 declaration 0x23992a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AllianceDistricts final : DiplomaticCollection {
    using DiplomaticCollection::DiplomaticCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    void OnDistrictBuiltOrDestroyed(const District& d);

#if 0 // XP2 scaffold
// GameEffects::Collections::AllianceDistricts
public:
    // XP2 declaration 0x2563120
    AllianceDistricts();
    // XP2 declaration 0x2399a20
    // XP2 declaration 0x2399a90
    virtual ~AllianceDistricts();  // virtual slot 0
    // XP2 declaration 0x2399ac0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AlliancePlayers final : DiplomaticCollection {
    using DiplomaticCollection::DiplomaticCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    void OnPlayerRemovedFromOrAddedToGame(const Player& player);

#if 0 // XP2 scaffold
// GameEffects::Collections::AlliancePlayers
public:
    // XP2 declaration 0x25639f0
    AlliancePlayers();
    // XP2 declaration 0x2399eb0
    // XP2 declaration 0x2399f20
    virtual ~AlliancePlayers();  // virtual slot 0
    // XP2 declaration 0x2399f50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AllianceTrainedUnits final : DiplomaticCollection {
    using DiplomaticCollection::DiplomaticCollection;
    static std::string_view GetTypeName();
    bool IsStreamingCollection() const override;
    bool OnInitialize() override;
    void OnUnitCreated(const Unit& unit);
    bool GetItems(Objects&) override;
private:
    AllianceReference pair_{};

#if 0 // XP2 scaffold
// GameEffects::Collections::AllianceTrainedUnits
public:
    // XP2 declaration 0x2564e20
    AllianceTrainedUnits();
    // XP2 declaration 0x239abd0
    // XP2 declaration 0x239ac30
    virtual ~AllianceTrainedUnits();  // virtual slot 0
    // XP2 declaration 0x239ac60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AllianceUnits final : DiplomaticCollection {
    using DiplomaticCollection::DiplomaticCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    void OnUnitCreatedOrDestroyed();

#if 0 // XP2 scaffold
// GameEffects::Collections::AllianceUnits
public:
    // XP2 declaration 0x25657c0
    AllianceUnits();
    // XP2 declaration 0x239ade0
    // XP2 declaration 0x239ae50
    virtual ~AllianceUnits();  // virtual slot 0
    // XP2 declaration 0x239ae80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct EmergencyCapitalCities final : DiplomaticCollection {
    using DiplomaticCollection::DiplomaticCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    void OnPlayerCapitalCityChanged();
    void OnPlayerRemovedFromGame();

#if 0 // XP2 scaffold
// GameEffects::Collections::EmergencyCapitalCities
public:
    // XP2 declaration 0x2567210
    EmergencyCapitalCities();
    // XP2 declaration 0x239b930
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x239b890
    // XP2 declaration 0x239b900
    virtual ~EmergencyCapitalCities();  // virtual slot 0
#endif // XP2 scaffold
};

struct EmergencyCities final : DiplomaticCollection {
    using DiplomaticCollection::DiplomaticCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    void OnCityBuilt(const City* row);
    bool ObjectRelevant(const City* row) const;
    void OnCityDestroyed(const City* row);

#if 0 // XP2 scaffold
// GameEffects::Collections::EmergencyCities
public:
    // XP2 declaration 0x2567b00
    EmergencyCities();
    // XP2 declaration 0x239bc40
    // XP2 declaration 0x239bcb0
    virtual ~EmergencyCities();  // virtual slot 0
    // XP2 declaration 0x239bce0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct EmergencyDistricts final : DiplomaticCollection {
    using DiplomaticCollection::DiplomaticCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    void OnDistrictBuilt(const District* row);
    bool ObjectRelevant(const District* row) const;
    void OnDistrictDestroyed(const District* row);

#if 0 // XP2 scaffold
// GameEffects::Collections::EmergencyDistricts
public:
    // XP2 declaration 0x2568ca0
    EmergencyDistricts();
    // XP2 declaration 0x239c5b0
    // XP2 declaration 0x239c620
    virtual ~EmergencyDistricts();  // virtual slot 0
    // XP2 declaration 0x239c650
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct EmergencyPlayers final : DiplomaticCollection {
    using DiplomaticCollection::DiplomaticCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    void OnPlayerRemovedFromOrAddedToGame(const Player& player);

#if 0 // XP2 scaffold
// GameEffects::Collections::EmergencyPlayers
public:
    // XP2 declaration 0x2569570
    EmergencyPlayers();
    // XP2 declaration 0x239cbc0
    // XP2 declaration 0x239cc30
    virtual ~EmergencyPlayers();  // virtual slot 0
    // XP2 declaration 0x239cc60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct EmergencyUnits final : DiplomaticCollection {
    using DiplomaticCollection::DiplomaticCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    void OnUnitCreated(const Unit& u);
    void OnUnitDestroyed(const Unit& u);

#if 0 // XP2 scaffold
// GameEffects::Collections::EmergencyUnits
public:
    // XP2 declaration 0x256a790
    EmergencyUnits();
    // XP2 declaration 0x239da40
    // XP2 declaration 0x239dab0
    virtual ~EmergencyUnits();  // virtual slot 0
    // XP2 declaration 0x239dae0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlayerAlliances final : DiplomaticCollection {
    using DiplomaticCollection::DiplomaticCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;

#if 0 // XP2 scaffold
// GameEffects::Collections::PlayerAlliances
public:
    // XP2 declaration 0x256b060
    PlayerAlliances();
    // XP2 declaration 0x239e0d0
    // XP2 declaration 0x239e140
    virtual ~PlayerAlliances();  // virtual slot 0
    // XP2 declaration 0x239e170
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::modifiers::collections
