#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/Collections/Diplomatic.hpp"

namespace Simulation::Modifiers::Collections {

struct CombatRoster {
    DiplomaticRoster& groups;
    GameEffects::CombatProposals& proposals;
    std::function<const Combat::MeleeUnit*(const Object&)> unit{};
    [[nodiscard]] std::optional<CollectionFactory> Factory(std::uint32_t type, std::string_view name);
};

class CombatCollection : public DiplomaticCollection {
public:
    explicit CombatCollection(CombatRoster& roster) : DiplomaticCollection(roster.groups), roster_(roster) {}
protected:
    CombatRoster& roster_;
    GameEffects::CombatProposals* proposals_ = nullptr;
};

}

namespace GameEffects::Collections {

struct PlayerCombat final : Simulation::Modifiers::Collections::CombatCollection {
    using Simulation::Modifiers::Collections::CombatCollection::CombatCollection;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects&) override;
    bool ObjectRelevant(const Simulation::Modifiers::Object&) const;
    bool OnInitialize() override;
    void OnCombatProposed(const Simulation::Modifiers::Object&);
private:
    Simulation::Modifiers::Id player_ = -1;

public:
    // XP2 declaration 0x2341330
    // XP2 declaration 0x2341390
    void Destruct();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2462890
    static void Construct();
};

struct UnitCombat final : Simulation::Modifiers::Collections::CombatCollection {
    // Linux XP2 RVA 0x2467f50
    explicit UnitCombat(Simulation::Modifiers::Collections::CombatRoster& roster) : Simulation::Modifiers::Collections::CombatCollection(roster) {}
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects&) override;
    bool ObjectRelevant(const Simulation::Modifiers::Object&) const;
    bool OnInitialize() override;
    void OnCombatProposed(const Simulation::Modifiers::Object&);
private:
    Simulation::Combat::ParticipantID unit_{};

public:
    // XP2 declaration 0x2343340
    // XP2 declaration 0x23433a0
    void Destruct();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

struct AllianceCombats final : Simulation::Modifiers::Collections::CombatCollection {
    explicit AllianceCombats(Simulation::Modifiers::Collections::CombatRoster&);
    AllianceCombats(const AllianceCombats&) = delete;
    AllianceCombats& operator=(const AllianceCombats&) = delete;
    ~AllianceCombats() override;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects&) override;
    bool ObjectRelevant(const Simulation::Modifiers::Object&) const;
    bool OnInitialize() override;
    void OnCombatProposed(const Simulation::Modifiers::Object&);
private:
    Simulation::Modifiers::Id m_PlayerA = 0, m_PlayerB = 0;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

struct EmergencyCombats final : SimpleCollection {
    explicit EmergencyCombats(Simulation::Modifiers::Collections::CombatRoster&);
    ~EmergencyCombats() override;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects&) override;
    bool ObjectRelevant(const Simulation::Modifiers::Object&) const;
    bool OnInitialize() override;
    void OnCombatProposed(const Simulation::Modifiers::Object&);
    static void GetTypeInfo(GameEffects::TypeInfo & info);

private:
    void Disconnect();
    Simulation::Modifiers::Collections::CombatRoster& roster_;
    GameEffects::CombatProposals* m_CombatProposals = nullptr;
    GameCore::Message::Handle m_CombatProposalAdded;
    GameCore::Message::Handle m_CombatProposalRemoved;
};

} // namespace GameEffects::Collections
