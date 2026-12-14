#include "GameCore/Definition/random_event_frequency.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209230
void RandomEvent_Frequency::SetRandomEventType(const char* randomEventType) {
    m_RandomEventType = randomEventType ? randomEventType : "";
    m_RandomEventTypeHash = randomEventType ? c6::initialization::MakeHash(randomEventType) : 0;
}

// Linux XP2 RVA 0x2209270
void RandomEvent_Frequency::SetRealismSettingType(const char* realismSettingType) {
    m_RealismSettingType = realismSettingType ? realismSettingType : "";
    m_RealismSettingTypeHash = realismSettingType ? c6::initialization::MakeHash(realismSettingType) : 0;
}

// Linux XP2 RVA 0x2245df0
RandomEvent_Frequency::RandomEvent_Frequency() = default;

// Linux XP2 RVA 0x227f680
// Linux XP2 RVA 0x227f6b0
RandomEvent_Frequency::~RandomEvent_Frequency() = default;

// Linux XP2 RVA 0x231dab0
void RandomEvent_Frequency::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
