#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class BarbarianTribeName : public IProperties {
public:
    std::optional<std::string> m_RaidingBehaviorTree{};
    std::optional<std::string> m_ScoutingBehaviorTree{};
    std::string m_TribeNameType{};
    std::string m_TribeType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_TribeNameTypeHash{};
    BarbarianAttackForceReferenceCollection m_AttackCollection{};

    // Linux XP2 RVA 0x2283840
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2222660
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22add50
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22ae280
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_TribeNameTypeHash; }
    // Linux XP2 RVA 0x2222670
    void SetNumMilitary(const std::optional<std::int32_t>& numMilitary) { m_NumMilitary = numMilitary; }
    // Linux XP2 RVA 0x22226a0
    void SetNumScouts(const std::optional<std::int32_t>& numScouts) { m_NumScouts = numScouts; }
    // Linux XP2 RVA 0x22226b0
    void SetPercentRangedUnits(const std::optional<std::int32_t>& percentRangedUnits) { m_PercentRangedUnits = percentRangedUnits; }
    // Linux XP2 RVA 0x22226c0
    void SetRaidingBoldness(const std::optional<std::int32_t>& raidingBoldness) { m_RaidingBoldness = raidingBoldness; }
    // Linux XP2 RVA 0x22226d0
    void SetTurnsToWarriorSpawn(const std::optional<std::int32_t>& turnsToWarriorSpawn) { m_TurnsToWarriorSpawn = turnsToWarriorSpawn; }
    // Linux XP2 RVA 0x2829950
    [[nodiscard]] const BarbarianAttackForceReferenceCollection& GetAttackCollection() const { return m_AttackCollection; }
    // Linux XP2 RVA 0x2283b60
    void SetAttackCollection(BarbarianAttackForceReferenceCollection&& attackCollection) { m_AttackCollection = std::move(attackCollection); }
    // Linux XP2 RVA 0x2283be0
    void SetTribeTypeReference(const BarbarianTribe* tribeTypeReference) { m_TribeTypeReference = tribeTypeReference; }

    std::optional<std::int32_t> m_NumMilitary{};
    std::optional<std::int32_t> m_NumScouts{};
    std::optional<std::int32_t> m_PercentRangedUnits{};
    std::optional<std::int32_t> m_RaidingBoldness{};
    std::optional<std::int32_t> m_TurnsToWarriorSpawn{};
    std::string m_TribeDisplayName{};
    const BarbarianTribe* m_TribeTypeReference{};

    // Linux XP2 RVA 0x28293f0
    [[nodiscard]] std::optional<std::int32_t> GetNumMilitary() const { return m_NumMilitary; }
    // Linux XP2 RVA 0x28293d0
    [[nodiscard]] std::optional<std::int32_t> GetNumScouts() const { return m_NumScouts; }
    // Linux XP2 RVA 0x2829430
    [[nodiscard]] std::optional<std::int32_t> GetPercentRangedUnits() const { return m_PercentRangedUnits; }
    // Linux XP2 RVA 0x28295e0
    [[nodiscard]] std::optional<std::int32_t> GetRaidingBoldness() const { return m_RaidingBoldness; }
    // Linux XP2 RVA 0x263da70
    [[nodiscard]] const char* GetTribeDisplayName() const { return m_TribeDisplayName.c_str(); }
    // Linux XP2 RVA 0x26b3290
    [[nodiscard]] const BarbarianTribe* GetTribeTypeReference() const { return m_TribeTypeReference; }
    // Linux XP2 RVA 0x2829410
    [[nodiscard]] std::optional<std::int32_t> GetTurnsToWarriorSpawn() const { return m_TurnsToWarriorSpawn; }

    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x282a3b0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }

    void SetRaidingBehaviorTree(const char * raidingBehaviorTree);
    void SetScoutingBehaviorTree(const char * scoutingBehaviorTree);
    void SetTribeDisplayName(const char * tribeDisplayName);
    void SetTribeNameType(const char * tribeNameType);
    void SetTribeType(const char * tribeType);
    // XP2 declaration 0x2222570
    static void Construct();
    // XP2 declaration 0x2278930
    // XP2 declaration 0x2278990
    void Destruct();
    // XP2 declaration 0x231ae20
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
    const char * GetTribeNameType() const;
    const char * GetScoutingBehaviorTree() const;
    const char * GetRaidingBehaviorTree() const;
};
}
