#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Technology; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~TechnologyPrereq();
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
