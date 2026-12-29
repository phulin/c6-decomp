#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Emergency/Manager.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x292a320
IStream& operator>>(IStream& stream, GameCore::Emergency::Manager& value) {
    int version;
    stream >> version;
    ReadVersioned(stream, value.m_Emergencies, version, 2, value.m_Emergencies);
    ReadVersioned(stream, value.m_EmergencySignals, version, 3, value.m_EmergencySignals);
    return stream;
}

} // namespace Serialization

namespace Serialization {

static const int ManagerCurrentVersion = 3;

// Linux XP2 RVA 0x292a2e0
OStream& operator<<(OStream& stream, const GameCore::Emergency::Manager& value) {
    stream << ManagerCurrentVersion;
    stream << value.m_Emergencies;
    stream << value.m_EmergencySignals;
    return stream;
}

} // namespace Serialization
