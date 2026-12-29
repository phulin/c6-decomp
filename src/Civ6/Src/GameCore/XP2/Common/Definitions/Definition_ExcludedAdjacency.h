#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Trait; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class ExcludedAdjacency final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_TraitType;
    ::String::Basic m_YieldChangeId;
    const GameCore::Definition::Trait * m_TraitReference;
public:
    // XP2 declaration 0x2232fb0
    ExcludedAdjacency() = default;
    // XP2 declaration 0x227bb00
    // XP2 declaration 0x227bb30
    ExcludedAdjacency(const GameCore::Definition::ExcludedAdjacency &);
    ExcludedAdjacency(GameCore::Definition::ExcludedAdjacency &&);
    GameCore::Definition::ExcludedAdjacency & operator=(const GameCore::Definition::ExcludedAdjacency &);
    GameCore::Definition::ExcludedAdjacency & operator=(GameCore::Definition::ExcludedAdjacency &&);
    // XP2 declaration 0x2292820
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2233010
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c9ce0
    void SetCollectionIndex(uint32 index);
    const char * GetTraitType() const;
    // XP2 declaration 0x21f82f0
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x2a41490
    const char * GetYieldChangeId() const;
    // XP2 declaration 0x21f8310
    void SetYieldChangeId(const char * yieldChangeId);
    // XP2 declaration 0x2a414b0
    const GameCore::Definition::Trait * GetTraitReference() const;
    // XP2 declaration 0x2292840
    void SetTraitReference(const GameCore::Definition::Trait * traitReference);
    // XP2 declaration 0x231be90
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class ExcludedAdjacency; }

namespace GameCore::Definition {

class ExcludedAdjacencyCollectionBuilder {
public:
    // XP2 declaration 0x21f8330
    static GameCore::Definition::ExcludedAdjacency * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f83d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f83e0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::ExcludedAdjacency::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::ExcludedAdjacency::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::ExcludedAdjacency::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {
inline void ExcludedAdjacency::SetTraitReference(const GameCore::Definition::Trait * traitReference) { m_TraitReference = traitReference; }
}
namespace GameCore::Definition {
inline void ExcludedAdjacency::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * ExcludedAdjacency::GetYieldChangeId() const { return m_YieldChangeId.c_str(); }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Trait * ExcludedAdjacency::GetTraitReference() const { return m_TraitReference; }
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21f83f0
void ResolveReferences_ExcludedAdjacencyTraitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ExcludedAdjacencyCollection & excludedAdjacency, const GameCore::Definition::TraitCollection & traitDefinitions);

} // namespace GameCore::Definition
