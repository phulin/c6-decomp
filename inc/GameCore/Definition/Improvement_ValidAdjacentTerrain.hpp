#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Improvement; }
namespace GameCore::Definition { class Terrain; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class Improvement_ValidAdjacentTerrain final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_ImprovementType;
    ::String::Basic m_TerrainType;
    const GameCore::Definition::Improvement * m_ImprovementReference;
    const GameCore::Definition::Terrain * m_TerrainReference;
public:
    // XP2 declaration 0x223c6e0
    Improvement_ValidAdjacentTerrain() = default;
    // XP2 declaration 0x227d820
    // XP2 declaration 0x227d850
    virtual ~Improvement_ValidAdjacentTerrain();
    Improvement_ValidAdjacentTerrain(const GameCore::Definition::Improvement_ValidAdjacentTerrain &);
    Improvement_ValidAdjacentTerrain(GameCore::Definition::Improvement_ValidAdjacentTerrain &&);
    GameCore::Definition::Improvement_ValidAdjacentTerrain & operator=(const GameCore::Definition::Improvement_ValidAdjacentTerrain &);
    GameCore::Definition::Improvement_ValidAdjacentTerrain & operator=(GameCore::Definition::Improvement_ValidAdjacentTerrain &&);
    // XP2 declaration 0x2297bf0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x223c740
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22dfcf0
    void SetCollectionIndex(uint32 index);
    const char * GetImprovementType() const;
    // XP2 declaration 0x2200660
    void SetImprovementType(const char * improvementType);
    const char * GetTerrainType() const;
    // XP2 declaration 0x2200680
    void SetTerrainType(const char * terrainType);
    const GameCore::Definition::Improvement * GetImprovementReference() const;
    // XP2 declaration 0x2298d00
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    // XP2 declaration 0x2a3e460
    const GameCore::Definition::Terrain * GetTerrainReference() const;
    // XP2 declaration 0x2298d30
    void SetTerrainReference(const GameCore::Definition::Terrain * terrainReference);
    // XP2 declaration 0x231cb40
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
