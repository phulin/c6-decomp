#include "GameCore/Game/Fallout/Manager.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 4;

// Linux XP2 RVA 0x29a8130
OStream& operator<<(OStream& stream, const GameCore::Game::Fallout::Manager& value) {
    stream << CurrentVersion;
    stream << value.m_Plots;
    stream << value.m_aNuclearReactors;
    stream << value.m_damageOverride;
    return stream;
}

} // namespace Serialization
