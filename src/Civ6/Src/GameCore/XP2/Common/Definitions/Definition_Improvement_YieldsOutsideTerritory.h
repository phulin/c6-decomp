#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Improvement_YieldsOutsideTerritory final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_ImprovementTypeHash;
    ::String::Basic m_ImprovementType;
public:
    // XP2 declaration 0x223d8b0
    Improvement_YieldsOutsideTerritory() = default;
    // XP2 declaration 0x227da70
    // XP2 declaration 0x227daa0
    Improvement_YieldsOutsideTerritory(const GameCore::Definition::Improvement_YieldsOutsideTerritory &);
    Improvement_YieldsOutsideTerritory(GameCore::Definition::Improvement_YieldsOutsideTerritory &&);
    GameCore::Definition::Improvement_YieldsOutsideTerritory & operator=(const GameCore::Definition::Improvement_YieldsOutsideTerritory &);
    GameCore::Definition::Improvement_YieldsOutsideTerritory & operator=(GameCore::Definition::Improvement_YieldsOutsideTerritory &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223d8f0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e1740
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22e1c70
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231cc50
    const char * GetTypeName() const;
    const char * GetImprovementType() const;
    // XP2 declaration 0x289c440
    uint32 GetImprovementTypeHash() const;
    // XP2 declaration 0x2201190
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x231cc20
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Improvement_YieldsOutsideTerritory; }

namespace GameCore::Definition {

class Improvement_YieldsOutsideTerritoryCollectionBuilder {
public:
    // XP2 declaration 0x22011d0
    static GameCore::Definition::Improvement_YieldsOutsideTerritory * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2201250
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2201260
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Improvement_YieldsOutsideTerritory::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Improvement_YieldsOutsideTerritory::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Improvement_YieldsOutsideTerritory::GetTypeHash() const {
    return m_ImprovementTypeHash;
}
inline uint32 GameCore::Definition::Improvement_YieldsOutsideTerritory::GetImprovementTypeHash() const {
    return m_ImprovementTypeHash;
}

namespace GameCore::Definition {
inline void Improvement_YieldsOutsideTerritory::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231cc50
inline const char * Improvement_YieldsOutsideTerritory::GetTypeName() const {
    return m_ImprovementType.c_str();
}

} // namespace GameCore::Definition
