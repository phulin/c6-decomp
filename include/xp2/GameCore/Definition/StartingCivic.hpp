#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class StartingCivic : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22189a0
    void SetCivic(const char * civic);
    // XP2 declaration 0x22189c0
    void SetEra(const char * era);
    // XP2 declaration 0x226fa70
    StartingCivic();
    // XP2 declaration 0x226fad0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2280730
    // XP2 declaration 0x2280760
    virtual ~StartingCivic();
    // XP2 declaration 0x22892e0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2307f30
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231e6b0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x2321290
    void SetCivicReference(const GameCore::Definition::Civic * civicReference);
    // XP2 declaration 0x23212c0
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
