#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Civic; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class CivicRandomCost final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_Cost;
    ::String::Basic m_CivicType;
    const GameCore::Definition::Civic * m_CivicReference;
public:
    // XP2 declaration 0x2229780
    CivicRandomCost() = default;
    // XP2 declaration 0x2279c80
    // XP2 declaration 0x2279cb0
    CivicRandomCost(const GameCore::Definition::CivicRandomCost &);
    CivicRandomCost(GameCore::Definition::CivicRandomCost &&);
    GameCore::Definition::CivicRandomCost & operator=(const GameCore::Definition::CivicRandomCost &);
    GameCore::Definition::CivicRandomCost & operator=(GameCore::Definition::CivicRandomCost &&);
    // XP2 declaration 0x22896a0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22297c0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b71e0
    void SetCollectionIndex(uint32 index);
    const char * GetCivicType() const;
    // XP2 declaration 0x21ef720
    void SetCivicType(const char * civicType);
    // XP2 declaration 0x297ace0
    int32 GetCost() const;
    // XP2 declaration 0x22297d0
    void SetCost(int32 cost);
    // XP2 declaration 0x297acc0
    const GameCore::Definition::Civic * GetCivicReference() const;
    // XP2 declaration 0x22896c0
    void SetCivicReference(const GameCore::Definition::Civic * civicReference);
    // XP2 declaration 0x231b320
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class CivicRandomCost; }

namespace GameCore::Definition {

class CivicRandomCostCollectionBuilder {
public:
    // XP2 declaration 0x21ef740
    static GameCore::Definition::CivicRandomCost * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ef7e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ef7f0
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x297acc0
inline const GameCore::Definition::Civic * CivicRandomCost::GetCivicReference() const { return m_CivicReference; }

// Linux XP2 RVA 0x297ace0
inline int32 CivicRandomCost::GetCost() const {
    return m_Cost;
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::CivicRandomCost::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::CivicRandomCost::SetCost(int32 cost) {
    this->m_Cost = cost;
}
inline int32 GameCore::Definition::CivicRandomCost::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::CivicRandomCost::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {
inline void CivicRandomCost::SetCivicReference(const GameCore::Definition::Civic * civicReference) { m_CivicReference = civicReference; }
}
namespace GameCore::Definition {
inline void CivicRandomCost::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21ef800
void ResolveReferences_CivicRandomCostCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicRandomCostCollection & civicRandomCost, const GameCore::Definition::CivicCollection & civicDefinitions);

} // namespace GameCore::Definition
