#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Feature; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Feature_Remove final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_Yield;
    ::String::Basic m_FeatureType;
    ::String::Basic m_YieldType;
    const GameCore::Definition::Feature * m_FeatureReference;
    const GameCore::Definition::Yield * m_YieldReference;
public:
    // XP2 declaration 0x2234b40
    Feature_Remove() = default;
    // XP2 declaration 0x227bf50
    // XP2 declaration 0x227bf80
    Feature_Remove(const GameCore::Definition::Feature_Remove &);
    Feature_Remove(GameCore::Definition::Feature_Remove &&);
    GameCore::Definition::Feature_Remove & operator=(const GameCore::Definition::Feature_Remove &);
    GameCore::Definition::Feature_Remove & operator=(GameCore::Definition::Feature_Remove &&);
    // XP2 declaration 0x2292e60
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2234ba0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22cbf20
    void SetCollectionIndex(uint32 index);
    const char * GetFeatureType() const;
    // XP2 declaration 0x21f9430
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x21d67c0
    int32 GetYield() const;
    // XP2 declaration 0x2234bb0
    void SetYield(int32 yield);
    const char * GetYieldType() const;
    // XP2 declaration 0x21f9450
    void SetYieldType(const char * yieldType);
    const GameCore::Definition::Feature * GetFeatureReference() const;
    // XP2 declaration 0x22939c0
    void SetFeatureReference(const GameCore::Definition::Feature * featureReference);
    // XP2 declaration 0x21d67b0
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x22939f0
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231bfa0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Feature_Remove; }

namespace GameCore::Definition {

class Feature_RemoveCollectionBuilder {
public:
    // XP2 declaration 0x21f9470
    static GameCore::Definition::Feature_Remove * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f9530
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f9540
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::Feature_Remove::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Feature_Remove::SetYield(int32 yield) {
    this->m_Yield = yield;
}
inline int32 GameCore::Definition::Feature_Remove::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Feature_Remove::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {
inline void Feature_Remove::SetFeatureReference(const GameCore::Definition::Feature * featureReference) { m_FeatureReference = featureReference; }
}
namespace GameCore::Definition {
inline void Feature_Remove::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }
}
namespace GameCore::Definition {
inline void Feature_Remove::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d67b0
inline const GameCore::Definition::Yield * Feature_Remove::GetYieldReference() const { return m_YieldReference; }

// Linux XP2 RVA 0x21d67c0
inline int32 Feature_Remove::GetYield() const {
    return m_Yield;
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21f9550
void ResolveReferences_Feature_RemoveFeatureReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Feature_RemoveCollection & feature_Remove, const GameCore::Definition::FeatureCollection & featureDefinitions);
// XP2 declaration 0x21f9560
void ResolveReferences_Feature_RemoveYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Feature_RemoveCollection & feature_Remove, const GameCore::Definition::YieldCollection & yieldDefinitions);

} // namespace GameCore::Definition
