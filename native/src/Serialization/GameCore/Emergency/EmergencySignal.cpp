#include "GameCore/Emergency/EmergencySignal.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int SignalStructCurrentVersion = 1;

// Linux XP2 RVA 0x292a200
OStream& operator<<(OStream& stream, const GameCore::Emergency::EmergencySignal& value) {
    stream << SignalStructCurrentVersion;
    stream << value.ePlayer;
    stream << value.eEmergency;
    stream << value.eTarget;
    stream << value.iStartingTurn;
    stream << static_cast<int>(value.eEvent);
    return stream;
}

} // namespace Serialization
