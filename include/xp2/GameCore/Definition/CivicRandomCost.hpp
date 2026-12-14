#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class CivicRandomCost : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2279c80
    // XP2 declaration 0x2279cb0
    virtual ~CivicRandomCost();
    // XP2 declaration 0x22896a0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22896c0
    void SetCivicReference(const GameCore::Definition::Civic * civicReference);
    // XP2 declaration 0x22b71e0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b320
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    int32_t m_Cost;  // 0x18
    String::Basic m_CivicType;  // 0x20
    const GameCore::Definition::Civic * m_CivicReference;  // 0x28
};

} // namespace xp2::GameCore::Definition
