#include "GameCore/Game/Climate/CarbonSequestered.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/Climate/CarbonSequestered.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_Climate_CarbonSequestered = 28;

// Linux XP2 RVA 0x29670c0
OStream& operator<<(OStream& stream, const GameCore::Game::Climate::CarbonSequestered& value) {
    stream << CurrentVersion_Game_Climate_CarbonSequestered;
    EnumToStream(stream, value.m_ePlayer);
    stream << value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x2967100
IStream& operator>>(IStream& stream, GameCore::Game::Climate::CarbonSequestered& value) {
    int version;
    stream >> version;
    EnumFromStream(stream, value.m_ePlayer);
    stream >> value.m_iAmount;
    return stream;
}

} // namespace Serialization
