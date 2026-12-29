#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Player/BeliefYield.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2b5d080
IStream& operator>>(IStream& stream, GameCore::Player::BeliefYield& value) {
    int version;
    stream >> version;
    stream >> value.m_eBeliefYield;
    stream >> value.m_eYield;
    stream >> value.m_iAmount;
    stream >> value.m_iPerXItems;
    ReadVersioned(stream, value.m_eDistrict, version, 5, static_cast<GameCore::DistrictTypes>(-1));
    return stream;
}

} // namespace Serialization
