#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class BarbarianTribe : public IProperties {
public:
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

#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianTribe
    // XP2 declaration 0x2221f40
    BarbarianTribe();
    // XP2 declaration 0x2278790
    // XP2 declaration 0x2278840
    virtual ~BarbarianTribe();  // virtual slot 0
    // No separate body
    BarbarianTribe(const GameCore::Definition::BarbarianTribe &);
    // No separate body
    BarbarianTribe(GameCore::Definition::BarbarianTribe &&);
    // No separate body
    GameCore::Definition::BarbarianTribe & operator=(const GameCore::Definition::BarbarianTribe &);
    // No separate body
    GameCore::Definition::BarbarianTribe & operator=(GameCore::Definition::BarbarianTribe &&);
    // XP2 declaration 0x22833a0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2222100
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22ac0f0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22ac620
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231ad30
    const char * GetTypeName() const;
    // XP2 declaration 0x2222110
    void SetCityAttackBoldness(int32 cityAttackBoldness);
    // XP2 declaration 0x2829940
    const char * GetCityAttackOperation() const;
    // XP2 declaration 0x21e9990
    void SetCityAttackOperation(const char * cityAttackOperation);
    // XP2 declaration 0x21e99b0
    void SetDefenderTag(const char * defenderTag);
    // XP2 declaration 0x2222120
    void SetIsIsCoastal(bool isCoastal);
    // XP2 declaration 0x21e99d0
    void SetMeleeTag(const char * meleeTag);
    // No separate body
    const char * GetName() const;
    // XP2 declaration 0x21e99f0
    void SetName(const char * name);
    // XP2 declaration 0x2222140
    void SetPercentRangedUnits(int32 percentRangedUnits);
    // XP2 declaration 0x2829920
    const char * GetRaidingBehaviorTree() const;
    // XP2 declaration 0x21e9a50
    void SetRaidingBehaviorTree(const char * raidingBehaviorTree);
    // XP2 declaration 0x2222150
    void SetRaidingBoldness(int32 raidingBoldness);
    // XP2 declaration 0x21e9a70
    void SetRangedTag(const char * rangedTag);
    // No separate body
    const char * GetRequiredResource() const;
    // XP2 declaration 0x21e9a90
    void SetRequiredResource(const char * requiredResource);
    // XP2 declaration 0x2222160
    void SetResourceRange(int32 resourceRange);
    // XP2 declaration 0x2829790
    const char * GetScoutingBehaviorTree() const;
    // XP2 declaration 0x21e9b00
    void SetScoutingBehaviorTree(const char * scoutingBehaviorTree);
    // XP2 declaration 0x21e9b20
    void SetScoutTag(const char * scoutTag);
    // XP2 declaration 0x21e9b40
    void SetSiegeTag(const char * siegeTag);
    // XP2 declaration 0x21e9b60
    void SetSupportTag(const char * supportTag);
    // No separate body
    const char * GetTribeType() const;
    // XP2 declaration 0x21e9bd0
    void SetTribeType(const char * tribeType);
    // XP2 declaration 0x2222170
    void SetTurnsToWarriorSpawn(int32 turnsToWarriorSpawn);
    // XP2 declaration 0x28299b0
    const GameCore::Definition::BarbarianAttackForceReferenceCollection & GetAttackCollection() const;
    // XP2 declaration 0x2283670
    void SetAttackCollection(GameCore::Definition::BarbarianAttackForceReferenceCollection && attackCollection);
    // XP2 declaration 0x2283790
    void SetRequiredResourceReference(const GameCore::Definition::Resource * requiredResourceReference);
    // XP2 declaration 0x2283a80
    void SetTribeNames(GameCore::Definition::BarbarianTribeNameReferenceCollection && tribeNames);
    // XP2 declaration 0x231ad00
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    String::Basic m_CityAttackOperation;  // offset 0x30
    String::Basic m_RaidingBehaviorTree;  // offset 0x48
    String::Basic m_ScoutingBehaviorTree;  // offset 0x58
    String::Basic m_TribeType;  // offset 0x70
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Name;  // offset 0x78
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_RequiredResource;  // offset 0x88
    GameCore::Definition::BarbarianAttackForceReferenceCollection m_AttackCollection;  // offset 0xb0
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianTribeAttackCollectionPropertyBuilder
namespace GameCore::Definition {
class BarbarianTribeAttackCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BarbarianTribeAttackCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce> > {
public:
    // XP2 declaration 0x2283370
    static const char * GetPropertySql();
    // XP2 declaration 0x2283430
    static void AssignProperty(GameCore::Definition::BarbarianTribe * barbarianTribe, GameCore::Definition::BarbarianAttackForceReferenceCollection && attackCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianTribeCollectionBuilder
namespace GameCore::Definition {
class BarbarianTribeCollectionBuilder {
public:
    // XP2 declaration 0x21e9c10
    static GameCore::Definition::BarbarianTribe * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e9f20
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e9f30
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianTribeRequiredResourceReferencePropertyBuilder
namespace GameCore::Definition {
class BarbarianTribeRequiredResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BarbarianTribeRequiredResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2283710
    static const char * GetPropertySql();
    // XP2 declaration 0x2283770
    static void AssignProperty(GameCore::Definition::BarbarianTribe * barbarianTribe, const GameCore::Definition::Resource * requiredResourceReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianTribeTribeNamesPropertyBuilder
namespace GameCore::Definition {
class BarbarianTribeTribeNamesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BarbarianTribeTribeNamesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianTribeName> > {
public:
    // XP2 declaration 0x22837a0
    static const char * GetPropertySql();
    // XP2 declaration 0x2283830
    static void AssignProperty(GameCore::Definition::BarbarianTribe * barbarianTribe, GameCore::Definition::BarbarianTribeNameReferenceCollection && tribeNames);
};
}
#endif // XP2 scaffold
