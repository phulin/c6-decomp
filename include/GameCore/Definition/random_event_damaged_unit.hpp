#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class RandomEvent_DamagedUnit : public IProperties {
public:
    std::string m_RandomEventType{};
    std::string m_UnitType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2245d70
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22f9340
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    std::uint32_t m_RandomEventTypeHash{};
    std::uint32_t m_UnitTypeHash{};

    // Linux XP2 RVA 0x2a13960
    [[nodiscard]] std::uint32_t GetRandomEventTypeHash() const { return m_RandomEventTypeHash; }
    // Linux XP2 RVA 0x2a13950
    [[nodiscard]] std::uint32_t GetUnitTypeHash() const { return m_UnitTypeHash; }

    void SetRandomEventType(const char * randomEventType);
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x2245d10
    static void Construct();
    // XP2 declaration 0x227f5e0
    // XP2 declaration 0x227f610
    void Destruct();
    // XP2 declaration 0x231da50
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
