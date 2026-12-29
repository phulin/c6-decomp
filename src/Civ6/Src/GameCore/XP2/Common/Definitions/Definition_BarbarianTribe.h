#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Resource; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class BarbarianTribe final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_TribeTypeHash;
    int32 m_CityAttackBoldness;
    int32 m_PercentRangedUnits;
    int32 m_RaidingBoldness;
    int32 m_ResourceRange;
    int32 m_TurnsToWarriorSpawn;
    ::String::Basic m_CityAttackOperation;
    ::String::Basic m_DefenderTag;
    ::String::Basic m_MeleeTag;
    ::String::Basic m_RaidingBehaviorTree;
    ::String::Basic m_RangedTag;
    ::String::Basic m_ScoutingBehaviorTree;
    ::String::Basic m_ScoutTag;
    ::String::Basic m_SiegeTag;
    ::String::Basic m_TribeType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Name;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_RequiredResource;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_SupportTag;
    bool m_IsCoastal : 1;
    GameCore::Definition::BarbarianAttackForceReferenceCollection m_AttackCollection;
    const GameCore::Definition::Resource * m_RequiredResourceReference;
    GameCore::Definition::BarbarianTribeNameReferenceCollection m_TribeNames;
public:
    // XP2 declaration 0x2221f40
    BarbarianTribe() = default;
    // XP2 declaration 0x2278790
    // XP2 declaration 0x2278840
    BarbarianTribe(const GameCore::Definition::BarbarianTribe &);
    BarbarianTribe(GameCore::Definition::BarbarianTribe &&);
    GameCore::Definition::BarbarianTribe & operator=(const GameCore::Definition::BarbarianTribe &);
    GameCore::Definition::BarbarianTribe & operator=(GameCore::Definition::BarbarianTribe &&);
    // XP2 declaration 0x22833a0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2222100
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x263cf60
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ac0f0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22ac620
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231ad30
    const char * GetTypeName() const;
    // XP2 declaration 0x2829580
    int32 GetCityAttackBoldness() const;
    // XP2 declaration 0x2222110
    void SetCityAttackBoldness(int32 cityAttackBoldness);
    // XP2 declaration 0x2829940
    const char * GetCityAttackOperation() const;
    // XP2 declaration 0x21e9990
    void SetCityAttackOperation(const char * cityAttackOperation);
    // XP2 declaration 0x263d460
    const char * GetDefenderTag() const;
    // XP2 declaration 0x21e99b0
    void SetDefenderTag(const char * defenderTag);
    // XP2 declaration 0x263cfa0
    bool IsIsCoastal() const;
    // XP2 declaration 0x2222120
    void SetIsIsCoastal(bool isCoastal);
    // XP2 declaration 0x263d430
    const char * GetMeleeTag() const;
    // XP2 declaration 0x21e99d0
    void SetMeleeTag(const char * meleeTag);
    const char * GetName() const;
    // XP2 declaration 0x21e99f0
    void SetName(const char * name);
    // XP2 declaration 0x2829450
    int32 GetPercentRangedUnits() const;
    // XP2 declaration 0x2222140
    void SetPercentRangedUnits(int32 percentRangedUnits);
    // XP2 declaration 0x2829920
    const char * GetRaidingBehaviorTree() const;
    // XP2 declaration 0x21e9a50
    void SetRaidingBehaviorTree(const char * raidingBehaviorTree);
    // XP2 declaration 0x2829600
    int32 GetRaidingBoldness() const;
    // XP2 declaration 0x2222150
    void SetRaidingBoldness(int32 raidingBoldness);
    // XP2 declaration 0x263d440
    const char * GetRangedTag() const;
    // XP2 declaration 0x21e9a70
    void SetRangedTag(const char * rangedTag);
    const char * GetRequiredResource() const;
    // XP2 declaration 0x21e9a90
    void SetRequiredResource(const char * requiredResource);
    // XP2 declaration 0x2832cd0
    int32 GetResourceRange() const;
    // XP2 declaration 0x2222160
    void SetResourceRange(int32 resourceRange);
    // XP2 declaration 0x2829790
    const char * GetScoutingBehaviorTree() const;
    // XP2 declaration 0x21e9b00
    void SetScoutingBehaviorTree(const char * scoutingBehaviorTree);
    // XP2 declaration 0x263d450
    const char * GetScoutTag() const;
    // XP2 declaration 0x21e9b20
    void SetScoutTag(const char * scoutTag);
    // XP2 declaration 0x263d470
    const char * GetSiegeTag() const;
    // XP2 declaration 0x21e9b40
    void SetSiegeTag(const char * siegeTag);
    // XP2 declaration 0x263d480
    const char * GetSupportTag() const;
    // XP2 declaration 0x21e9b60
    void SetSupportTag(const char * supportTag);
    const char * GetTribeType() const;
    // XP2 declaration 0x28298c0
    uint32 GetTribeTypeHash() const;
    // XP2 declaration 0x21e9bd0
    void SetTribeType(const char * tribeType);
    // XP2 declaration 0x28299c0
    int32 GetTurnsToWarriorSpawn() const;
    // XP2 declaration 0x2222170
    void SetTurnsToWarriorSpawn(int32 turnsToWarriorSpawn);
    // XP2 declaration 0x28299b0
    const GameCore::Definition::BarbarianAttackForceReferenceCollection & GetAttackCollection() const;
    // XP2 declaration 0x2283670
    void SetAttackCollection(GameCore::Definition::BarbarianAttackForceReferenceCollection && attackCollection);
    // XP2 declaration 0x2832cc0
    const GameCore::Definition::Resource * GetRequiredResourceReference() const;
    // XP2 declaration 0x2283790
    void SetRequiredResourceReference(const GameCore::Definition::Resource * requiredResourceReference);
    // XP2 declaration 0x2832fc0
    const GameCore::Definition::BarbarianTribeNameReferenceCollection & GetTribeNames() const;
    // XP2 declaration 0x2283a80
    void SetTribeNames(GameCore::Definition::BarbarianTribeNameReferenceCollection && tribeNames);
    // XP2 declaration 0x231ad00
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class BarbarianTribe; }

namespace GameCore::Definition {

class BarbarianTribeCollectionBuilder {
public:
    // XP2 declaration 0x21e9c10
    static GameCore::Definition::BarbarianTribe * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e9f20
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e9f30
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x2829580
inline int32 BarbarianTribe::GetCityAttackBoldness() const {
    return m_CityAttackBoldness;
}

// Linux XP2 RVA 0x2829600
inline int32 BarbarianTribe::GetRaidingBoldness() const {
    return m_RaidingBoldness;
}

// Linux XP2 RVA 0x2832fc0
inline const BarbarianTribeNameReferenceCollection & BarbarianTribe::GetTribeNames() const {
    return m_TribeNames;
}

// Linux XP2 RVA 0x263cf60
inline uint32 BarbarianTribe::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::BarbarianTribe::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::BarbarianTribe::SetCityAttackBoldness(int32 cityAttackBoldness) {
    this->m_CityAttackBoldness = cityAttackBoldness;
}
inline void GameCore::Definition::BarbarianTribe::SetIsIsCoastal(bool isCoastal) {
    this->m_IsCoastal = isCoastal;
}
inline void GameCore::Definition::BarbarianTribe::SetPercentRangedUnits(int32 percentRangedUnits) {
    this->m_PercentRangedUnits = percentRangedUnits;
}
inline void GameCore::Definition::BarbarianTribe::SetRaidingBoldness(int32 raidingBoldness) {
    this->m_RaidingBoldness = raidingBoldness;
}
inline void GameCore::Definition::BarbarianTribe::SetResourceRange(int32 resourceRange) {
    this->m_ResourceRange = resourceRange;
}
inline void GameCore::Definition::BarbarianTribe::SetTurnsToWarriorSpawn(int32 turnsToWarriorSpawn) {
    this->m_TurnsToWarriorSpawn = turnsToWarriorSpawn;
}
inline int32 GameCore::Definition::BarbarianTribe::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::BarbarianTribe::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::BarbarianTribe::GetTypeHash() const {
    return m_TribeTypeHash;
}
inline bool GameCore::Definition::BarbarianTribe::IsIsCoastal() const {
    return m_IsCoastal;
}
inline int32 GameCore::Definition::BarbarianTribe::GetPercentRangedUnits() const {
    return m_PercentRangedUnits;
}
inline uint32 GameCore::Definition::BarbarianTribe::GetTribeTypeHash() const {
    return m_TribeTypeHash;
}
inline int32 GameCore::Definition::BarbarianTribe::GetTurnsToWarriorSpawn() const {
    return m_TurnsToWarriorSpawn;
}
inline int32 GameCore::Definition::BarbarianTribe::GetResourceRange() const {
    return m_ResourceRange;
}

namespace GameCore::Definition {
inline void BarbarianTribe::SetRequiredResourceReference(const GameCore::Definition::Resource * requiredResourceReference) { m_RequiredResourceReference = requiredResourceReference; }
}
namespace GameCore::Definition {
inline void BarbarianTribe::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * BarbarianTribe::GetMeleeTag() const { return m_MeleeTag.c_str(); }
}
namespace GameCore::Definition {
inline const char * BarbarianTribe::GetRangedTag() const { return m_RangedTag.c_str(); }
}
namespace GameCore::Definition {
inline const char * BarbarianTribe::GetScoutTag() const { return m_ScoutTag.c_str(); }
}
namespace GameCore::Definition {
inline const char * BarbarianTribe::GetDefenderTag() const { return m_DefenderTag.c_str(); }
}
namespace GameCore::Definition {
inline const char * BarbarianTribe::GetSiegeTag() const { return m_SiegeTag.c_str(); }
}
namespace GameCore::Definition {
inline const char * BarbarianTribe::GetSupportTag() const { return m_SupportTag.IsValid() ? m_SupportTag.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * BarbarianTribe::GetScoutingBehaviorTree() const {
    return m_ScoutingBehaviorTree.c_str();
}
}
namespace GameCore::Definition {
inline const char * BarbarianTribe::GetRaidingBehaviorTree() const {
    return m_RaidingBehaviorTree.c_str();
}
}
namespace GameCore::Definition {
inline const char * BarbarianTribe::GetCityAttackOperation() const {
    return m_CityAttackOperation.c_str();
}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Resource * BarbarianTribe::GetRequiredResourceReference() const { return m_RequiredResourceReference; }
}
namespace GameCore::Definition {
inline const BarbarianAttackForceReferenceCollection & BarbarianTribe::GetAttackCollection() const {
    return m_AttackCollection;
}
}
namespace GameCore::Definition {
inline void BarbarianTribe::SetAttackCollection(BarbarianAttackForceReferenceCollection && attackCollection) {
    m_AttackCollection = std::move(attackCollection);
}
}
namespace GameCore::Definition {
inline void BarbarianTribe::SetTribeNames(BarbarianTribeNameReferenceCollection && tribeNames) {
    m_TribeNames = std::move(tribeNames);
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231ad30
inline const char * BarbarianTribe::GetTypeName() const {
    return m_TribeType.c_str();
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x21e9f40
void ResolveReferences_BarbarianTribeAttackCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::BarbarianTribeCollection & barbarianTribe, const GameCore::Definition::BarbarianAttackForceCollection & barbarianAttackForceDefinitions);
// XP2 declaration 0x21e9f50
void ResolveReferences_BarbarianTribeRequiredResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BarbarianTribeCollection & barbarianTribe, const GameCore::Definition::ResourceCollection & resourceDefinitions);
// XP2 declaration 0x21e9f60
void ResolveReferences_BarbarianTribeTribeNames(::Database::IDatabaseConnection1 * db, GameCore::Definition::BarbarianTribeCollection & barbarianTribe, const GameCore::Definition::BarbarianTribeNameCollection & barbarianTribeNameDefinitions);

} // namespace GameCore::Definition
