#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class GovernmentTier final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_TierTypeHash;
    int32 m_Sorting;
    ::String::Basic m_TierType;
    GameCore::Definition::GovernmentReferenceCollection m_GovernmentsOfTier;
public:
    // XP2 declaration 0x22363d0
    GovernmentTier() = default;
    // XP2 declaration 0x227c650
    // XP2 declaration 0x227c680
    GovernmentTier(const GameCore::Definition::GovernmentTier &);
    GovernmentTier(GameCore::Definition::GovernmentTier &&);
    GameCore::Definition::GovernmentTier & operator=(const GameCore::Definition::GovernmentTier &);
    GameCore::Definition::GovernmentTier & operator=(GameCore::Definition::GovernmentTier &&);
    // XP2 declaration 0x2284450
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2236420
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2a80930
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d3840
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22d3d70
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c490
    const char * GetTypeName() const;
    // XP2 declaration 0x285fc50
    int32 GetSorting() const;
    // XP2 declaration 0x2236430
    void SetSorting(int32 sorting);
    const char * GetTierType() const;
    // XP2 declaration 0x2849d00
    uint32 GetTierTypeHash() const;
    // XP2 declaration 0x21fb070
    void SetTierType(const char * tierType);
    // XP2 declaration 0x2a81540
    const GameCore::Definition::GovernmentReferenceCollection & GetGovernmentsOfTier() const;
    // XP2 declaration 0x2294e10
    void SetGovernmentsOfTier(GameCore::Definition::GovernmentReferenceCollection && governmentsOfTier);
    // XP2 declaration 0x231c460
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GovernmentTier; }

namespace GameCore::Definition {

class GovernmentTierCollectionBuilder {
public:
    // XP2 declaration 0x21fb0b0
    static GameCore::Definition::GovernmentTier * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fb150
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fb160
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
inline void GameCore::Definition::GovernmentTier::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GovernmentTier::SetSorting(int32 sorting) {
    this->m_Sorting = sorting;
}
inline int32 GameCore::Definition::GovernmentTier::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::GovernmentTier::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::GovernmentTier::GetTypeHash() const {
    return m_TierTypeHash;
}
inline uint32 GameCore::Definition::GovernmentTier::GetTierTypeHash() const {
    return m_TierTypeHash;
}
inline int32 GameCore::Definition::GovernmentTier::GetSorting() const {
    return m_Sorting;
}
inline uint32 GameCore::Definition::GovernmentTier::GetCollectionIndex() const {
    return m_CollectionIndex;
}

namespace GameCore::Definition {
inline void GovernmentTier::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const GovernmentReferenceCollection & GovernmentTier::GetGovernmentsOfTier() const {
    return m_GovernmentsOfTier;
}
}
namespace GameCore::Definition {
inline void GovernmentTier::SetGovernmentsOfTier(GovernmentReferenceCollection && governmentsOfTier) {
    m_GovernmentsOfTier = std::move(governmentsOfTier);
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231c490
inline const char * GovernmentTier::GetTypeName() const {
    return m_TierType.c_str();
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x21fb170
void ResolveReferences_GovernmentTierGovernmentsOfTier(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernmentTierCollection & governmentTier, const GameCore::Definition::GovernmentCollection & governmentDefinitions);

} // namespace GameCore::Definition
