#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Congress/Manager.hpp"
#include "GameEffects/Collections/Roster.hpp"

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
    explicit AllianceCities(DiplomaticRoster&);
    AllianceCities(const AllianceCities&) = delete;
    AllianceCities& operator=(const AllianceCities&) = delete;
    ~AllianceCities() override;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    void OnCityBuildOrDestroyed(const City& city);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

struct AllianceDistricts final : DiplomaticCollection {
    explicit AllianceDistricts(DiplomaticRoster&);
    AllianceDistricts(const AllianceDistricts&) = delete;
    AllianceDistricts& operator=(const AllianceDistricts&) = delete;
    ~AllianceDistricts() override;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    void OnDistrictBuiltOrDestroyed(const District& d);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

struct AlliancePlayers final : DiplomaticCollection {
    explicit AlliancePlayers(DiplomaticRoster&);
    AlliancePlayers(const AlliancePlayers&) = delete;
    AlliancePlayers& operator=(const AlliancePlayers&) = delete;
    ~AlliancePlayers() override;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    void OnPlayerRemovedFromOrAddedToGame(const Player& player);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

struct AllianceTrainedUnits final : DiplomaticCollection {
    explicit AllianceTrainedUnits(DiplomaticRoster&);
    AllianceTrainedUnits(const AllianceTrainedUnits&) = delete;
    AllianceTrainedUnits& operator=(const AllianceTrainedUnits&) = delete;
    ~AllianceTrainedUnits() override;
    static std::string_view GetTypeName();
    bool IsStreamingCollection() const override;
    bool OnInitialize() override;
    void OnUnitCreated(const Unit& unit);
    bool GetItems(Objects&) override;
private:
    AllianceReference pair_{0, 0, 0};

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

struct AllianceUnits final : DiplomaticCollection {
    explicit AllianceUnits(DiplomaticRoster&);
    AllianceUnits(const AllianceUnits&) = delete;
    AllianceUnits& operator=(const AllianceUnits&) = delete;
    ~AllianceUnits() override;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    void OnUnitCreatedOrDestroyed();

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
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
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x256b060
    static void Construct();
};

} // namespace c6::modifiers::collections
