#include "GameCore/AI/UnitEfficiencyInfo.hpp"
#include "GameCore/AI/UnitProduction.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/UnitProduction.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x21bcce0
OStream& operator<<(OStream& stream, const GameCore::AI::UnitProduction& value) {
    const int version = 1;
    stream << version;
    stream << value.m_player->GetID();
    stream << value.m_offenseUnits;
    stream << value.m_hasTargets;
    return stream;
}

// Linux XP2 RVA 0x21bcd40
IStream& operator>>(IStream& stream, GameCore::AI::UnitProduction& value) {
    int version;
    stream >> version;
    int player;
    stream >> player;
    value.m_player = &GameCore::Player::Manager::GetInstance().GetPlayer(GameCore::PlayerTypes(player));
    stream >> value.m_offenseUnits;
    stream >> value.m_hasTargets;
    return stream;
}

} // namespace Serialization
