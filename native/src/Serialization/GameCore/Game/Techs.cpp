#include "FAutoVariableAccess.inl"
#include "GameCore/Game/Techs.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 3;

// Linux XP2 RVA 0x2a2c1b0
OStream& operator<<(OStream& stream, const GameCore::Game::Techs& value) {
    stream << CurrentVersion;
    stream << value.m_vTechNodes.get();
    stream << value.m_vActiveTechs.get();
    return stream;
}

} // namespace Serialization
