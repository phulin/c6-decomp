#include "GameCore/Definition/RandomEvent_Frequency.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209230
void RandomEvent_Frequency::SetRandomEventType(const char* randomEventType) {
    m_RandomEventType = randomEventType ? randomEventType : "";
    m_RandomEventTypeHash = randomEventType ? GameCore::Utilities::MakeHash(randomEventType) : 0;
}

// Linux XP2 RVA 0x2209270
void RandomEvent_Frequency::SetRealismSettingType(const char* realismSettingType) {
    m_RealismSettingType = realismSettingType ? realismSettingType : "";
    m_RealismSettingTypeHash = realismSettingType ? GameCore::Utilities::MakeHash(realismSettingType) : 0;
}

// Linux XP2 RVA 0x2245df0
RandomEvent_Frequency::RandomEvent_Frequency() = default;

// Linux XP2 RVA 0x227f680
// Linux XP2 RVA 0x227f6b0
RandomEvent_Frequency::~RandomEvent_Frequency() = default;

// Linux XP2 RVA 0x231dab0
void RandomEvent_Frequency::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
