#include "GameCore/FalloutDamages.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/Fallout/Manager.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_Fallout_Manager = 4;

// Linux XP2 RVA 0x29a8130
OStream& operator<<(OStream& stream, const GameCore::Game::Fallout::Manager& value) {
    stream << CurrentVersion_Game_Fallout_Manager;
    stream << value.m_Plots;
    stream << value.m_aNuclearReactors;
    stream << value.m_damageOverride;
    return stream;
}

// Linux XP2 RVA 0x29a8190
IStream& operator>>(IStream& stream, GameCore::Game::Fallout::Manager& value) {
    int version;
    stream >> version;
    stream >> value.m_Plots;
    if (version >= 3) stream >> value.m_aNuclearReactors;
    ReadVersioned(stream, value.m_damageOverride, version, 4,
                  GameCore::FalloutDamages::USE_FALLOUT_DEFAULT);
    return stream;
}

} // namespace Serialization
