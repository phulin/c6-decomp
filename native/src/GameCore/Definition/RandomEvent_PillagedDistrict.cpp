#include "String/BasicT.inl"
#include "GameCore/Definition/RandomEvent_PillagedDistrict.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x22460a0
void GameCore::Definition::RandomEvent_PillagedDistrict::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22fa540
void GameCore::Definition::RandomEvent_PillagedDistrict::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2a138d0
uint32 GameCore::Definition::RandomEvent_PillagedDistrict::GetRandomEventTypeHash() const {
    return m_RandomEventTypeHash;
}

// Linux XP2 RVA 0x2a138e0
uint32 GameCore::Definition::RandomEvent_PillagedDistrict::GetDistrictTypeHash() const {
    return m_DistrictTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209900
void RandomEvent_PillagedDistrict::SetDistrictType(const char * districtType) {
    if (districtType) {
        m_DistrictType = districtType;
        m_DistrictTypeHash = GameCore::Utilities::MakeHash(districtType);
    } else {
        m_DistrictType.Empty();
        m_DistrictTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2209940
void RandomEvent_PillagedDistrict::SetRandomEventType(const char * randomEventType) {
    if (randomEventType) {
        m_RandomEventType = randomEventType;
        m_RandomEventTypeHash = GameCore::Utilities::MakeHash(randomEventType);
    } else {
        m_RandomEventType.Empty();
        m_RandomEventTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231db70
void RandomEvent_PillagedDistrict::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2246040
RandomEvent_PillagedDistrict::RandomEvent_PillagedDistrict() = default;

// Linux XP2 RVA 0x227f7d0
// Linux XP2 RVA 0x227f800
RandomEvent_PillagedDistrict::~RandomEvent_PillagedDistrict() = default;

} // namespace GameCore::Definition
