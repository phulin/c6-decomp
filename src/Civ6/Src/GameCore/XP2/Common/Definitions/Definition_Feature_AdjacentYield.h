#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Feature_AdjacentYield final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_YieldChange;
    ::String::Basic m_FeatureType;
    ::String::Basic m_YieldType;
    const GameCore::Definition::Yield * m_YieldReference;
public:
    // XP2 declaration 0x2234970
    Feature_AdjacentYield() = default;
    // XP2 declaration 0x227beb0
    // XP2 declaration 0x227bee0
    Feature_AdjacentYield(const GameCore::Definition::Feature_AdjacentYield &);
    Feature_AdjacentYield(GameCore::Definition::Feature_AdjacentYield &&);
    GameCore::Definition::Feature_AdjacentYield & operator=(const GameCore::Definition::Feature_AdjacentYield &);
    GameCore::Definition::Feature_AdjacentYield & operator=(GameCore::Definition::Feature_AdjacentYield &&);
    // XP2 declaration 0x2292ae0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22349d0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22cb3f0
    void SetCollectionIndex(uint32 index);
    const char * GetFeatureType() const;
    // XP2 declaration 0x21f9220
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x2bf6ad0
    int32 GetYieldChange() const;
    // XP2 declaration 0x22349e0
    void SetYieldChange(int32 yieldChange);
    const char * GetYieldType() const;
    // XP2 declaration 0x21f9240
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2bf6ac0
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x2293970
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231bf30
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Feature_AdjacentYield; }

namespace GameCore::Definition {

class Feature_AdjacentYieldCollectionBuilder {
public:
    // XP2 declaration 0x21f9260
    static GameCore::Definition::Feature_AdjacentYield * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f9320
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f9330
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::Feature_AdjacentYield::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Feature_AdjacentYield::SetYieldChange(int32 yieldChange) {
    this->m_YieldChange = yieldChange;
}
inline int32 GameCore::Definition::Feature_AdjacentYield::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Feature_AdjacentYield::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::Feature_AdjacentYield::GetYieldChange() const {
    return m_YieldChange;
}

namespace GameCore::Definition {
inline void Feature_AdjacentYield::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }
}
namespace GameCore::Definition {
inline void Feature_AdjacentYield::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Yield * Feature_AdjacentYield::GetYieldReference() const { return m_YieldReference; }
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21f9340
void ResolveReferences_Feature_AdjacentYieldYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Feature_AdjacentYieldCollection & feature_AdjacentYield, const GameCore::Definition::YieldCollection & yieldDefinitions);

} // namespace GameCore::Definition
