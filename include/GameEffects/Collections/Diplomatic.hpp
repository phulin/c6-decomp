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
    const GameCore::Emergency::Instance* Event(const Object&) const;
    GameCore::Emergency::Instance* EditEvent(const Object&) const;
    void OnRelationSignal(Diplomacy::RelationSignal, Id first, Id second, Id value);
    [[nodiscard]] std::optional<CollectionFactory> Factory(std::uint32_t type, std::string_view name);
};

class DiplomaticCollection : public RosterCollection {
public:
    explicit DiplomaticCollection(DiplomaticRoster& groups)
        : RosterCollection(groups.roster), groups_(groups) {}
protected:
    DiplomaticRoster& groups_;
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

struct EmergencyCapitalCities final : SimpleCollection {
    explicit EmergencyCapitalCities(Simulation::Modifiers::Collections::DiplomaticRoster&);
    ~EmergencyCapitalCities() override;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects& out) override;
    bool OnInitialize() override;
    void OnPlayerCapitalCityChanged();
    void OnPlayerRemovedFromGame();
    static void GetTypeInfo(GameEffects::TypeInfo & info);

private:
    void Disconnect();
    Simulation::Modifiers::Collections::DiplomaticRoster& groups_;
    GameCore::Message::Handle m_PlayerCapitalCityChangedEventHandle;
    GameCore::Message::Handle m_PlayerRemovedFromGameEventHandle;
};

struct EmergencyCities final : SimpleCollection {
    explicit EmergencyCities(Simulation::Modifiers::Collections::DiplomaticRoster&);
    ~EmergencyCities() override;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects& out) override;
    bool OnInitialize() override;
    void OnCityBuilt(const Simulation::Modifiers::Collections::City* row);
    bool ObjectRelevant(const Simulation::Modifiers::Collections::City* row) const;
    void OnCityDestroyed(const Simulation::Modifiers::Collections::City* row);
    static void GetTypeInfo(GameEffects::TypeInfo & info);

private:
    void Disconnect();
    Simulation::Modifiers::Collections::DiplomaticRoster& groups_;
    GameCore::Message::Handle m_OnCityBuiltEventHandle;
    GameCore::Message::Handle m_OnCityDestroyedEventHandle;
};

struct EmergencyDistricts final : SimpleCollection {
    explicit EmergencyDistricts(Simulation::Modifiers::Collections::DiplomaticRoster&);
    ~EmergencyDistricts() override;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects& out) override;
    bool OnInitialize() override;
    void OnDistrictBuilt(const Simulation::Modifiers::Collections::District* row);
    bool ObjectRelevant(const Simulation::Modifiers::Collections::District* row) const;
    void OnDistrictDestroyed(const Simulation::Modifiers::Collections::District* row);
    static void GetTypeInfo(GameEffects::TypeInfo & info);

private:
    void Disconnect();
    Simulation::Modifiers::Collections::DiplomaticRoster& groups_;
    GameCore::Message::Handle m_OnDistrictBuiltEventHandle;
    GameCore::Message::Handle m_OnDistrictDestroyedEventHandle;
};

struct EmergencyPlayers final : SimpleCollection {
    explicit EmergencyPlayers(Simulation::Modifiers::Collections::DiplomaticRoster&);
    ~EmergencyPlayers() override;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects& out) override;
    bool OnInitialize() override;
    void OnPlayerRemovedFromOrAddedToGame(const Simulation::Modifiers::Collections::Player& player);
    static void GetTypeInfo(GameEffects::TypeInfo & info);

private:
    void Disconnect();
    Simulation::Modifiers::Collections::DiplomaticRoster& groups_;
    GameCore::Message::Handle m_OnPlayerAddedToGameEventHandle;
    GameCore::Message::Handle m_OnPlayerRemovedFromGameEventHandle;
};

struct EmergencyUnits final : SimpleCollection {
    explicit EmergencyUnits(Simulation::Modifiers::Collections::DiplomaticRoster&);
    ~EmergencyUnits() override;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects& out) override;
    bool OnInitialize() override;
    void OnUnitCreated(const Simulation::Modifiers::Collections::Unit& u);
    void OnUnitDestroyed(const Simulation::Modifiers::Collections::Unit& u);
    static void GetTypeInfo(GameEffects::TypeInfo & info);

private:
    void Disconnect();
    Simulation::Modifiers::Collections::DiplomaticRoster& groups_;
    GameCore::Message::Handle m_OnUnitCreatedEventHandle;
    GameCore::Message::Handle m_OnUnitDestroyedEventHandle;
};

struct PlayerAlliances final : SimpleCollection {
    explicit PlayerAlliances(Simulation::Modifiers::Collections::DiplomaticRoster&);
    ~PlayerAlliances() override;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects& out) override;
    bool OnInitialize() override;
    static void GetTypeInfo(GameEffects::TypeInfo & info);

private:
    void Disconnect();
    Simulation::Modifiers::Collections::DiplomaticRoster& groups_;
    GameCore::Message::Handle OnAllianceDeclaredHandle;
    GameCore::Message::Handle OnAllianceEndedHandle;
};

} // namespace GameEffects::Collections
