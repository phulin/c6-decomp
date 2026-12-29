#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class BarbarianTribe_MapConditionSet; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class BarbarianTribe_MapCondition final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_MapConditionSetTypeHash;
    uint32 m_FeatureTypeHash;
    uint32 m_ResourceTypeHash;
    uint32 m_TerrainTypeHash;
    int32 m_Range;
    ::String::Basic m_MapConditionSetType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_FeatureType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ResourceType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_TerrainType;
    bool m_Invert : 1;
    const GameCore::Definition::BarbarianTribe_MapConditionSet * m_MapConditionSetTypeReference;
public:
    // XP2 declaration 0x2222990
    BarbarianTribe_MapCondition() = default;
    // XP2 declaration 0x2278a10
    // XP2 declaration 0x2278a50
    BarbarianTribe_MapCondition(const GameCore::Definition::BarbarianTribe_MapCondition &);
    BarbarianTribe_MapCondition(GameCore::Definition::BarbarianTribe_MapCondition &&);
    GameCore::Definition::BarbarianTribe_MapCondition & operator=(const GameCore::Definition::BarbarianTribe_MapCondition &);
    GameCore::Definition::BarbarianTribe_MapCondition & operator=(GameCore::Definition::BarbarianTribe_MapCondition &&);
    // XP2 declaration 0x2283c20
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2222a20
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22acc00
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x263d090
    const char * GetFeatureType() const;
    // XP2 declaration 0x263d0c0
    uint32 GetFeatureTypeHash() const;
    // XP2 declaration 0x21ea790
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x263d040
    bool IsInvert() const;
    // XP2 declaration 0x2222a30
    void SetIsInvert(bool invert);
    const char * GetMapConditionSetType() const;
    // XP2 declaration 0x263d010
    uint32 GetMapConditionSetTypeHash() const;
    // XP2 declaration 0x21ea810
    void SetMapConditionSetType(const char * mapConditionSetType);
    // XP2 declaration 0x263d030
    int32 GetRange() const;
    // XP2 declaration 0x2222a40
    void SetRange(int32 range);
    // XP2 declaration 0x263d0d0
    const char * GetResourceType() const;
    // XP2 declaration 0x263d100
    uint32 GetResourceTypeHash() const;
    // XP2 declaration 0x21ea850
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x263d050
    const char * GetTerrainType() const;
    // XP2 declaration 0x263d080
    uint32 GetTerrainTypeHash() const;
    // XP2 declaration 0x21ea8d0
    void SetTerrainType(const char * terrainType);
    const GameCore::Definition::BarbarianTribe_MapConditionSet * GetMapConditionSetTypeReference() const;
    // XP2 declaration 0x2283ca0
    void SetMapConditionSetTypeReference(const GameCore::Definition::BarbarianTribe_MapConditionSet * mapConditionSetTypeReference);
    // XP2 declaration 0x231ad70
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class BarbarianTribe_MapCondition; }

namespace GameCore::Definition {

class BarbarianTribe_MapConditionCollectionBuilder {
public:
    // XP2 declaration 0x21ea950
    static GameCore::Definition::BarbarianTribe_MapCondition * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eaad0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eaae0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

inline void GameCore::Definition::BarbarianTribe_MapCondition::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::BarbarianTribe_MapCondition::SetIsInvert(bool invert) {
    this->m_Invert = invert;
}
inline void GameCore::Definition::BarbarianTribe_MapCondition::SetRange(int32 range) {
    this->m_Range = range;
}
inline int32 GameCore::Definition::BarbarianTribe_MapCondition::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::BarbarianTribe_MapCondition::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::BarbarianTribe_MapCondition::GetMapConditionSetTypeHash() const {
    return m_MapConditionSetTypeHash;
}
inline int32 GameCore::Definition::BarbarianTribe_MapCondition::GetRange() const {
    return m_Range;
}
inline bool GameCore::Definition::BarbarianTribe_MapCondition::IsInvert() const {
    return m_Invert;
}
inline uint32 GameCore::Definition::BarbarianTribe_MapCondition::GetTerrainTypeHash() const {
    return m_TerrainTypeHash;
}
inline uint32 GameCore::Definition::BarbarianTribe_MapCondition::GetFeatureTypeHash() const {
    return m_FeatureTypeHash;
}
inline uint32 GameCore::Definition::BarbarianTribe_MapCondition::GetResourceTypeHash() const {
    return m_ResourceTypeHash;
}

namespace GameCore::Definition {
inline void BarbarianTribe_MapCondition::SetMapConditionSetTypeReference(const GameCore::Definition::BarbarianTribe_MapConditionSet * mapConditionSetTypeReference) { m_MapConditionSetTypeReference = mapConditionSetTypeReference; }
}
namespace GameCore::Definition {
inline void BarbarianTribe_MapCondition::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * BarbarianTribe_MapCondition::GetTerrainType() const {
    return m_TerrainType.IsValid() ? m_TerrainType.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * BarbarianTribe_MapCondition::GetFeatureType() const {
    return m_FeatureType.IsValid() ? m_FeatureType.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * BarbarianTribe_MapCondition::GetResourceType() const {
    return m_ResourceType.IsValid() ? m_ResourceType.Get().c_str() : nullptr;
}
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21eaaf0
void ResolveReferences_BarbarianTribe_MapConditionMapConditionSetTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BarbarianTribe_MapConditionCollection & barbarianTribe_MapCondition, const GameCore::Definition::BarbarianTribe_MapConditionSetCollection & barbarianTribe_MapConditionSetDefinitions);

} // namespace GameCore::Definition
