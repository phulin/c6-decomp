#pragma once

#include "xp2/types.hpp"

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

public:
    // XP2 declaration 0x2341330
    // XP2 declaration 0x2341390
    void Destruct();
    // XP2 declaration 0x23413c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2462890
    static void Construct();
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

public:
    // XP2 declaration 0x2343340
    // XP2 declaration 0x23433a0
    void Destruct();
    // XP2 declaration 0x23433d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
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

public:
    // XP2 declaration 0x2399710
    // XP2 declaration 0x2399780
    void Destruct();
    // XP2 declaration 0x23997b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25626c0
    static void Construct();
};

struct EmergencyCombats final : CombatCollection {
    using CombatCollection::CombatCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects&) override;
    bool ObjectRelevant(const Object&) const;
    bool OnInitialize() override;
    void OnCombatProposed(const Object&);

public:
    // XP2 declaration 0x239c240
    // XP2 declaration 0x239c2b0
    void Destruct();
    // XP2 declaration 0x239c2e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25683d0
    static void Construct();
};

} // namespace c6::modifiers::collections
