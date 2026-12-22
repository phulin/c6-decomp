#include "GameCore/Game/History/Manager.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 2;

// Linux XP2 RVA 0x29d9e40
OStream& operator<<(OStream& stream, const GameCore::Game::History::Manager& value) {
    stream << CurrentVersion;
    stream << value.m_vkMomentList;
    stream << value.m_iTotalMomentsRecorded;
    return stream;
}

} // namespace Serialization
