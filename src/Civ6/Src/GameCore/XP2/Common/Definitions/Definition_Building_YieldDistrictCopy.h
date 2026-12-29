#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Building_YieldDistrictCopy final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_BuildingType;
    ::String::Basic m_NewYieldType;
    ::String::Basic m_OldYieldType;
    const GameCore::Definition::Building * m_BuildingReference;
    const GameCore::Definition::Yield * m_NewYieldTypeReference;
    const GameCore::Definition::Yield * m_OldYieldTypeReference;
public:
    // XP2 declaration 0x2227fa0
    Building_YieldDistrictCopy() = default;
    // XP2 declaration 0x22797c0
    // XP2 declaration 0x2279800
    Building_YieldDistrictCopy(const GameCore::Definition::Building_YieldDistrictCopy &);
    Building_YieldDistrictCopy(GameCore::Definition::Building_YieldDistrictCopy &&);
    GameCore::Definition::Building_YieldDistrictCopy & operator=(const GameCore::Definition::Building_YieldDistrictCopy &);
    GameCore::Definition::Building_YieldDistrictCopy & operator=(GameCore::Definition::Building_YieldDistrictCopy &&);
    // XP2 declaration 0x2286db0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2228020
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b3720
    void SetCollectionIndex(uint32 index);
    const char * GetBuildingType() const;
    // XP2 declaration 0x21ee8f0
    void SetBuildingType(const char * buildingType);
    const char * GetNewYieldType() const;
    // XP2 declaration 0x21ee910
    void SetNewYieldType(const char * newYieldType);
    const char * GetOldYieldType() const;
    // XP2 declaration 0x21ee930
    void SetOldYieldType(const char * oldYieldType);
    const GameCore::Definition::Building * GetBuildingReference() const;
    // XP2 declaration 0x2287cc0
    void SetBuildingReference(const GameCore::Definition::Building * buildingReference);
    // XP2 declaration 0x2869a80
    const GameCore::Definition::Yield * GetNewYieldTypeReference() const;
    // XP2 declaration 0x2287cf0
    void SetNewYieldTypeReference(const GameCore::Definition::Yield * newYieldTypeReference);
    // XP2 declaration 0x2869a70
    const GameCore::Definition::Yield * GetOldYieldTypeReference() const;
    // XP2 declaration 0x2287d20
    void SetOldYieldTypeReference(const GameCore::Definition::Yield * oldYieldTypeReference);
    // XP2 declaration 0x231b0e0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building_YieldDistrictCopy; }

namespace GameCore::Definition {

class Building_YieldDistrictCopyCollectionBuilder {
public:
    // XP2 declaration 0x21ee950
    static GameCore::Definition::Building_YieldDistrictCopy * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eea10
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eea20
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::Building_YieldDistrictCopy::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::Building_YieldDistrictCopy::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Building_YieldDistrictCopy::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {
inline void Building_YieldDistrictCopy::SetBuildingReference(const GameCore::Definition::Building * buildingReference) { m_BuildingReference = buildingReference; }
}
namespace GameCore::Definition {
inline void Building_YieldDistrictCopy::SetNewYieldTypeReference(const GameCore::Definition::Yield * newYieldTypeReference) { m_NewYieldTypeReference = newYieldTypeReference; }
}
namespace GameCore::Definition {
inline void Building_YieldDistrictCopy::SetOldYieldTypeReference(const GameCore::Definition::Yield * oldYieldTypeReference) { m_OldYieldTypeReference = oldYieldTypeReference; }
}
namespace GameCore::Definition {
inline void Building_YieldDistrictCopy::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Yield * Building_YieldDistrictCopy::GetOldYieldTypeReference() const { return m_OldYieldTypeReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Yield * Building_YieldDistrictCopy::GetNewYieldTypeReference() const { return m_NewYieldTypeReference; }
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21eea30
void ResolveReferences_Building_YieldDistrictCopyBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_YieldDistrictCopyCollection & building_YieldDistrictCopy, const GameCore::Definition::BuildingCollection & buildingDefinitions);
// XP2 declaration 0x21eea40
void ResolveReferences_Building_YieldDistrictCopyNewYieldTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_YieldDistrictCopyCollection & building_YieldDistrictCopy, const GameCore::Definition::YieldCollection & yieldDefinitions);
// XP2 declaration 0x21eea50
void ResolveReferences_Building_YieldDistrictCopyOldYieldTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_YieldDistrictCopyCollection & building_YieldDistrictCopy, const GameCore::Definition::YieldCollection & yieldDefinitions);

} // namespace GameCore::Definition
