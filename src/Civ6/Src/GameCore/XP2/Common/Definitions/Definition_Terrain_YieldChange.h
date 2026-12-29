#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Terrain_YieldChange final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_TerrainTypeHash;
    uint32 m_YieldTypeHash;
    int32 m_YieldChange;
    ::String::Basic m_TerrainType;
    ::String::Basic m_YieldType;
    const GameCore::Definition::Yield * m_YieldReference;
public:
    // XP2 declaration 0x22727e0
    Terrain_YieldChange() = default;
    // XP2 declaration 0x2280e80
    // XP2 declaration 0x2280eb0
    Terrain_YieldChange(const GameCore::Definition::Terrain_YieldChange &);
    Terrain_YieldChange(GameCore::Definition::Terrain_YieldChange &&);
    GameCore::Definition::Terrain_YieldChange & operator=(const GameCore::Definition::Terrain_YieldChange &);
    GameCore::Definition::Terrain_YieldChange & operator=(GameCore::Definition::Terrain_YieldChange &&);
    // XP2 declaration 0x23232d0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2272840
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x230bca0
    void SetCollectionIndex(uint32 index);
    const char * GetTerrainType() const;
    // XP2 declaration 0x2bf69e0
    uint32 GetTerrainTypeHash() const;
    // XP2 declaration 0x2219fe0
    void SetTerrainType(const char * terrainType);
    // XP2 declaration 0x2bf6a10
    int32 GetYieldChange() const;
    // XP2 declaration 0x2272850
    void SetYieldChange(int32 yieldChange);
    const char * GetYieldType() const;
    // XP2 declaration 0x2bf69f0
    uint32 GetYieldTypeHash() const;
    // XP2 declaration 0x221a020
    void SetYieldType(const char * yieldType);
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x23232f0
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231e9d0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Terrain_YieldChange; }

namespace GameCore::Definition {

class Terrain_YieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x221a060
    static GameCore::Definition::Terrain_YieldChange * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221a120
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221a130
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
inline void GameCore::Definition::Terrain_YieldChange::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Terrain_YieldChange::SetYieldChange(int32 yieldChange) {
    this->m_YieldChange = yieldChange;
}
inline void GameCore::Definition::Terrain_YieldChange::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::Terrain_YieldChange::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline uint32 GameCore::Definition::Terrain_YieldChange::GetTerrainTypeHash() const {
    return m_TerrainTypeHash;
}
inline uint32 GameCore::Definition::Terrain_YieldChange::GetYieldTypeHash() const {
    return m_YieldTypeHash;
}
inline int32 GameCore::Definition::Terrain_YieldChange::GetYieldChange() const {
    return m_YieldChange;
}

namespace GameCore::Definition {
inline void Terrain_YieldChange::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void Terrain_YieldChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2211dc0
void ResolveReferences_Terrain_YieldChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Terrain_YieldChangeCollection & terrain_YieldChange, const GameCore::Definition::YieldCollection & yieldDefinitions);

} // namespace GameCore::Definition
