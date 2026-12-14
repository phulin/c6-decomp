#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class CivicPrereq : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2279c30
    // XP2 declaration 0x2279c60
    virtual ~CivicPrereq();
    // XP2 declaration 0x2288f60
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2289630
    void SetCivicReference(const GameCore::Definition::Civic * civicReference);
    // XP2 declaration 0x2289660
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x22b6ee0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b310
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_Civic;  // 0x18
    String::Basic m_PrereqCivic;  // 0x20
    const GameCore::Definition::Civic * m_CivicReference;  // 0x28
    const GameCore::Definition::Civic * m_PrereqCivicReference;  // 0x30
};

} // namespace xp2::GameCore::Definition
