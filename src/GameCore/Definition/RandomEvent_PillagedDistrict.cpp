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


namespace GameCore::Definition {

    // Linux XP2 RVA 0x22460a0
    void RandomEvent_PillagedDistrict::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22fa540
    void RandomEvent_PillagedDistrict::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2a138e0
    [[nodiscard]] std::uint32_t RandomEvent_PillagedDistrict::GetDistrictTypeHash() const { return m_DistrictTypeHash; }

    // Linux XP2 RVA 0x2a138d0
    [[nodiscard]] std::uint32_t RandomEvent_PillagedDistrict::GetRandomEventTypeHash() const { return m_RandomEventTypeHash; }

}
