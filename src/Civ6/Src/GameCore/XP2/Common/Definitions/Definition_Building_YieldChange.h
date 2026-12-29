#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Building_YieldChange final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_BuildingTypeHash;
    int32 m_YieldChange;
    ::String::Basic m_BuildingType;
    ::String::Basic m_YieldType;
    const GameCore::Definition::Yield * m_YieldReference;
public:
    // XP2 declaration 0x2227ca0
    Building_YieldChange() = default;
    // XP2 declaration 0x2279720
    // XP2 declaration 0x2279750
    Building_YieldChange(const GameCore::Definition::Building_YieldChange &);
    Building_YieldChange(GameCore::Definition::Building_YieldChange &&);
    GameCore::Definition::Building_YieldChange & operator=(const GameCore::Definition::Building_YieldChange &);
    GameCore::Definition::Building_YieldChange & operator=(GameCore::Definition::Building_YieldChange &&);
    // XP2 declaration 0x2286a30
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2227d00
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b3120
    void SetCollectionIndex(uint32 index);
    const char * GetBuildingType() const;
    uint32 GetBuildingTypeHash() const;
    // XP2 declaration 0x21ee650
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x20dd9c0
    int32 GetYieldChange() const;
    // XP2 declaration 0x2227d10
    void SetYieldChange(int32 yieldChange);
    const char * GetYieldType() const;
    // XP2 declaration 0x21ee690
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x20dd9b0
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x2287c10
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231b0c0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building_YieldChange; }

namespace GameCore::Definition {

class Building_YieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x21ee6b0
    static GameCore::Definition::Building_YieldChange * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ee770
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ee780
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
inline int32 GameCore::Definition::Building_YieldChange::GetYieldChange() const {
    return m_YieldChange;
}
inline void GameCore::Definition::Building_YieldChange::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Building_YieldChange::SetYieldChange(int32 yieldChange) {
    this->m_YieldChange = yieldChange;
}
inline int32 GameCore::Definition::Building_YieldChange::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Building_YieldChange::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline const GameCore::Definition::Yield * Building_YieldChange::GetYieldReference() const { return m_YieldReference; }
}

namespace GameCore::Definition {
inline void Building_YieldChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }
}
namespace GameCore::Definition {
inline void Building_YieldChange::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21ee790
void ResolveReferences_Building_YieldChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_YieldChangeCollection & building_YieldChange, const GameCore::Definition::YieldCollection & yieldDefinitions);

} // namespace GameCore::Definition
