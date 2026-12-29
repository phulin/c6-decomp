#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Technology; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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

} // namespace GameCore::Definition

namespace GameCore::Definition {

// Linux XP2 RVA 0x252ad50
inline const GameCore::Definition::Technology * TechnologyPrereq::GetPrereqTechReference() const { return m_PrereqTechReference; }

} // namespace GameCore::Definition
