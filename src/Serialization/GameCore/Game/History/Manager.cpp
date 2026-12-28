#include "GameCore/Game/History/Manager.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/History/Manager.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_History_Manager = 2;

// Linux XP2 RVA 0x29d9e40
OStream& operator<<(OStream& stream, const GameCore::Game::History::Manager& value) {
    stream << CurrentVersion_Game_History_Manager;
    stream << value.m_vkMomentList;
    stream << value.m_iTotalMomentsRecorded;
    return stream;
}

} // namespace Serialization

namespace Serialization {

// Linux XP2 RVA 0x29d9e90
IStream& operator>>(IStream& stream, GameCore::Game::History::Manager& value) {
    int version;
    stream >> version;
    stream >> value.m_vkMomentList;
    ReadVersioned(stream, value.m_iTotalMomentsRecorded, version, 2, 0);
    return stream;
}

} // namespace Serialization
