#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class BarbarianTribe; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class BarbarianTribeName final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_TribeNameTypeHash;
    GameCore::Optional<int> m_NumMilitary;
    GameCore::Optional<int> m_NumScouts;
    GameCore::Optional<int> m_PercentRangedUnits;
    GameCore::Optional<int> m_RaidingBoldness;
    GameCore::Optional<int> m_TurnsToWarriorSpawn;
    ::String::Basic m_TribeDisplayName;
    ::String::Basic m_TribeNameType;
    ::String::Basic m_TribeType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_RaidingBehaviorTree;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ScoutingBehaviorTree;
    GameCore::Definition::BarbarianAttackForceReferenceCollection m_AttackCollection;
    const GameCore::Definition::BarbarianTribe * m_TribeTypeReference;
public:
    // XP2 declaration 0x2222570
    BarbarianTribeName() = default;
    // XP2 declaration 0x2278930
    // XP2 declaration 0x2278990
    BarbarianTribeName(const GameCore::Definition::BarbarianTribeName &);
    BarbarianTribeName(GameCore::Definition::BarbarianTribeName &&);
    GameCore::Definition::BarbarianTribeName & operator=(const GameCore::Definition::BarbarianTribeName &);
    GameCore::Definition::BarbarianTribeName & operator=(GameCore::Definition::BarbarianTribeName &&);
    // XP2 declaration 0x2283840
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2222660
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x282a3b0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22add50
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22ae280
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231ae50
    const char * GetTypeName() const;
    // XP2 declaration 0x28293f0
    GameCore::Optional<int> GetNumMilitary() const;
    // XP2 declaration 0x2222670
    void SetNumMilitary(const GameCore::Optional<int> & numMilitary);
    // XP2 declaration 0x28293d0
    GameCore::Optional<int> GetNumScouts() const;
    // XP2 declaration 0x22226a0
    void SetNumScouts(const GameCore::Optional<int> & numScouts);
    // XP2 declaration 0x2829430
    GameCore::Optional<int> GetPercentRangedUnits() const;
    // XP2 declaration 0x22226b0
    void SetPercentRangedUnits(const GameCore::Optional<int> & percentRangedUnits);
    // XP2 declaration 0x28298f0
    const char * GetRaidingBehaviorTree() const;
    // XP2 declaration 0x21ea170
    void SetRaidingBehaviorTree(const char * raidingBehaviorTree);
    // XP2 declaration 0x28295e0
    GameCore::Optional<int> GetRaidingBoldness() const;
    // XP2 declaration 0x22226c0
    void SetRaidingBoldness(const GameCore::Optional<int> & raidingBoldness);
    // XP2 declaration 0x2829760
    const char * GetScoutingBehaviorTree() const;
    // XP2 declaration 0x21ea1d0
    void SetScoutingBehaviorTree(const char * scoutingBehaviorTree);
    // XP2 declaration 0x263da70
    const char * GetTribeDisplayName() const;
    // XP2 declaration 0x21ea230
    void SetTribeDisplayName(const char * tribeDisplayName);
    // XP2 declaration 0x2829460
    const char * GetTribeNameType() const;
    uint32 GetTribeNameTypeHash() const;
    // XP2 declaration 0x21ea250
    void SetTribeNameType(const char * tribeNameType);
    const char * GetTribeType() const;
    // XP2 declaration 0x21ea290
    void SetTribeType(const char * tribeType);
    // XP2 declaration 0x2829410
    GameCore::Optional<int> GetTurnsToWarriorSpawn() const;
    // XP2 declaration 0x22226d0
    void SetTurnsToWarriorSpawn(const GameCore::Optional<int> & turnsToWarriorSpawn);
    // XP2 declaration 0x2829950
    const GameCore::Definition::BarbarianAttackForceReferenceCollection & GetAttackCollection() const;
    // XP2 declaration 0x2283b60
    void SetAttackCollection(GameCore::Definition::BarbarianAttackForceReferenceCollection && attackCollection);
    // XP2 declaration 0x26b3290
    const GameCore::Definition::BarbarianTribe * GetTribeTypeReference() const;
    // XP2 declaration 0x2283be0
    void SetTribeTypeReference(const GameCore::Definition::BarbarianTribe * tribeTypeReference);
    // XP2 declaration 0x231ae20
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class BarbarianTribeName; }

namespace GameCore::Definition {

class BarbarianTribeNameCollectionBuilder {
public:
    // XP2 declaration 0x21ea2b0
    static GameCore::Definition::BarbarianTribeName * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ea5f0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ea600
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x26b3290
inline const BarbarianTribe * BarbarianTribeName::GetTribeTypeReference() const { return m_TribeTypeReference; }

// Linux XP2 RVA 0x282a3b0
inline uint32 BarbarianTribeName::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::BarbarianTribeName::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::BarbarianTribeName::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::BarbarianTribeName::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::BarbarianTribeName::GetTypeHash() const {
    return m_TribeNameTypeHash;
}

namespace GameCore::Definition {
inline void BarbarianTribeName::SetTribeTypeReference(const GameCore::Definition::BarbarianTribe * tribeTypeReference) { m_TribeTypeReference = tribeTypeReference; }
}
namespace GameCore::Definition {
inline void BarbarianTribeName::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * BarbarianTribeName::GetTribeDisplayName() const { return m_TribeDisplayName.c_str(); }
}
namespace GameCore::Definition {
inline const char * BarbarianTribeName::GetTribeNameType() const {
    return m_TribeNameType.c_str();
}
}
namespace GameCore::Definition {
inline const char * BarbarianTribeName::GetScoutingBehaviorTree() const {
    return m_ScoutingBehaviorTree.IsValid() ? m_ScoutingBehaviorTree.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * BarbarianTribeName::GetRaidingBehaviorTree() const {
    return m_RaidingBehaviorTree.IsValid() ? m_RaidingBehaviorTree.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> BarbarianTribeName::GetNumMilitary() const {
    return m_NumMilitary;
}
}
namespace GameCore::Definition {
inline void BarbarianTribeName::SetNumMilitary(const GameCore::Optional<int> & numMilitary) {
    m_NumMilitary = numMilitary;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> BarbarianTribeName::GetNumScouts() const {
    return m_NumScouts;
}
}
namespace GameCore::Definition {
inline void BarbarianTribeName::SetNumScouts(const GameCore::Optional<int> & numScouts) {
    m_NumScouts = numScouts;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> BarbarianTribeName::GetPercentRangedUnits() const {
    return m_PercentRangedUnits;
}
}
namespace GameCore::Definition {
inline void BarbarianTribeName::SetPercentRangedUnits(const GameCore::Optional<int> & percentRangedUnits) {
    m_PercentRangedUnits = percentRangedUnits;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> BarbarianTribeName::GetRaidingBoldness() const {
    return m_RaidingBoldness;
}
}
namespace GameCore::Definition {
inline void BarbarianTribeName::SetRaidingBoldness(const GameCore::Optional<int> & raidingBoldness) {
    m_RaidingBoldness = raidingBoldness;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> BarbarianTribeName::GetTurnsToWarriorSpawn() const {
    return m_TurnsToWarriorSpawn;
}
}
namespace GameCore::Definition {
inline void BarbarianTribeName::SetTurnsToWarriorSpawn(const GameCore::Optional<int> & turnsToWarriorSpawn) {
    m_TurnsToWarriorSpawn = turnsToWarriorSpawn;
}
}
namespace GameCore::Definition {
inline const BarbarianAttackForceReferenceCollection & BarbarianTribeName::GetAttackCollection() const {
    return m_AttackCollection;
}
}
namespace GameCore::Definition {
inline void BarbarianTribeName::SetAttackCollection(BarbarianAttackForceReferenceCollection && attackCollection) {
    m_AttackCollection = std::move(attackCollection);
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231ae50
inline const char * BarbarianTribeName::GetTypeName() const {
    return m_TribeNameType.c_str();
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x21ea610
void ResolveReferences_BarbarianTribeNameAttackCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::BarbarianTribeNameCollection & barbarianTribeName, const GameCore::Definition::BarbarianAttackForceCollection & barbarianAttackForceDefinitions);
// XP2 declaration 0x21ea620
void ResolveReferences_BarbarianTribeNameTribeTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BarbarianTribeNameCollection & barbarianTribeName, const GameCore::Definition::BarbarianTribeCollection & barbarianTribeDefinitions);

} // namespace GameCore::Definition
