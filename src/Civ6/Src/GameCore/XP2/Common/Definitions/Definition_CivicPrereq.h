#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Civic; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class CivicPrereq final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_Civic;
    ::String::Basic m_PrereqCivic;
    const GameCore::Definition::Civic * m_CivicReference;
    const GameCore::Definition::Civic * m_PrereqCivicReference;
public:
    // XP2 declaration 0x2229510
    CivicPrereq() = default;
    // XP2 declaration 0x2279c30
    // XP2 declaration 0x2279c60
    CivicPrereq(const GameCore::Definition::CivicPrereq &);
    CivicPrereq(GameCore::Definition::CivicPrereq &&);
    GameCore::Definition::CivicPrereq & operator=(const GameCore::Definition::CivicPrereq &);
    GameCore::Definition::CivicPrereq & operator=(GameCore::Definition::CivicPrereq &&);
    // XP2 declaration 0x2288f60
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2229570
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b6ee0
    void SetCollectionIndex(uint32 index);
    const char * GetCivic() const;
    // XP2 declaration 0x21ef600
    void SetCivic(const char * civic);
    const char * GetPrereqCivic() const;
    // XP2 declaration 0x21ef620
    void SetPrereqCivic(const char * prereqCivic);
    const GameCore::Definition::Civic * GetCivicReference() const;
    // XP2 declaration 0x2289630
    void SetCivicReference(const GameCore::Definition::Civic * civicReference);
    // XP2 declaration 0x2520100
    const GameCore::Definition::Civic * GetPrereqCivicReference() const;
    // XP2 declaration 0x2289660
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x231b310
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class CivicPrereq; }

namespace GameCore::Definition {

class CivicPrereqCollectionBuilder {
public:
    // XP2 declaration 0x21ef640
    static GameCore::Definition::CivicPrereq * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ef6e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ef6f0
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x2520100
inline const GameCore::Definition::Civic * CivicPrereq::GetPrereqCivicReference() const { return m_PrereqCivicReference; }

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::CivicPrereq::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::CivicPrereq::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::CivicPrereq::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {
inline void CivicPrereq::SetCivicReference(const GameCore::Definition::Civic * civicReference) { m_CivicReference = civicReference; }
}
namespace GameCore::Definition {
inline void CivicPrereq::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }
}
namespace GameCore::Definition {
inline void CivicPrereq::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21ef700
void ResolveReferences_CivicPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicPrereqCollection & civicPrereq, const GameCore::Definition::CivicCollection & civicDefinitions);
// XP2 declaration 0x21ef710
void ResolveReferences_CivicPrereqPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicPrereqCollection & civicPrereq, const GameCore::Definition::CivicCollection & civicDefinitions);

} // namespace GameCore::Definition
