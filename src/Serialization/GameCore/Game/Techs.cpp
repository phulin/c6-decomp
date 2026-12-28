#include "FAutoVariableAccess.inl"
#include "GameCore/Game/Techs.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/Techs.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_Techs = 3;

// Linux XP2 RVA 0x2a2c1b0
OStream& operator<<(OStream& stream, const GameCore::Game::Techs& value) {
    stream << CurrentVersion_Game_Techs;
    stream << value.m_vTechNodes.get();
    stream << value.m_vActiveTechs.get();
    return stream;
}

// Linux XP2 RVA 0x2a2c200
IStream& operator>>(IStream& stream, GameCore::Game::Techs& value) {
    int version;
    stream >> version;
    value.ClearTechs();
    stream >> value.m_vTechNodes.edit();
    stream >> value.m_vActiveTechs.edit();
    value.ValidateTechs();
    return stream;
}

} // namespace Serialization
