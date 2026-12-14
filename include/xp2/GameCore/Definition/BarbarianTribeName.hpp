#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class BarbarianTribeName : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21ea170
    void SetRaidingBehaviorTree(const char * raidingBehaviorTree);
    // XP2 declaration 0x21ea1d0
    void SetScoutingBehaviorTree(const char * scoutingBehaviorTree);
    // XP2 declaration 0x21ea230
    void SetTribeDisplayName(const char * tribeDisplayName);
    // XP2 declaration 0x21ea250
    void SetTribeNameType(const char * tribeNameType);
    // XP2 declaration 0x21ea290
    void SetTribeType(const char * tribeType);
    // XP2 declaration 0x2222570
    BarbarianTribeName();
    // XP2 declaration 0x2222660
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2222670
    // DWARF: void SetNumMilitary(const GameCore::Optional<int> & numMilitary);
    void SetNumMilitary(const xp2::Type<"GameCore::Optional<int>"> & numMilitary);
    // XP2 declaration 0x22226a0
    // DWARF: void SetNumScouts(const GameCore::Optional<int> & numScouts);
    void SetNumScouts(const xp2::Type<"GameCore::Optional<int>"> & numScouts);
    // XP2 declaration 0x22226b0
    // DWARF: void SetPercentRangedUnits(const GameCore::Optional<int> & percentRangedUnits);
    void SetPercentRangedUnits(const xp2::Type<"GameCore::Optional<int>"> & percentRangedUnits);
    // XP2 declaration 0x22226c0
    // DWARF: void SetRaidingBoldness(const GameCore::Optional<int> & raidingBoldness);
    void SetRaidingBoldness(const xp2::Type<"GameCore::Optional<int>"> & raidingBoldness);
    // XP2 declaration 0x22226d0
    // DWARF: void SetTurnsToWarriorSpawn(const GameCore::Optional<int> & turnsToWarriorSpawn);
    void SetTurnsToWarriorSpawn(const xp2::Type<"GameCore::Optional<int>"> & turnsToWarriorSpawn);
    // XP2 declaration 0x2278930
    // XP2 declaration 0x2278990
    virtual ~BarbarianTribeName();
    // XP2 declaration 0x2283840
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2283b60
    void SetAttackCollection(GameCore::Definition::BarbarianAttackForceReferenceCollection && attackCollection);
    // XP2 declaration 0x2283be0
    void SetTribeTypeReference(const GameCore::Definition::BarbarianTribe * tribeTypeReference);
    // XP2 declaration 0x22add50
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22ae280
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231ae20
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231ae50
    const char * GetTypeName() const;
    // XP2 declaration 0x2829460
    const char * GetTribeNameType() const;
    // XP2 declaration 0x2829760
    const char * GetScoutingBehaviorTree() const;
    // XP2 declaration 0x28298f0
    const char * GetRaidingBehaviorTree() const;
    // XP2 declaration 0x2829950
    const GameCore::Definition::BarbarianAttackForceReferenceCollection & GetAttackCollection() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_TribeNameTypeHash;  // 0x18
    xp2::Type<"GameCore::Optional<int>"> m_NumMilitary;  // 0x1c
    xp2::Type<"GameCore::Optional<int>"> m_NumScouts;  // 0x24
    xp2::Type<"GameCore::Optional<int>"> m_PercentRangedUnits;  // 0x2c
    xp2::Type<"GameCore::Optional<int>"> m_RaidingBoldness;  // 0x34
    xp2::Type<"GameCore::Optional<int>"> m_TurnsToWarriorSpawn;  // 0x3c
    String::Basic m_TribeDisplayName;  // 0x48
    String::Basic m_TribeNameType;  // 0x50
    String::Basic m_TribeType;  // 0x58
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_RaidingBehaviorTree;  // 0x60
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ScoutingBehaviorTree;  // 0x70
    GameCore::Definition::BarbarianAttackForceReferenceCollection m_AttackCollection;  // 0x80
    const GameCore::Definition::BarbarianTribe * m_TribeTypeReference;  // 0x98
};

} // namespace xp2::GameCore::Definition
