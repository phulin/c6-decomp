#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class BoostName : public IProperties {
public:
    std::int32_t m_BoostValue{};

    // Linux XP2 RVA 0x1fccba0
    [[nodiscard]] std::int32_t GetBoostValue() const { return m_BoostValue; }

public:
    // XP2 declaration 0x21ec570
    void SetBoostType(const char * boostType);
    // XP2 declaration 0x22245e0
    static void Construct();
    // XP2 declaration 0x2224620
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2224630
    void SetBoostValue(int32_t boostValue);
    // XP2 declaration 0x2278e40
    // XP2 declaration 0x2278e70
    void Destruct();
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
};
}
