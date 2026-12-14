#include "GameCore/Definition/RandomEvent_PillagedDistrict.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209900
void RandomEvent_PillagedDistrict::SetDistrictType(const char* districtType) {
    m_DistrictType = districtType ? districtType : "";
    m_DistrictTypeHash = districtType ? GameCore::Utilities::MakeHash(districtType) : 0;
}

// Linux XP2 RVA 0x2209940
void RandomEvent_PillagedDistrict::SetRandomEventType(const char* randomEventType) {
    m_RandomEventType = randomEventType ? randomEventType : "";
    m_RandomEventTypeHash = randomEventType ? GameCore::Utilities::MakeHash(randomEventType) : 0;
}

// Linux XP2 RVA 0x2246040
RandomEvent_PillagedDistrict::RandomEvent_PillagedDistrict() = default;

// Linux XP2 RVA 0x227f7d0
// Linux XP2 RVA 0x227f800
RandomEvent_PillagedDistrict::~RandomEvent_PillagedDistrict() = default;

// Linux XP2 RVA 0x231db70
void RandomEvent_PillagedDistrict::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
