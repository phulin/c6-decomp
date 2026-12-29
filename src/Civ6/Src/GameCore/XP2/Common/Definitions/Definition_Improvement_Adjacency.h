#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Adjacency_YieldChange; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Improvement_Adjacency final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_ImprovementType;
    ::String::Basic m_YieldChangeId;
    const GameCore::Definition::Adjacency_YieldChange * m_YieldChangeReference;
public:
    // XP2 declaration 0x223b7b0
    Improvement_Adjacency() = default;
    // XP2 declaration 0x227d620
    // XP2 declaration 0x227d650
    Improvement_Adjacency(const GameCore::Definition::Improvement_Adjacency &);
    Improvement_Adjacency(GameCore::Definition::Improvement_Adjacency &&);
    GameCore::Definition::Improvement_Adjacency & operator=(const GameCore::Definition::Improvement_Adjacency &);
    GameCore::Definition::Improvement_Adjacency & operator=(GameCore::Definition::Improvement_Adjacency &&);
    // XP2 declaration 0x2296d30
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x223b810
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22de090
    void SetCollectionIndex(uint32 index);
    const char * GetImprovementType() const;
    // XP2 declaration 0x21ffc60
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x2a41300
    const char * GetYieldChangeId() const;
    // XP2 declaration 0x21ffc80
    void SetYieldChangeId(const char * yieldChangeId);
    // XP2 declaration 0x21d5df0
    const GameCore::Definition::Adjacency_YieldChange * GetYieldChangeReference() const;
    // XP2 declaration 0x2298a20
    void SetYieldChangeReference(const GameCore::Definition::Adjacency_YieldChange * yieldChangeReference);
    // XP2 declaration 0x231ca60
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Improvement_Adjacency; }

namespace GameCore::Definition {

class Improvement_AdjacencyCollectionBuilder {
public:
    // XP2 declaration 0x21ffca0
    static GameCore::Definition::Improvement_Adjacency * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ffd40
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ffd50
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x21d5df0
inline const GameCore::Definition::Adjacency_YieldChange * Improvement_Adjacency::GetYieldChangeReference() const {
    return m_YieldChangeReference;
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::Improvement_Adjacency::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::Improvement_Adjacency::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Improvement_Adjacency::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {
inline void Improvement_Adjacency::SetYieldChangeReference(const GameCore::Definition::Adjacency_YieldChange * yieldChangeReference) { m_YieldChangeReference = yieldChangeReference; }
}
namespace GameCore::Definition {
inline void Improvement_Adjacency::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * Improvement_Adjacency::GetYieldChangeId() const { return m_YieldChangeId.c_str(); }
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21ffd60
void ResolveReferences_Improvement_AdjacencyYieldChangeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_AdjacencyCollection & improvement_Adjacency, const GameCore::Definition::Adjacency_YieldChangeCollection & adjacency_YieldChangeDefinitions);

} // namespace GameCore::Definition
