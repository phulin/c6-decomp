#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Player/PromiseData.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2a9be90
IStream& operator>>(IStream& stream, GameCore::Player::PromiseData& value) {
    int version;
    stream >> version;
    stream >> value.m_TurnMade;
    stream >> value.m_bPromiseSkipped;
    stream >> value.m_bPromiseBroken;
    ReadVersioned(stream, value.m_bPromiseBrokenNotificationSent, version, 43, false);
    ReadVersioned(stream, value.m_bPromiseReportRepeatOffense, version, 44, false);
    stream >> value.m_TurnBroken;
    return stream;
}

} // namespace Serialization
