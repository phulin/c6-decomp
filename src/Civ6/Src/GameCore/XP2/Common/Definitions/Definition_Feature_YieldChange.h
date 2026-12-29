#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Feature_YieldChange final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_FeatureTypeHash;
    uint32 m_YieldTypeHash;
    int32 m_YieldChange;
    ::String::Basic m_FeatureType;
    ::String::Basic m_YieldType;
    const GameCore::Definition::Yield * m_YieldReference;
public:
    // XP2 declaration 0x2234ed0
    Feature_YieldChange() = default;
    // XP2 declaration 0x227c040
    // XP2 declaration 0x227c070
    Feature_YieldChange(const GameCore::Definition::Feature_YieldChange &);
    Feature_YieldChange(GameCore::Definition::Feature_YieldChange &&);
    GameCore::Definition::Feature_YieldChange & operator=(const GameCore::Definition::Feature_YieldChange &);
    GameCore::Definition::Feature_YieldChange & operator=(GameCore::Definition::Feature_YieldChange &&);
    // XP2 declaration 0x2293650
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2234f30
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22cd270
    void SetCollectionIndex(uint32 index);
    const char * GetFeatureType() const;
    // XP2 declaration 0x2bf6a40
    uint32 GetFeatureTypeHash() const;
    // XP2 declaration 0x21f9800
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x21d6750
    int32 GetYieldChange() const;
    // XP2 declaration 0x2234f40
    void SetYieldChange(int32 yieldChange);
    const char * GetYieldType() const;
    // XP2 declaration 0x2bf6a50
    uint32 GetYieldTypeHash() const;
    // XP2 declaration 0x21f9840
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x21d6760
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x2293a40
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231c070
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Feature_YieldChange; }

namespace GameCore::Definition {

class Feature_YieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x21f9880
    static GameCore::Definition::Feature_YieldChange * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f9940
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f9950
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
inline int32 GameCore::Definition::Feature_YieldChange::GetYieldChange() const {
    return m_YieldChange;
}
inline void GameCore::Definition::Feature_YieldChange::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Feature_YieldChange::SetYieldChange(int32 yieldChange) {
    this->m_YieldChange = yieldChange;
}
inline int32 GameCore::Definition::Feature_YieldChange::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Feature_YieldChange::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Feature_YieldChange::GetFeatureTypeHash() const {
    return m_FeatureTypeHash;
}
inline uint32 GameCore::Definition::Feature_YieldChange::GetYieldTypeHash() const {
    return m_YieldTypeHash;
}
namespace GameCore::Definition {
inline const GameCore::Definition::Yield * Feature_YieldChange::GetYieldReference() const { return m_YieldReference; }
}

namespace GameCore::Definition {
inline void Feature_YieldChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }
}
namespace GameCore::Definition {
inline void Feature_YieldChange::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21f9960
void ResolveReferences_Feature_YieldChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Feature_YieldChangeCollection & feature_YieldChange, const GameCore::Definition::YieldCollection & yieldDefinitions);

} // namespace GameCore::Definition
