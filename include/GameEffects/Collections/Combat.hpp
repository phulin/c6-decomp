#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Player/UnitID.hpp"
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

struct PlayerCombat final : SimpleCollection {
    explicit PlayerCombat(Simulation::Modifiers::Collections::CombatRoster&);
    ~PlayerCombat() override;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects&) override;
    bool ObjectRelevant(const Simulation::Modifiers::Object&) const;
    bool OnInitialize() override;
    void OnCombatProposed(const Simulation::Modifiers::Object&);
    static void GetTypeInfo(GameEffects::TypeInfo & info);

private:
    Simulation::Modifiers::Collections::CombatRoster& roster_;
    GameEffects::CombatProposals* m_CombatProposals = nullptr;
    GameCore::PlayerTypes m_PlayerId{};
    GameCore::Message::Handle m_CombatProposalAdded;
};

struct UnitCombat final : SimpleCollection {
    explicit UnitCombat(Simulation::Modifiers::Collections::CombatRoster&);
    ~UnitCombat() override;
    static std::string_view GetTypeName();
    bool GetItems(Simulation::Modifiers::Objects&) override;
    bool ObjectRelevant(const Simulation::Modifiers::Object&) const;
    bool OnInitialize() override;
    void OnCombatProposed(const Simulation::Modifiers::Object&);
    static void GetTypeInfo(GameEffects::TypeInfo & info);

private:
    Simulation::Modifiers::Collections::CombatRoster& roster_;
    GameEffects::CombatProposals* m_CombatProposals = nullptr;
    GameCore::Player::UnitID m_UnitId;
    GameCore::Message::Handle m_CombatProposalAdded;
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
