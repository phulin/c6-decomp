#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/City/TourismModifier.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x287f840
IStream& operator>>(IStream& stream, GameCore::City::TourismModifier& value) {
    int version;
    stream >> version;
    stream >> value.m_eImprovement;
    stream >> value.m_eGreatWorkObject;
    stream >> value.m_bAffectsWonder;
    ReadVersioned(stream, value.m_bAffectsReligiousTourism, version, 11, false);
    stream >> value.m_iScalingFactor;
    ReadVersioned(stream, value.m_iTourismModifierID, version, 12, 0);
    return stream;
}

} // namespace Serialization
