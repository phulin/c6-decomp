#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Adjacency_YieldChange; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class District_Adjacency final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_DistrictType;
    ::String::Basic m_YieldChangeId;
    const GameCore::Definition::Adjacency_YieldChange * m_YieldChangeReference;
public:
    // XP2 declaration 0x2230220
    District_Adjacency() = default;
    // XP2 declaration 0x227b0f0
    // XP2 declaration 0x227b120
    District_Adjacency(const GameCore::Definition::District_Adjacency &);
    District_Adjacency(GameCore::Definition::District_Adjacency &&);
    GameCore::Definition::District_Adjacency & operator=(const GameCore::Definition::District_Adjacency &);
    GameCore::Definition::District_Adjacency & operator=(GameCore::Definition::District_Adjacency &&);
    // XP2 declaration 0x228d610
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2230280
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c3350
    void SetCollectionIndex(uint32 index);
    const char * GetDistrictType() const;
    // XP2 declaration 0x21f5460
    void SetDistrictType(const char * districtType);
    const char * GetYieldChangeId() const;
    // XP2 declaration 0x21f5480
    void SetYieldChangeId(const char * yieldChangeId);
    // XP2 declaration 0x21d5820
    const GameCore::Definition::Adjacency_YieldChange * GetYieldChangeReference() const;
    // XP2 declaration 0x228faa0
    void SetYieldChangeReference(const GameCore::Definition::Adjacency_YieldChange * yieldChangeReference);
    // XP2 declaration 0x231ba60
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class District_Adjacency; }

namespace GameCore::Definition {

class District_AdjacencyCollectionBuilder {
public:
    // XP2 declaration 0x21f54a0
    static GameCore::Definition::District_Adjacency * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f5540
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f5550
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x21d5820
inline const Adjacency_YieldChange * District_Adjacency::GetYieldChangeReference() const {
    return m_YieldChangeReference;
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::District_Adjacency::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::District_Adjacency::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::District_Adjacency::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {
inline void District_Adjacency::SetYieldChangeReference(const GameCore::Definition::Adjacency_YieldChange * change) {
    m_YieldChangeReference = change;
}
}
namespace GameCore::Definition {
inline void District_Adjacency::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21f5560
void ResolveReferences_District_AdjacencyYieldChangeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::District_AdjacencyCollection & district_Adjacency, const GameCore::Definition::Adjacency_YieldChangeCollection & adjacency_YieldChangeDefinitions);

} // namespace GameCore::Definition
