#pragma once

#include "c6/religion/combat_strength.hpp"
#include "c6/modifiers/collections/diplomatic.hpp"

namespace c6::modifiers::collections {

struct CombatRoster {
    DiplomaticRoster& groups;
    combat::CombatProposals& proposals;
    std::function<const combat::MeleeUnit*(const Object&)> unit{};
    [[nodiscard]] std::optional<CollectionFactory> Factory(std::uint32_t type, std::string_view name);
};

class CombatCollection : public DiplomaticCollection {
public:
    explicit CombatCollection(CombatRoster& roster) : DiplomaticCollection(roster.groups), roster_(roster) {}
protected:
    CombatRoster& roster_;
    combat::CombatProposals* proposals_ = nullptr;
};

struct PlayerCombat final : CombatCollection {
    using CombatCollection::CombatCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects&) override;
    bool ObjectRelevant(const Object&) const;
    bool OnInitialize() override;
    void OnCombatProposed(const Object&);
private:
    Id player_ = -1;

};

struct UnitCombat final : CombatCollection {
    // Linux XP2 RVA 0x2467f50
    explicit UnitCombat(CombatRoster& roster) : CombatCollection(roster) {}
    static std::string_view GetTypeName();
    bool GetItems(Objects&) override;
    bool ObjectRelevant(const Object&) const;
    bool OnInitialize() override;
    void OnCombatProposed(const Object&);
private:
    combat::ParticipantID unit_{};

};

struct AllianceCombats final : CombatCollection {
    using CombatCollection::CombatCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects&) override;
    bool ObjectRelevant(const Object&) const;
    bool OnInitialize() override;
    void OnCombatProposed(const Object&);
private:
    AllianceReference pair_{};

};

struct EmergencyCombats final : CombatCollection {
    using CombatCollection::CombatCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects&) override;
    bool ObjectRelevant(const Object&) const;
    bool OnInitialize() override;
    void OnCombatProposed(const Object&);

};

} // namespace c6::modifiers::collections
