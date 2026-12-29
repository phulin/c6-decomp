#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Improvement; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Improvement_YieldChange final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_YieldChange;
    ::String::Basic m_ImprovementType;
    ::String::Basic m_YieldType;
    const GameCore::Definition::Improvement * m_ImprovementReference;
    const GameCore::Definition::Yield * m_YieldReference;
public:
    // XP2 declaration 0x223d630
    Improvement_YieldChange() = default;
    // XP2 declaration 0x227da20
    // XP2 declaration 0x227da50
    Improvement_YieldChange(const GameCore::Definition::Improvement_YieldChange &);
    Improvement_YieldChange(GameCore::Definition::Improvement_YieldChange &&);
    GameCore::Definition::Improvement_YieldChange & operator=(const GameCore::Definition::Improvement_YieldChange &);
    GameCore::Definition::Improvement_YieldChange & operator=(GameCore::Definition::Improvement_YieldChange &&);
    // XP2 declaration 0x22986d0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x223d690
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e1420
    void SetCollectionIndex(uint32 index);
    const char * GetImprovementType() const;
    // XP2 declaration 0x2201050
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x21d5da0
    int32 GetYieldChange() const;
    // XP2 declaration 0x223d6a0
    void SetYieldChange(int32 yieldChange);
    const char * GetYieldType() const;
    // XP2 declaration 0x2201070
    void SetYieldType(const char * yieldType);
    const GameCore::Definition::Improvement * GetImprovementReference() const;
    // XP2 declaration 0x2299000
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    // XP2 declaration 0x21d5db0
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x2299030
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231cbf0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Improvement_YieldChange; }

namespace GameCore::Definition {

class Improvement_YieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x2201090
    static GameCore::Definition::Improvement_YieldChange * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2201150
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2201160
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline int32 GameCore::Definition::Improvement_YieldChange::GetYieldChange() const {
    return m_YieldChange;
}
inline void GameCore::Definition::Improvement_YieldChange::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Improvement_YieldChange::SetYieldChange(int32 yieldChange) {
    this->m_YieldChange = yieldChange;
}
inline int32 GameCore::Definition::Improvement_YieldChange::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Improvement_YieldChange::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline const GameCore::Definition::Yield * Improvement_YieldChange::GetYieldReference() const { return m_YieldReference; }
}

namespace GameCore::Definition {
inline void Improvement_YieldChange::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) { m_ImprovementReference = improvementReference; }
}
namespace GameCore::Definition {
inline void Improvement_YieldChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }
}
namespace GameCore::Definition {
inline void Improvement_YieldChange::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2201170
void ResolveReferences_Improvement_YieldChangeImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_YieldChangeCollection & improvement_YieldChange, const GameCore::Definition::ImprovementCollection & improvementDefinitions);
// XP2 declaration 0x2201180
void ResolveReferences_Improvement_YieldChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_YieldChangeCollection & improvement_YieldChange, const GameCore::Definition::YieldCollection & yieldDefinitions);

} // namespace GameCore::Definition
