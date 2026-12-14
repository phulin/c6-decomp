#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class StartingBoostedCivic : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2218540
    void SetCivic(const char * civic);
    // XP2 declaration 0x2218560
    void SetEra(const char * era);
    // XP2 declaration 0x226f0e0
    StartingBoostedCivic();
    // XP2 declaration 0x226f140
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2280630
    // XP2 declaration 0x2280660
    virtual ~StartingBoostedCivic();
    // XP2 declaration 0x2291740
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2307630
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231e620
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x2321110
    void SetCivicReference(const GameCore::Definition::Civic * civicReference);
    // XP2 declaration 0x2321140
    void SetEraReference(const GameCore::Definition::Era * eraReference);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_Civic;  // 0x18
    String::Basic m_Era;  // 0x20
    const GameCore::Definition::Civic * m_CivicReference;  // 0x28
    const GameCore::Definition::Era * m_EraReference;  // 0x30
};

} // namespace xp2::GameCore::Definition
