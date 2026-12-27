#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Civic; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~CivicPrereq();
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
