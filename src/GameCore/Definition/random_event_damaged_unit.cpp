#include "GameCore/Definition/random_event_damaged_unit.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2208fb0
void RandomEvent_DamagedUnit::SetRandomEventType(const char* randomEventType) {
    m_RandomEventType = randomEventType ? randomEventType : "";
    m_RandomEventTypeHash = randomEventType ? c6::initialization::MakeHash(randomEventType) : 0;
}

// Linux XP2 RVA 0x2208ff0
void RandomEvent_DamagedUnit::SetUnitType(const char* unitType) {
    m_UnitType = unitType ? unitType : "";
    m_UnitTypeHash = unitType ? c6::initialization::MakeHash(unitType) : 0;
}

// Linux XP2 RVA 0x2245d10
RandomEvent_DamagedUnit::RandomEvent_DamagedUnit() = default;

// Linux XP2 RVA 0x227f5e0
// Linux XP2 RVA 0x227f610
RandomEvent_DamagedUnit::~RandomEvent_DamagedUnit() = default;

// Linux XP2 RVA 0x231da50
void RandomEvent_DamagedUnit::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
