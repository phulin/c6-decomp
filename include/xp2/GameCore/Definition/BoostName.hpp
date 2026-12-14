#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class BoostName : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21ec570
    void SetBoostType(const char * boostType);
    // XP2 declaration 0x22245e0
    BoostName();
    // XP2 declaration 0x2224620
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2224630
    void SetBoostValue(int32_t boostValue);
    // XP2 declaration 0x2278e40
    // XP2 declaration 0x2278e70
    virtual ~BoostName();
    // XP2 declaration 0x2284330
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22b01c0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22b06e0
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231af60
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231af90
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_BoostTypeHash;  // 0x18
    int32_t m_BoostValue;  // 0x1c
    String::Basic m_BoostType;  // 0x20
};

} // namespace xp2::GameCore::Definition
