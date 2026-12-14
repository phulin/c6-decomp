#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Congress/Manager.hpp"
#include "GameEffects/Collections/Roster.hpp"

namespace GameCore::Game { struct DiplomaticRelations; }
namespace Simulation::Diplomacy { enum class RelationSignal; }

namespace Simulation::Modifiers::Collections {

struct AllianceReference {
    Id first = -1, second = -1, type = -1;
    bool Contains(Id id) const { return id == first || id == second; }
    bool operator==(const AllianceReference&) const = default;
};

AllianceReference MakeAllianceReference(const Player&, const Player&, Id type);

struct DiplomaticRoster {
    Roster& roster;
    Congress::EmergencyStore& emergencies;
    const GameCore::Game::DiplomaticRelations& relations;
    std::function<Object(AllianceReference)> alliance_object{};
    Requirements::Signal<const Player&, const Player&, Id> declared{}, ended{};

    [[nodiscard]] std::optional<AllianceReference> AllianceFor(const Object&) const;
    [[nodiscard]] std::optional<Congress::EmergencyStore::Key> EmergencyFor(const Object&) const;
    void OnRelationSignal(Diplomacy::RelationSignal, Id first, Id second, Id value);
    [[nodiscard]] std::optional<CollectionFactory> Factory(std::uint32_t type, std::string_view name);
};

class DiplomaticCollection : public RosterCollection {
public:
    explicit DiplomaticCollection(DiplomaticRoster& groups)
        : RosterCollection(groups.roster), groups_(groups) {}
protected:
    DiplomaticRoster& groups_;
    const GameCore::Emergency::Instance* Event() const;
    GameCore::Emergency::Instance* EditEvent() const;
    std::array<const Player*, 2> Allies() const;
};

}

namespace GameEffects::Collections {

struct AllianceCities final : Simulation::Modifiers::Collections::DiplomaticCollection {
    explicit AllianceCities(Simulation::Modifiers::Collections::DiplomaticRoster&);
    AllianceCities(const AllianceCities&) = delete;
    AllianceCities& operator=(const AllianceCities&) = delete;
    ~AllianceCities() override;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects& out) override;
    bool OnInitialize() override;
    void OnCityBuildOrDestroyed(const Simulation::Modifiers::Collections::City& city);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

struct AllianceDistricts final : Simulation::Modifiers::Collections::DiplomaticCollection {
    explicit AllianceDistricts(Simulation::Modifiers::Collections::DiplomaticRoster&);
    AllianceDistricts(const AllianceDistricts&) = delete;
    AllianceDistricts& operator=(const AllianceDistricts&) = delete;
    ~AllianceDistricts() override;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects& out) override;
    bool OnInitialize() override;
    void OnDistrictBuiltOrDestroyed(const Simulation::Modifiers::Collections::District& d);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

struct AlliancePlayers final : Simulation::Modifiers::Collections::DiplomaticCollection {
    explicit AlliancePlayers(Simulation::Modifiers::Collections::DiplomaticRoster&);
    AlliancePlayers(const AlliancePlayers&) = delete;
    AlliancePlayers& operator=(const AlliancePlayers&) = delete;
    ~AlliancePlayers() override;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects& out) override;
    bool OnInitialize() override;
    void OnPlayerRemovedFromOrAddedToGame(const Simulation::Modifiers::Collections::Player& player);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

struct AllianceTrainedUnits final : Simulation::Modifiers::Collections::DiplomaticCollection {
    explicit AllianceTrainedUnits(Simulation::Modifiers::Collections::DiplomaticRoster&);
    AllianceTrainedUnits(const AllianceTrainedUnits&) = delete;
    AllianceTrainedUnits& operator=(const AllianceTrainedUnits&) = delete;
    ~AllianceTrainedUnits() override;
    static std::string_view GetTypeName();
    bool IsStreamingCollection() const override;
    bool OnInitialize() override;
    void OnUnitCreated(const Simulation::Modifiers::Collections::Unit& unit);
    bool GetItems(Simulation::Modifiers::Objects&) override;
private:
    Simulation::Modifiers::Collections::AllianceReference pair_{0, 0, 0};

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

struct AllianceUnits final : Simulation::Modifiers::Collections::DiplomaticCollection {
    explicit AllianceUnits(Simulation::Modifiers::Collections::DiplomaticRoster&);
    AllianceUnits(const AllianceUnits&) = delete;
    AllianceUnits& operator=(const AllianceUnits&) = delete;
    ~AllianceUnits() override;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects& out) override;
    bool OnInitialize() override;
    void OnUnitCreatedOrDestroyed();

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

struct EmergencyCapitalCities final : Simulation::Modifiers::Collections::DiplomaticCollection {
    using Simulation::Modifiers::Collections::DiplomaticCollection::DiplomaticCollection;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects& out) override;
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

struct EmergencyCities final : Simulation::Modifiers::Collections::DiplomaticCollection {
    using Simulation::Modifiers::Collections::DiplomaticCollection::DiplomaticCollection;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects& out) override;
    bool OnInitialize() override;
    void OnCityBuilt(const Simulation::Modifiers::Collections::City* row);
    bool ObjectRelevant(const Simulation::Modifiers::Collections::City* row) const;
    void OnCityDestroyed(const Simulation::Modifiers::Collections::City* row);

public:
    // XP2 declaration 0x239bc40
    // XP2 declaration 0x239bcb0
    void Destruct();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2567b00
    static void Construct();
};

struct EmergencyDistricts final : Simulation::Modifiers::Collections::DiplomaticCollection {
    using Simulation::Modifiers::Collections::DiplomaticCollection::DiplomaticCollection;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects& out) override;
    bool OnInitialize() override;
    void OnDistrictBuilt(const Simulation::Modifiers::Collections::District* row);
    bool ObjectRelevant(const Simulation::Modifiers::Collections::District* row) const;
    void OnDistrictDestroyed(const Simulation::Modifiers::Collections::District* row);

public:
    // XP2 declaration 0x239c5b0
    // XP2 declaration 0x239c620
    void Destruct();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2568ca0
    static void Construct();
};

struct EmergencyPlayers final : Simulation::Modifiers::Collections::DiplomaticCollection {
    using Simulation::Modifiers::Collections::DiplomaticCollection::DiplomaticCollection;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects& out) override;
    bool OnInitialize() override;
    void OnPlayerRemovedFromOrAddedToGame(const Simulation::Modifiers::Collections::Player& player);

public:
    // XP2 declaration 0x239cbc0
    // XP2 declaration 0x239cc30
    void Destruct();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2569570
    static void Construct();
};

struct EmergencyUnits final : Simulation::Modifiers::Collections::DiplomaticCollection {
    using Simulation::Modifiers::Collections::DiplomaticCollection::DiplomaticCollection;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects& out) override;
    bool OnInitialize() override;
    void OnUnitCreated(const Simulation::Modifiers::Collections::Unit& u);
    void OnUnitDestroyed(const Simulation::Modifiers::Collections::Unit& u);

public:
    // XP2 declaration 0x239da40
    // XP2 declaration 0x239dab0
    void Destruct();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x256a790
    static void Construct();
};

struct PlayerAlliances final : Simulation::Modifiers::Collections::DiplomaticCollection {
    using Simulation::Modifiers::Collections::DiplomaticCollection::DiplomaticCollection;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects& out) override;
    bool OnInitialize() override;

public:
    // XP2 declaration 0x239e0d0
    // XP2 declaration 0x239e140
    void Destruct();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x256b060
    static void Construct();
};

} // namespace GameEffects::Collections
