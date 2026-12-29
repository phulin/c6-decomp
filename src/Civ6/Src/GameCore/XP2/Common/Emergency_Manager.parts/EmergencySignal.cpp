#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Emergency/EmergencySignal.cpp.h"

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

// Linux XP2 RVA 0x292a270
IStream& operator>>(IStream& stream, GameCore::Emergency::EmergencySignal& value) {
    int version;
    stream >> version;
    if (version > 0) {
        stream >> value.ePlayer;
        stream >> value.eEmergency;
        stream >> value.eTarget;
        stream >> value.iStartingTurn;
        int event;
        stream >> event;
        value.eEvent = static_cast<GameCore::Events::EventTypes>(event);
    }
    return stream;
}

} // namespace Serialization
