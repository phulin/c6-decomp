#pragma once

#include "c6/combat_strength.hpp"
#include "c6/diplomatic_collections.hpp"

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

#if 0 // XP2 scaffold
// GameEffects::Collections::PlayerCombat
public:
    // XP2 declaration 0x2462890
    PlayerCombat();
    // XP2 declaration 0x2341330
    // XP2 declaration 0x2341390
    virtual ~PlayerCombat();  // virtual slot 0
    // XP2 declaration 0x23413c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct UnitCombat final : CombatCollection {
    using CombatCollection::CombatCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects&) override;
    bool ObjectRelevant(const Object&) const;
    bool OnInitialize() override;
    void OnCombatProposed(const Object&);
private:
    combat::ParticipantID unit_{};

#if 0 // XP2 scaffold
// GameEffects::Collections::UnitCombat
public:
    // XP2 declaration 0x2467f50  stock constructor
    UnitCombat();
    // XP2 declaration 0x2343340
    // XP2 declaration 0x23433a0
    virtual ~UnitCombat();  // virtual slot 0
    // XP2 declaration 0x23433d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Collections::AllianceCombats
public:
    // XP2 declaration 0x25626c0
    AllianceCombats();
    // XP2 declaration 0x2399710
    // XP2 declaration 0x2399780
    virtual ~AllianceCombats();  // virtual slot 0
    // XP2 declaration 0x23997b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct EmergencyCombats final : CombatCollection {
    using CombatCollection::CombatCollection;
    static std::string_view GetTypeName();
    bool GetItems(Objects&) override;
    bool ObjectRelevant(const Object&) const;
    bool OnInitialize() override;
    void OnCombatProposed(const Object&);

#if 0 // XP2 scaffold
// GameEffects::Collections::EmergencyCombats
public:
    // XP2 declaration 0x25683d0
    EmergencyCombats();
    // XP2 declaration 0x239c240
    // XP2 declaration 0x239c2b0
    virtual ~EmergencyCombats();  // virtual slot 0
    // XP2 declaration 0x239c2e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::modifiers::collections
