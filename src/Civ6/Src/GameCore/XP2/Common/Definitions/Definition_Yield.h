#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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

} // namespace GameCore::Definition
