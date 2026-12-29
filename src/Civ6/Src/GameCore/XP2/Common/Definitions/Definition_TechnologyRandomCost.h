#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Technology; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class TechnologyRandomCost final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_Cost;
    ::String::Basic m_TechnologyType;
    const GameCore::Definition::Technology * m_TechnologyReference;
public:
    // XP2 declaration 0x2271d10
    TechnologyRandomCost() = default;
    // XP2 declaration 0x2280c30
    // XP2 declaration 0x2280c60
    TechnologyRandomCost(const GameCore::Definition::TechnologyRandomCost &);
    TechnologyRandomCost(GameCore::Definition::TechnologyRandomCost &&);
    GameCore::Definition::TechnologyRandomCost & operator=(const GameCore::Definition::TechnologyRandomCost &);
    GameCore::Definition::TechnologyRandomCost & operator=(GameCore::Definition::TechnologyRandomCost &&);
    // XP2 declaration 0x23227f0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2271d50
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x230b190
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2a2e570
    int32 GetCost() const;
    // XP2 declaration 0x2271d60
    void SetCost(int32 cost);
    const char * GetTechnologyType() const;
    // XP2 declaration 0x22199e0
    void SetTechnologyType(const char * technologyType);
    // XP2 declaration 0x2a2e550
    const GameCore::Definition::Technology * GetTechnologyReference() const;
    // XP2 declaration 0x2322810
    void SetTechnologyReference(const GameCore::Definition::Technology * technologyReference);
    // XP2 declaration 0x231e950
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class TechnologyRandomCost; }

namespace GameCore::Definition {

class TechnologyRandomCostCollectionBuilder {
public:
    // XP2 declaration 0x2219a00
    static GameCore::Definition::TechnologyRandomCost * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2219aa0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2219ab0
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x2a2e550
inline const GameCore::Definition::Technology * TechnologyRandomCost::GetTechnologyReference() const { return m_TechnologyReference; }

// Linux XP2 RVA 0x2a2e570
inline int32 TechnologyRandomCost::GetCost() const {
    return m_Cost;
}

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
inline void GameCore::Definition::TechnologyRandomCost::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::TechnologyRandomCost::SetCost(int32 cost) {
    this->m_Cost = cost;
}
inline void GameCore::Definition::TechnologyRandomCost::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::TechnologyRandomCost::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}

namespace GameCore::Definition {
inline void TechnologyRandomCost::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void TechnologyRandomCost::SetTechnologyReference(const GameCore::Definition::Technology * technologyReference) { m_TechnologyReference = technologyReference; }
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2211d60
void ResolveReferences_TechnologyRandomCostTechnologyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyRandomCostCollection & technologyRandomCost, const GameCore::Definition::TechnologyCollection & technologyDefinitions);

} // namespace GameCore::Definition
