#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Yield final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_YieldTypeHash;
    float m_DefaultValue;
    float m_OccupiedCityChange;
    ::String::Basic m_IconString;
    ::String::Basic m_Name;
    ::String::Basic m_YieldType;
    GameCore::Definition::Feature_YieldChangeReferenceCollection m_FeatureChange_Refs;
    GameCore::Definition::Improvement_BonusYieldChangeReferenceCollection m_ImprovementChange_Refs;
    GameCore::Definition::Resource_YieldChangeReferenceCollection m_ResourceChange_Refs;
    GameCore::Definition::Terrain_YieldChangeReferenceCollection m_TerrainChange_Refs;
public:
    // XP2 declaration 0x2277a70
    Yield() = default;
    // XP2 declaration 0x2281e60
    // XP2 declaration 0x2281ec0
    Yield(const GameCore::Definition::Yield &);
    Yield(GameCore::Definition::Yield &&);
    GameCore::Definition::Yield & operator=(const GameCore::Definition::Yield &);
    GameCore::Definition::Yield & operator=(GameCore::Definition::Yield &&);
    // XP2 declaration 0x2110120
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2277b20
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x1fe51e0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x231a190
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x1ff73b0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x20e2bf0
    const char * GetTypeName() const;
    // XP2 declaration 0x206f3a0
    float GetDefaultValue() const;
    // XP2 declaration 0x2277b30
    void SetDefaultValue(float defaultValue);
    // XP2 declaration 0x2bcd380
    const char * GetIconString() const;
    // XP2 declaration 0x221f7d0
    void SetIconString(const char * iconString);
    // XP2 declaration 0x21e3ab0
    const char * GetName() const;
    // XP2 declaration 0x221f7f0
    void SetName(const char * name);
    float GetOccupiedCityChange() const;
    // XP2 declaration 0x2277b40
    void SetOccupiedCityChange(float occupiedCityChange);
    // XP2 declaration 0x1fe47c0
    const char * GetYieldType() const;
    // XP2 declaration 0x24295a0
    uint32 GetYieldTypeHash() const;
    // XP2 declaration 0x221f810
    void SetYieldType(const char * yieldType);
    const GameCore::Definition::Feature_YieldChangeReferenceCollection & GetFeatureChange_Refs() const;
    // XP2 declaration 0x2325830
    void SetFeatureChange_Refs(GameCore::Definition::Feature_YieldChangeReferenceCollection && featureChange_Refs);
    const GameCore::Definition::Improvement_BonusYieldChangeReferenceCollection & GetImprovementChange_Refs() const;
    // XP2 declaration 0x2325860
    void SetImprovementChange_Refs(GameCore::Definition::Improvement_BonusYieldChangeReferenceCollection && improvementChange_Refs);
    const GameCore::Definition::Resource_YieldChangeReferenceCollection & GetResourceChange_Refs() const;
    // XP2 declaration 0x2325890
    void SetResourceChange_Refs(GameCore::Definition::Resource_YieldChangeReferenceCollection && resourceChange_Refs);
    const GameCore::Definition::Terrain_YieldChangeReferenceCollection & GetTerrainChange_Refs() const;
    // XP2 declaration 0x2325b70
    void SetTerrainChange_Refs(GameCore::Definition::Terrain_YieldChangeReferenceCollection && terrainChange_Refs);
    // XP2 declaration 0x231f490
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Yield; }

namespace GameCore::Definition {

class YieldCollectionBuilder {
public:
    // XP2 declaration 0x221f850
    static GameCore::Definition::Yield * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221f960
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221f970
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x1fe51e0
inline uint32 Yield::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x24295a0
inline uint32 Yield::GetYieldTypeHash() const {
    return m_YieldTypeHash;
}

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline uint32 GameCore::Definition::Yield::GetTypeHash() const {
    return m_YieldTypeHash;
}
inline float GameCore::Definition::Yield::GetDefaultValue() const {
    return m_DefaultValue;
}
inline int32 GameCore::Definition::Yield::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Yield::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Yield::SetDefaultValue(float defaultValue) {
    this->m_DefaultValue = defaultValue;
}
inline void GameCore::Definition::Yield::SetOccupiedCityChange(float occupiedCityChange) {
    this->m_OccupiedCityChange = occupiedCityChange;
}
inline void GameCore::Definition::Yield::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline const char * Yield::GetYieldType() const { return m_YieldType.c_str(); }
}
namespace GameCore::Definition {
inline const char * Yield::GetTypeName() const { return m_YieldType.c_str(); }
}
namespace GameCore::Definition {
inline const char * Yield::GetName() const { return m_Name.c_str(); }
}

namespace GameCore::Definition {
inline void Yield::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Yield::GetIconString() const { return m_IconString.c_str(); }
}
namespace GameCore::Definition {
inline void Yield::SetFeatureChange_Refs(Feature_YieldChangeReferenceCollection && featureChange_Refs) {
    m_FeatureChange_Refs = std::move(featureChange_Refs);
}
}
namespace GameCore::Definition {
inline void Yield::SetImprovementChange_Refs(Improvement_BonusYieldChangeReferenceCollection && improvementChange_Refs) {
    m_ImprovementChange_Refs = std::move(improvementChange_Refs);
}
}
namespace GameCore::Definition {
inline void Yield::SetResourceChange_Refs(Resource_YieldChangeReferenceCollection && resourceChange_Refs) {
    m_ResourceChange_Refs = std::move(resourceChange_Refs);
}
}
namespace GameCore::Definition {
inline void Yield::SetTerrainChange_Refs(Terrain_YieldChangeReferenceCollection && terrainChange_Refs) {
    m_TerrainChange_Refs = std::move(terrainChange_Refs);
}
}

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x22120d0
void ResolveReferences_YieldFeatureChange_Refs(::Database::IDatabaseConnection1 * db, GameCore::Definition::YieldCollection & yield, const GameCore::Definition::Feature_YieldChangeCollection & feature_YieldChangeDefinitions);
// XP2 declaration 0x22120e0
void ResolveReferences_YieldImprovementChange_Refs(::Database::IDatabaseConnection1 * db, GameCore::Definition::YieldCollection & yield, const GameCore::Definition::Improvement_BonusYieldChangeCollection & improvement_BonusYieldChangeDefinitions);
// XP2 declaration 0x22120f0
void ResolveReferences_YieldResourceChange_Refs(::Database::IDatabaseConnection1 * db, GameCore::Definition::YieldCollection & yield, const GameCore::Definition::Resource_YieldChangeCollection & resource_YieldChangeDefinitions);
// XP2 declaration 0x2212100
void ResolveReferences_YieldTerrainChange_Refs(::Database::IDatabaseConnection1 * db, GameCore::Definition::YieldCollection & yield, const GameCore::Definition::Terrain_YieldChangeCollection & terrain_YieldChangeDefinitions);

} // namespace GameCore::Definition
