#pragma once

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

};

struct AllianceDistricts final : DiplomaticCollection {
    using DiplomaticCollection::DiplomaticCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    void OnDistrictBuiltOrDestroyed(const District& d);

};

struct AlliancePlayers final : DiplomaticCollection {
    using DiplomaticCollection::DiplomaticCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    void OnPlayerRemovedFromOrAddedToGame(const Player& player);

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

};

struct AllianceUnits final : DiplomaticCollection {
    using DiplomaticCollection::DiplomaticCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    void OnUnitCreatedOrDestroyed();

};

struct EmergencyCapitalCities final : DiplomaticCollection {
    using DiplomaticCollection::DiplomaticCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    void OnPlayerCapitalCityChanged();
    void OnPlayerRemovedFromGame();

};

struct EmergencyCities final : DiplomaticCollection {
    using DiplomaticCollection::DiplomaticCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    void OnCityBuilt(const City* row);
    bool ObjectRelevant(const City* row) const;
    void OnCityDestroyed(const City* row);

};

struct EmergencyDistricts final : DiplomaticCollection {
    using DiplomaticCollection::DiplomaticCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    void OnDistrictBuilt(const District* row);
    bool ObjectRelevant(const District* row) const;
    void OnDistrictDestroyed(const District* row);

};

struct EmergencyPlayers final : DiplomaticCollection {
    using DiplomaticCollection::DiplomaticCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    void OnPlayerRemovedFromOrAddedToGame(const Player& player);

};

struct EmergencyUnits final : DiplomaticCollection {
    using DiplomaticCollection::DiplomaticCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;
    void OnUnitCreated(const Unit& u);
    void OnUnitDestroyed(const Unit& u);

};

struct PlayerAlliances final : DiplomaticCollection {
    using DiplomaticCollection::DiplomaticCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects& out) override;
    bool OnInitialize() override;

};

} // namespace c6::modifiers::collections
