#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class Improvement; }
namespace GameCore::Definition { class Technology; }
namespace GameCore::Definition { class Terrain; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Improvement_ValidTerrain final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_ImprovementType;
    ::String::Basic m_TerrainType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PrereqCivic;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PrereqTech;
    const GameCore::Definition::Improvement * m_ImprovementReference;
    const GameCore::Definition::Civic * m_PrereqCivicReference;
    const GameCore::Definition::Technology * m_PrereqTechReference;
    const GameCore::Definition::Terrain * m_TerrainReference;
public:
    // XP2 declaration 0x223d100
    Improvement_ValidTerrain() = default;
    // XP2 declaration 0x227d970
    // XP2 declaration 0x227d9b0
    Improvement_ValidTerrain(const GameCore::Definition::Improvement_ValidTerrain &);
    Improvement_ValidTerrain(GameCore::Definition::Improvement_ValidTerrain &&);
    GameCore::Definition::Improvement_ValidTerrain & operator=(const GameCore::Definition::Improvement_ValidTerrain &);
    GameCore::Definition::Improvement_ValidTerrain & operator=(GameCore::Definition::Improvement_ValidTerrain &&);
    // XP2 declaration 0x2298f00
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x223d190
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2a3e170
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e08f0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2a3e190
    const char * GetImprovementType() const;
    // XP2 declaration 0x2200c80
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x2a3e210
    const char * GetPrereqCivic() const;
    // XP2 declaration 0x2200ca0
    void SetPrereqCivic(const char * prereqCivic);
    // XP2 declaration 0x2a3e240
    const char * GetPrereqTech() const;
    // XP2 declaration 0x2200d00
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x2a3e180
    const char * GetTerrainType() const;
    // XP2 declaration 0x2200d60
    void SetTerrainType(const char * terrainType);
    // XP2 declaration 0x2194d00
    const GameCore::Definition::Improvement * GetImprovementReference() const;
    // XP2 declaration 0x2298f20
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    // XP2 declaration 0x2a3e1a0
    const GameCore::Definition::Civic * GetPrereqCivicReference() const;
    // XP2 declaration 0x2298f50
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x2a3e1b0
    const GameCore::Definition::Technology * GetPrereqTechReference() const;
    // XP2 declaration 0x2298f80
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    const GameCore::Definition::Terrain * GetTerrainReference() const;
    // XP2 declaration 0x2298fb0
    void SetTerrainReference(const GameCore::Definition::Terrain * terrainReference);
    // XP2 declaration 0x231cb80
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Improvement_ValidTerrain; }

namespace GameCore::Definition {

class Improvement_ValidTerrainCollectionBuilder {
public:
    // XP2 declaration 0x2200d80
    static GameCore::Definition::Improvement_ValidTerrain * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2200ea0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2200eb0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

inline void GameCore::Definition::Improvement_ValidTerrain::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::Improvement_ValidTerrain::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Improvement_ValidTerrain::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Improvement_ValidTerrain::GetCollectionIndex() const {
    return m_CollectionIndex;
}
namespace GameCore::Definition {
inline const GameCore::Definition::Improvement * Improvement_ValidTerrain::GetImprovementReference() const { return m_ImprovementReference; }
}

namespace GameCore::Definition {
inline void Improvement_ValidTerrain::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) { m_ImprovementReference = improvementReference; }
}
namespace GameCore::Definition {
inline void Improvement_ValidTerrain::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }
}
namespace GameCore::Definition {
inline void Improvement_ValidTerrain::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) { m_PrereqTechReference = prereqTechReference; }
}
namespace GameCore::Definition {
inline void Improvement_ValidTerrain::SetTerrainReference(const GameCore::Definition::Terrain * terrainReference) { m_TerrainReference = terrainReference; }
}
namespace GameCore::Definition {
inline void Improvement_ValidTerrain::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * Improvement_ValidTerrain::GetTerrainType() const { return m_TerrainType.c_str(); }
}
namespace GameCore::Definition {
inline const char * Improvement_ValidTerrain::GetImprovementType() const { return m_ImprovementType.c_str(); }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Civic * Improvement_ValidTerrain::GetPrereqCivicReference() const { return m_PrereqCivicReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Technology * Improvement_ValidTerrain::GetPrereqTechReference() const { return m_PrereqTechReference; }
}
namespace GameCore::Definition {
inline const char * Improvement_ValidTerrain::GetPrereqCivic() const { return m_PrereqCivic.IsValid() ? m_PrereqCivic.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * Improvement_ValidTerrain::GetPrereqTech() const { return m_PrereqTech.IsValid() ? m_PrereqTech.Get().c_str() : nullptr; }
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2200ec0
void ResolveReferences_Improvement_ValidTerrainImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidTerrainCollection & improvement_ValidTerrain, const GameCore::Definition::ImprovementCollection & improvementDefinitions);
// XP2 declaration 0x2200ed0
void ResolveReferences_Improvement_ValidTerrainPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidTerrainCollection & improvement_ValidTerrain, const GameCore::Definition::CivicCollection & civicDefinitions);
// XP2 declaration 0x2200ee0
void ResolveReferences_Improvement_ValidTerrainPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidTerrainCollection & improvement_ValidTerrain, const GameCore::Definition::TechnologyCollection & technologyDefinitions);
// XP2 declaration 0x2200ef0
void ResolveReferences_Improvement_ValidTerrainTerrainReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidTerrainCollection & improvement_ValidTerrain, const GameCore::Definition::TerrainCollection & terrainDefinitions);

} // namespace GameCore::Definition
