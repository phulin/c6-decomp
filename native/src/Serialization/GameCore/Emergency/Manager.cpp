#include "GameCore/Emergency/EmergencySignal.hpp"
#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "Serialization/FieldStreams.inl"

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
