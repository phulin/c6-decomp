#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class BoostName : public IProperties {
public:
    std::string m_BoostType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_BoostTypeHash{};

    // Linux XP2 RVA 0x2284330
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2224620
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22b01c0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22b06e0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_BoostTypeHash; }
    // Linux XP2 RVA 0x2224630
    void SetBoostValue(std::int32_t boostValue) { m_BoostValue = boostValue; }

    std::int32_t m_BoostValue{};

    // Linux XP2 RVA 0x1fccba0
    [[nodiscard]] std::int32_t GetBoostValue() const { return m_BoostValue; }

    void SetBoostType(const char * boostType);
    // XP2 declaration 0x22245e0
    static void Construct();
    // XP2 declaration 0x2278e40
    // XP2 declaration 0x2278e70
    void Destruct();
    // XP2 declaration 0x231af60
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
