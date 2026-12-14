#include "GameCore/Definition/RandomEvent_Damage.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2208ca0
void RandomEvent_Damage::SetDamageType(const char* damageType) {
    m_DamageType = damageType ? damageType : "";
    m_DamageTypeHash = damageType ? GameCore::Utilities::MakeHash(damageType) : 0;
}

// Linux XP2 RVA 0x2208ce0
void RandomEvent_Damage::SetRandomEventType(const char* randomEventType) {
    m_RandomEventType = randomEventType ? randomEventType : "";
    m_RandomEventTypeHash = randomEventType ? GameCore::Utilities::MakeHash(randomEventType) : 0;
}

// Linux XP2 RVA 0x2245b00
RandomEvent_Damage::RandomEvent_Damage() = default;

// Linux XP2 RVA 0x227f590
// Linux XP2 RVA 0x227f5c0
RandomEvent_Damage::~RandomEvent_Damage() = default;

// Linux XP2 RVA 0x231da20
void RandomEvent_Damage::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
