#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class BarbarianTribeName : public IProperties {
public:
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

#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianTribeName
    // XP2 declaration 0x2222570
    BarbarianTribeName();
    // XP2 declaration 0x2278930
    // XP2 declaration 0x2278990
    virtual ~BarbarianTribeName();  // virtual slot 0
    // No separate body
    BarbarianTribeName(const GameCore::Definition::BarbarianTribeName &);
    // No separate body
    BarbarianTribeName(GameCore::Definition::BarbarianTribeName &&);
    // No separate body
    GameCore::Definition::BarbarianTribeName & operator=(const GameCore::Definition::BarbarianTribeName &);
    // No separate body
    GameCore::Definition::BarbarianTribeName & operator=(GameCore::Definition::BarbarianTribeName &&);
    // XP2 declaration 0x2283840
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2222660
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22add50
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22ae280
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231ae50
    const char * GetTypeName() const;
    // XP2 declaration 0x2222670
    void SetNumMilitary(const GameCore::Optional<int> & numMilitary);
    // XP2 declaration 0x22226a0
    void SetNumScouts(const GameCore::Optional<int> & numScouts);
    // XP2 declaration 0x22226b0
    void SetPercentRangedUnits(const GameCore::Optional<int> & percentRangedUnits);
    // XP2 declaration 0x28298f0
    const char * GetRaidingBehaviorTree() const;
    // XP2 declaration 0x21ea170
    void SetRaidingBehaviorTree(const char * raidingBehaviorTree);
    // XP2 declaration 0x22226c0
    void SetRaidingBoldness(const GameCore::Optional<int> & raidingBoldness);
    // XP2 declaration 0x2829760
    const char * GetScoutingBehaviorTree() const;
    // XP2 declaration 0x21ea1d0
    void SetScoutingBehaviorTree(const char * scoutingBehaviorTree);
    // XP2 declaration 0x21ea230
    void SetTribeDisplayName(const char * tribeDisplayName);
    // XP2 declaration 0x2829460
    const char * GetTribeNameType() const;
    // No separate body
    uint32 GetTribeNameTypeHash() const;
    // XP2 declaration 0x21ea250
    void SetTribeNameType(const char * tribeNameType);
    // No separate body
    const char * GetTribeType() const;
    // XP2 declaration 0x21ea290
    void SetTribeType(const char * tribeType);
    // XP2 declaration 0x22226d0
    void SetTurnsToWarriorSpawn(const GameCore::Optional<int> & turnsToWarriorSpawn);
    // XP2 declaration 0x2829950
    const GameCore::Definition::BarbarianAttackForceReferenceCollection & GetAttackCollection() const;
    // XP2 declaration 0x2283b60
    void SetAttackCollection(GameCore::Definition::BarbarianAttackForceReferenceCollection && attackCollection);
    // XP2 declaration 0x2283be0
    void SetTribeTypeReference(const GameCore::Definition::BarbarianTribe * tribeTypeReference);
    // XP2 declaration 0x231ae20
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_TribeNameTypeHash;  // offset 0x18
    String::Basic m_TribeNameType;  // offset 0x50
    String::Basic m_TribeType;  // offset 0x58
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_RaidingBehaviorTree;  // offset 0x60
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_ScoutingBehaviorTree;  // offset 0x70
    GameCore::Definition::BarbarianAttackForceReferenceCollection m_AttackCollection;  // offset 0x80
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianTribeNameAttackCollectionPropertyBuilder
namespace GameCore::Definition {
class BarbarianTribeNameAttackCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BarbarianTribeNameAttackCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce> > {
public:
    // XP2 declaration 0x2283b20
    static const char * GetPropertySql();
    // XP2 declaration 0x2283b50
    static void AssignProperty(GameCore::Definition::BarbarianTribeName * barbarianTribeName, GameCore::Definition::BarbarianAttackForceReferenceCollection && attackCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianTribeNameCollectionBuilder
namespace GameCore::Definition {
class BarbarianTribeNameCollectionBuilder {
public:
    // XP2 declaration 0x21ea2b0
    static GameCore::Definition::BarbarianTribeName * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ea5f0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ea600
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianTribeNameTribeTypeReferencePropertyBuilder
namespace GameCore::Definition {
class BarbarianTribeNameTribeTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BarbarianTribeNameTribeTypeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2283b70
    static const char * GetPropertySql();
    // XP2 declaration 0x2283bd0
    static void AssignProperty(GameCore::Definition::BarbarianTribeName * barbarianTribeName, const GameCore::Definition::BarbarianTribe * tribeTypeReference);
};
}
#endif // XP2 scaffold
