#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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
inline void Yield::SetIconString(const char * iconString) {
    if (iconString) {
        m_IconString = iconString;
    } else {
        m_IconString.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Yield::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Yield::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
        m_YieldTypeHash = GameCore::Utilities::MakeHash(yieldType);
    } else {
        m_YieldType.Empty();
        m_YieldTypeHash = 0;
    }
}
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
