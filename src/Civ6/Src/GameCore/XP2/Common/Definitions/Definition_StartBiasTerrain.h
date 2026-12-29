#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Civilization; }
namespace GameCore::Definition { class Terrain; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class StartBiasTerrain final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_CivilizationTypeHash;
    int32 m_Tier;
    ::String::Basic m_CivilizationType;
    ::String::Basic m_TerrainType;
    const GameCore::Definition::Civilization * m_CivilizationReference;
    const GameCore::Definition::Terrain * m_TerrainReference;
public:
    // XP2 declaration 0x226eb70
    StartBiasTerrain() = default;
    // XP2 declaration 0x2280540
    // XP2 declaration 0x2280570
    StartBiasTerrain(const GameCore::Definition::StartBiasTerrain &);
    StartBiasTerrain(GameCore::Definition::StartBiasTerrain &&);
    GameCore::Definition::StartBiasTerrain & operator=(const GameCore::Definition::StartBiasTerrain &);
    GameCore::Definition::StartBiasTerrain & operator=(GameCore::Definition::StartBiasTerrain &&);
    // XP2 declaration 0x228aca0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x226ebd0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x23062d0
    void SetCollectionIndex(uint32 index);
    const char * GetCivilizationType() const;
    uint32 GetCivilizationTypeHash() const;
    // XP2 declaration 0x2217f80
    void SetCivilizationType(const char * civilizationType);
    const char * GetTerrainType() const;
    // XP2 declaration 0x2217fc0
    void SetTerrainType(const char * terrainType);
    int32 GetTier() const;
    // XP2 declaration 0x226ebe0
    void SetTier(int32 tier);
    const GameCore::Definition::Civilization * GetCivilizationReference() const;
    // XP2 declaration 0x2321080
    void SetCivilizationReference(const GameCore::Definition::Civilization * civilizationReference);
    const GameCore::Definition::Terrain * GetTerrainReference() const;
    // XP2 declaration 0x23210b0
    void SetTerrainReference(const GameCore::Definition::Terrain * terrainReference);
    // XP2 declaration 0x231e510
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class StartBiasTerrain; }

namespace GameCore::Definition {

class StartBiasTerrainCollectionBuilder {
public:
    // XP2 declaration 0x2217fe0
    static GameCore::Definition::StartBiasTerrain * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22180a0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22180b0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::StartBiasTerrain::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::StartBiasTerrain::SetTier(int32 tier) {
    this->m_Tier = tier;
}
inline int32 GameCore::Definition::StartBiasTerrain::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::StartBiasTerrain::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void StartBiasTerrain::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
        m_CivilizationTypeHash = GameCore::Utilities::MakeHash(civilizationType);
    } else {
        m_CivilizationType.Empty();
        m_CivilizationTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void StartBiasTerrain::SetTerrainType(const char * terrainType) {
    if (terrainType) {
        m_TerrainType = terrainType;
    } else {
        m_TerrainType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void StartBiasTerrain::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void StartBiasTerrain::SetCivilizationReference(const GameCore::Definition::Civilization * civilizationReference) { m_CivilizationReference = civilizationReference; }
}
namespace GameCore::Definition {
inline void StartBiasTerrain::SetTerrainReference(const GameCore::Definition::Terrain * terrainReference) { m_TerrainReference = terrainReference; }
}
namespace GameCore::Definition {
}

namespace GameCore::Definition {
inline const char * StartBiasTerrainCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from StartBiasTerrains";
}
}
namespace GameCore::Definition {
inline const char * StartBiasTerrainCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, TerrainType, Tier FROM StartBiasTerrains ORDER BY rowid";
}
}
