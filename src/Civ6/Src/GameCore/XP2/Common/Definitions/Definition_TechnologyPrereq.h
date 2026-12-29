#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Technology; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class TechnologyPrereq final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_PrereqTech;
    ::String::Basic m_Technology;
    const GameCore::Definition::Technology * m_PrereqTechReference;
    const GameCore::Definition::Technology * m_TechnologyReference;
public:
    // XP2 declaration 0x2271aa0
    TechnologyPrereq() = default;
    // XP2 declaration 0x2280be0
    // XP2 declaration 0x2280c10
    TechnologyPrereq(const GameCore::Definition::TechnologyPrereq &);
    TechnologyPrereq(GameCore::Definition::TechnologyPrereq &&);
    GameCore::Definition::TechnologyPrereq & operator=(const GameCore::Definition::TechnologyPrereq &);
    GameCore::Definition::TechnologyPrereq & operator=(GameCore::Definition::TechnologyPrereq &&);
    // XP2 declaration 0x2322440
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2271b00
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x230ae90
    void SetCollectionIndex(uint32 index);
    const char * GetPrereqTech() const;
    // XP2 declaration 0x22198e0
    void SetPrereqTech(const char * prereqTech);
    const char * GetTechnology() const;
    // XP2 declaration 0x2219900
    void SetTechnology(const char * technology);
    // XP2 declaration 0x252ad50
    const GameCore::Definition::Technology * GetPrereqTechReference() const;
    // XP2 declaration 0x23227a0
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    const GameCore::Definition::Technology * GetTechnologyReference() const;
    // XP2 declaration 0x23227d0
    void SetTechnologyReference(const GameCore::Definition::Technology * technologyReference);
    // XP2 declaration 0x231e920
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class TechnologyPrereq; }

namespace GameCore::Definition {

class TechnologyPrereqCollectionBuilder {
public:
    // XP2 declaration 0x2219920
    static GameCore::Definition::TechnologyPrereq * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22199c0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22199d0
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x252ad50
inline const GameCore::Definition::Technology * TechnologyPrereq::GetPrereqTechReference() const { return m_PrereqTechReference; }

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
inline void GameCore::Definition::TechnologyPrereq::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::TechnologyPrereq::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::TechnologyPrereq::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}

namespace GameCore::Definition {
inline void TechnologyPrereq::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void TechnologyPrereq::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) { m_PrereqTechReference = prereqTechReference; }
}
namespace GameCore::Definition {
inline void TechnologyPrereq::SetTechnologyReference(const GameCore::Definition::Technology * technologyReference) { m_TechnologyReference = technologyReference; }
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2211d40
void ResolveReferences_TechnologyPrereqPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyPrereqCollection & technologyPrereq, const GameCore::Definition::TechnologyCollection & technologyDefinitions);
// XP2 declaration 0x2211d50
void ResolveReferences_TechnologyPrereqTechnologyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyPrereqCollection & technologyPrereq, const GameCore::Definition::TechnologyCollection & technologyDefinitions);

} // namespace GameCore::Definition
