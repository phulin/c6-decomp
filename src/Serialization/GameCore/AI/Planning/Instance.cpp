#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/Planning/Instance.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x21b7420
OStream& operator<<(OStream& stream, const GameCore::AI::Planning::Instance& value) {
    const unsigned int version = 2;
    stream << version;
    stream << value.m_unit->GetOwner();
    stream << value.m_unit->GetID();
    stream << value.m_turnsToSearch;
    stream << value.m_combatRange;
    stream << value.m_hasKill;
    return stream;
}

// Linux XP2 RVA 0x21b74b0
IStream& operator>>(IStream& stream, GameCore::AI::Planning::Instance& value) {
    unsigned int version;
    stream >> version;
    GameCore::PlayerTypes player;
    ReadVersioned(stream, player, version, 2, GameCore::PlayerTypes(-1));
    int unitId;
    stream >> unitId;
    if (player != GameCore::PlayerTypes(-1)) {
        value.m_unit = GameCore::Unit::CManager::EditUnit(
            GameCore::Player::ComponentID(player, unitId, GameCore::Player::ComponentID::UNIT));
    }
    stream >> value.m_turnsToSearch;
    stream >> value.m_combatRange;
    stream >> value.m_hasKill;
    return stream;
}

} // namespace Serialization
