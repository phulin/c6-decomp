#include "GameCore/Definition/RandomEvent_DamagedUnit.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2208fb0
void RandomEvent_DamagedUnit::SetRandomEventType(const char* randomEventType) {
    m_RandomEventType = randomEventType ? randomEventType : "";
    m_RandomEventTypeHash = randomEventType ? GameCore::Utilities::MakeHash(randomEventType) : 0;
}

// Linux XP2 RVA 0x2208ff0
void RandomEvent_DamagedUnit::SetUnitType(const char* unitType) {
    m_UnitType = unitType ? unitType : "";
    m_UnitTypeHash = unitType ? GameCore::Utilities::MakeHash(unitType) : 0;
}

// Linux XP2 RVA 0x2245d10
RandomEvent_DamagedUnit::RandomEvent_DamagedUnit() = default;

// Linux XP2 RVA 0x227f5e0
// Linux XP2 RVA 0x227f610
RandomEvent_DamagedUnit::~RandomEvent_DamagedUnit() = default;

// Linux XP2 RVA 0x231da50
void RandomEvent_DamagedUnit::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2245d70
    void RandomEvent_DamagedUnit::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22f9340
    void RandomEvent_DamagedUnit::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2a13960
    [[nodiscard]] std::uint32_t RandomEvent_DamagedUnit::GetRandomEventTypeHash() const { return m_RandomEventTypeHash; }

    // Linux XP2 RVA 0x2a13950
    [[nodiscard]] std::uint32_t RandomEvent_DamagedUnit::GetUnitTypeHash() const { return m_UnitTypeHash; }

}
