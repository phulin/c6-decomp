#pragma once

#include "xp2/types.hpp"

#include "c6/congress/congress.hpp"
#include "c6/modifiers/collections/roster.hpp"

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
    std::function<Object(AllianceReference)> alliance_object{};
    requirements::Signal<const Player&, const Player&, Id> declared{}, ended{};

    [[nodiscard]] std::optional<AllianceReference> AllianceFor(const Object&) const;
    [[nodiscard]] std::optional<congress::EmergencyStore::Key> EmergencyFor(const Object&) const;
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

public:
    // XP2 declaration 0x2399200
    // XP2 declaration 0x2399270
    void Destruct();
    // XP2 declaration 0x23992a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2561dc0
    static void Construct();
};

struct AllianceDistricts final : DiplomaticCollection {
    using DiplomaticCollection::DiplomaticCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    void OnDistrictBuiltOrDestroyed(const District& d);

public:
    // XP2 declaration 0x2399a20
    // XP2 declaration 0x2399a90
    void Destruct();
    // XP2 declaration 0x2399ac0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2563120
    static void Construct();
};

struct AlliancePlayers final : DiplomaticCollection {
    using DiplomaticCollection::DiplomaticCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    void OnPlayerRemovedFromOrAddedToGame(const Player& player);

public:
    // XP2 declaration 0x2399eb0
    // XP2 declaration 0x2399f20
    void Destruct();
    // XP2 declaration 0x2399f50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25639f0
    static void Construct();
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

public:
    // XP2 declaration 0x239abd0
    // XP2 declaration 0x239ac30
    void Destruct();
    // XP2 declaration 0x239ac60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2564e20
    static void Construct();
};

struct AllianceUnits final : DiplomaticCollection {
    using DiplomaticCollection::DiplomaticCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    void OnUnitCreatedOrDestroyed();

public:
    // XP2 declaration 0x239ade0
    // XP2 declaration 0x239ae50
    void Destruct();
    // XP2 declaration 0x239ae80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25657c0
    static void Construct();
};

struct EmergencyCapitalCities final : DiplomaticCollection {
    using DiplomaticCollection::DiplomaticCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    void OnPlayerCapitalCityChanged();
    void OnPlayerRemovedFromGame();

public:
    // XP2 declaration 0x239b890
    // XP2 declaration 0x239b900
    void Destruct();
    // XP2 declaration 0x239b930
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2567210
    static void Construct();
};

struct EmergencyCities final : DiplomaticCollection {
    using DiplomaticCollection::DiplomaticCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    void OnCityBuilt(const City* row);
    bool ObjectRelevant(const City* row) const;
    void OnCityDestroyed(const City* row);

public:
    // XP2 declaration 0x239bc40
    // XP2 declaration 0x239bcb0
    void Destruct();
    // XP2 declaration 0x239bce0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2567b00
    static void Construct();
};

struct EmergencyDistricts final : DiplomaticCollection {
    using DiplomaticCollection::DiplomaticCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    void OnDistrictBuilt(const District* row);
    bool ObjectRelevant(const District* row) const;
    void OnDistrictDestroyed(const District* row);

public:
    // XP2 declaration 0x239c5b0
    // XP2 declaration 0x239c620
    void Destruct();
    // XP2 declaration 0x239c650
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2568ca0
    static void Construct();
};

struct EmergencyPlayers final : DiplomaticCollection {
    using DiplomaticCollection::DiplomaticCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    void OnPlayerRemovedFromOrAddedToGame(const Player& player);

public:
    // XP2 declaration 0x239cbc0
    // XP2 declaration 0x239cc30
    void Destruct();
    // XP2 declaration 0x239cc60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2569570
    static void Construct();
};

struct EmergencyUnits final : DiplomaticCollection {
    using DiplomaticCollection::DiplomaticCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    void OnUnitCreated(const Unit& u);
    void OnUnitDestroyed(const Unit& u);

public:
    // XP2 declaration 0x239da40
    // XP2 declaration 0x239dab0
    void Destruct();
    // XP2 declaration 0x239dae0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x256a790
    static void Construct();
};

struct PlayerAlliances final : DiplomaticCollection {
    using DiplomaticCollection::DiplomaticCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;

public:
    // XP2 declaration 0x239e0d0
    // XP2 declaration 0x239e140
    void Destruct();
    // XP2 declaration 0x239e170
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x256b060
    static void Construct();
};

} // namespace c6::modifiers::collections
