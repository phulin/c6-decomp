#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class BarbarianTribe : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    BarbarianAttackForceReferenceCollection m_AttackCollection{};

    // Linux XP2 RVA 0x22833a0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2222100
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22ac0f0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22ac620
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_TribeTypeHash; }
    // Linux XP2 RVA 0x2222110
    void SetCityAttackBoldness(std::int32_t cityAttackBoldness) { m_CityAttackBoldness = cityAttackBoldness; }
    // Linux XP2 RVA 0x2222120
    void SetIsIsCoastal(bool isCoastal) { m_IsCoastal = isCoastal; }
    // Linux XP2 RVA 0x2222140
    void SetPercentRangedUnits(std::int32_t percentRangedUnits) { m_PercentRangedUnits = percentRangedUnits; }
    // Linux XP2 RVA 0x2222150
    void SetRaidingBoldness(std::int32_t raidingBoldness) { m_RaidingBoldness = raidingBoldness; }
    // Linux XP2 RVA 0x2222160
    void SetResourceRange(std::int32_t resourceRange) { m_ResourceRange = resourceRange; }
    // Linux XP2 RVA 0x2222170
    void SetTurnsToWarriorSpawn(std::int32_t turnsToWarriorSpawn) { m_TurnsToWarriorSpawn = turnsToWarriorSpawn; }
    // Linux XP2 RVA 0x28299b0
    [[nodiscard]] const BarbarianAttackForceReferenceCollection& GetAttackCollection() const { return m_AttackCollection; }
    // Linux XP2 RVA 0x2283670
    void SetAttackCollection(BarbarianAttackForceReferenceCollection&& attackCollection) { m_AttackCollection = std::move(attackCollection); }
    // Linux XP2 RVA 0x2283790
    void SetRequiredResourceReference(const Resource* requiredResourceReference) { m_RequiredResourceReference = requiredResourceReference; }
    // Linux XP2 RVA 0x2283a80
    void SetTribeNames(BarbarianTribeNameReferenceCollection&& tribeNames) { m_TribeNames = std::move(tribeNames); }

    std::string m_DefenderTag{};
    std::string m_MeleeTag{};
    std::string m_RangedTag{};
    std::string m_ScoutTag{};
    std::string m_SiegeTag{};
    std::optional<std::string> m_SupportTag{};
    bool m_IsCoastal{};
    const Resource* m_RequiredResourceReference{};
    DefinitionReferenceCollection<BarbarianTribeName> m_TribeNames{};

    // Linux XP2 RVA 0x263d460
    [[nodiscard]] const char* GetDefenderTag() const { return m_DefenderTag.c_str(); }
    // Linux XP2 RVA 0x263d430
    [[nodiscard]] const char* GetMeleeTag() const { return m_MeleeTag.c_str(); }
    // Linux XP2 RVA 0x263d440
    [[nodiscard]] const char* GetRangedTag() const { return m_RangedTag.c_str(); }
    // Linux XP2 RVA 0x2832cc0
    [[nodiscard]] const Resource* GetRequiredResourceReference() const { return m_RequiredResourceReference; }
    // Linux XP2 RVA 0x263d450
    [[nodiscard]] const char* GetScoutTag() const { return m_ScoutTag.c_str(); }
    // Linux XP2 RVA 0x263d470
    [[nodiscard]] const char* GetSiegeTag() const { return m_SiegeTag.c_str(); }
    // Linux XP2 RVA 0x263d480
    [[nodiscard]] const char* GetSupportTag() const { return m_SupportTag ? m_SupportTag->c_str() : nullptr; }
    // Linux XP2 RVA 0x2832fc0
    [[nodiscard]] const DefinitionReferenceCollection<BarbarianTribeName>& GetTribeNames() const { return m_TribeNames; }
    // Linux XP2 RVA 0x263cfa0
    [[nodiscard]] bool IsIsCoastal() const { return m_IsCoastal; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_TribeTypeHash{};
    std::int32_t m_CityAttackBoldness{};
    std::int32_t m_PercentRangedUnits{};
    std::int32_t m_RaidingBoldness{};
    std::int32_t m_ResourceRange{};
    std::int32_t m_TurnsToWarriorSpawn{};

    // Linux XP2 RVA 0x2829580
    [[nodiscard]] std::int32_t GetCityAttackBoldness() const { return m_CityAttackBoldness; }
    // Linux XP2 RVA 0x263cf60
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2829450
    [[nodiscard]] std::int32_t GetPercentRangedUnits() const { return m_PercentRangedUnits; }
    // Linux XP2 RVA 0x2829600
    [[nodiscard]] std::int32_t GetRaidingBoldness() const { return m_RaidingBoldness; }
    // Linux XP2 RVA 0x2832cd0
    [[nodiscard]] std::int32_t GetResourceRange() const { return m_ResourceRange; }
    // Linux XP2 RVA 0x28298c0
    [[nodiscard]] std::uint32_t GetTribeTypeHash() const { return m_TribeTypeHash; }
    // Linux XP2 RVA 0x28299c0
    [[nodiscard]] std::int32_t GetTurnsToWarriorSpawn() const { return m_TurnsToWarriorSpawn; }

    // XP2 declaration 0x21e9990
    void SetCityAttackOperation(const char * cityAttackOperation);
    // XP2 declaration 0x21e99b0
    void SetDefenderTag(const char * defenderTag);
    // XP2 declaration 0x21e99d0
    void SetMeleeTag(const char * meleeTag);
    // XP2 declaration 0x21e99f0
    void SetName(const char * name);
    // XP2 declaration 0x21e9a50
    void SetRaidingBehaviorTree(const char * raidingBehaviorTree);
    // XP2 declaration 0x21e9a70
    void SetRangedTag(const char * rangedTag);
    // XP2 declaration 0x21e9a90
    void SetRequiredResource(const char * requiredResource);
    // XP2 declaration 0x21e9b00
    void SetScoutingBehaviorTree(const char * scoutingBehaviorTree);
    // XP2 declaration 0x21e9b20
    void SetScoutTag(const char * scoutTag);
    // XP2 declaration 0x21e9b40
    void SetSiegeTag(const char * siegeTag);
    // XP2 declaration 0x21e9b60
    void SetSupportTag(const char * supportTag);
    // XP2 declaration 0x21e9bd0
    void SetTribeType(const char * tribeType);
    // XP2 declaration 0x2221f40
    static void Construct();
    // XP2 declaration 0x2278790
    // XP2 declaration 0x2278840
    void Destruct();
    // XP2 declaration 0x231ad00
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231ad30
    const char * GetTypeName() const;
    // XP2 declaration 0x2829790
    const char * GetScoutingBehaviorTree() const;
    // XP2 declaration 0x2829920
    const char * GetRaidingBehaviorTree() const;
    // XP2 declaration 0x2829940
    const char * GetCityAttackOperation() const;
};
}
