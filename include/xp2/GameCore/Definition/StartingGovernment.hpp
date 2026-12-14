#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class StartingGovernment : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2218aa0
    void SetEra(const char * era);
    // XP2 declaration 0x2218ac0
    void SetGovernment(const char * government);
    // XP2 declaration 0x226fce0
    StartingGovernment();
    // XP2 declaration 0x226fd40
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x226fd50
    void SetIsChange(bool change);
    // XP2 declaration 0x2280780
    // XP2 declaration 0x22807b0
    virtual ~StartingGovernment();
    // XP2 declaration 0x2291e70
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2308230
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231e6e0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x23212f0
    void SetEraReference(const GameCore::Definition::Era * eraReference);
    // XP2 declaration 0x2321320
    void SetGovernmentReference(const GameCore::Definition::Government * governmentReference);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_Era;  // 0x18
    String::Basic m_Government;  // 0x20
    bool m_Change;  // 0x28
    const GameCore::Definition::Era * m_EraReference;  // 0x30
    const GameCore::Definition::Government * m_GovernmentReference;  // 0x38
};

} // namespace xp2::GameCore::Definition
