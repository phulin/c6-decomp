#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class BarbarianTribe : public GameCore::Definition::IProperties {
public:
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
    BarbarianTribe();
    // XP2 declaration 0x2222100
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2222110
    void SetCityAttackBoldness(int32_t cityAttackBoldness);
    // XP2 declaration 0x2222120
    void SetIsIsCoastal(bool isCoastal);
    // XP2 declaration 0x2222140
    void SetPercentRangedUnits(int32_t percentRangedUnits);
    // XP2 declaration 0x2222150
    void SetRaidingBoldness(int32_t raidingBoldness);
    // XP2 declaration 0x2222160
    void SetResourceRange(int32_t resourceRange);
    // XP2 declaration 0x2222170
    void SetTurnsToWarriorSpawn(int32_t turnsToWarriorSpawn);
    // XP2 declaration 0x2278790
    // XP2 declaration 0x2278840
    virtual ~BarbarianTribe();
    // XP2 declaration 0x22833a0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2283670
    void SetAttackCollection(GameCore::Definition::BarbarianAttackForceReferenceCollection && attackCollection);
    // XP2 declaration 0x2283790
    void SetRequiredResourceReference(const GameCore::Definition::Resource * requiredResourceReference);
    // XP2 declaration 0x2283a80
    void SetTribeNames(GameCore::Definition::BarbarianTribeNameReferenceCollection && tribeNames);
    // XP2 declaration 0x22ac0f0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22ac620
    uint32_t GetTypeHash() const;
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
    // XP2 declaration 0x28299b0
    const GameCore::Definition::BarbarianAttackForceReferenceCollection & GetAttackCollection() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_TribeTypeHash;  // 0x18
    int32_t m_CityAttackBoldness;  // 0x1c
    int32_t m_PercentRangedUnits;  // 0x20
    int32_t m_RaidingBoldness;  // 0x24
    int32_t m_ResourceRange;  // 0x28
    int32_t m_TurnsToWarriorSpawn;  // 0x2c
    String::Basic m_CityAttackOperation;  // 0x30
    String::Basic m_DefenderTag;  // 0x38
    String::Basic m_MeleeTag;  // 0x40
    String::Basic m_RaidingBehaviorTree;  // 0x48
    String::Basic m_RangedTag;  // 0x50
    String::Basic m_ScoutingBehaviorTree;  // 0x58
    String::Basic m_ScoutTag;  // 0x60
    String::Basic m_SiegeTag;  // 0x68
    String::Basic m_TribeType;  // 0x70
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Name;  // 0x78
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_RequiredResource;  // 0x88
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_SupportTag;  // 0x98
    bool m_IsCoastal;  // 0xa8
    GameCore::Definition::BarbarianAttackForceReferenceCollection m_AttackCollection;  // 0xb0
    const GameCore::Definition::Resource * m_RequiredResourceReference;  // 0xc8
    GameCore::Definition::BarbarianTribeNameReferenceCollection m_TribeNames;  // 0xd0
};

} // namespace xp2::GameCore::Definition
