#include "GameCore/FreeCities/Instance.hpp"
#include "GameCore/IndexList.inl"
#include "GameCore/InvalidID.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/ParentPtr.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/FreeCities/Instance.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x294b990
OStream& operator<<(OStream& stream, const GameCore::FreeCities::Instance& value) {
    int version = 5;
    stream << version;
    stream << value.m_player->GetID();
    stream << value.m_cityIndex;
    stream << value.m_cityLocation;
    stream << value.m_living;
    stream << value.m_turnsSinceLastUnit;
    stream << value.m_iUrbanDefenses;
    stream << value.m_retaliationTarget;
    stream << value.m_retaliationBehaviorTree;
    stream << value.m_buildableUnits;
    stream << value.m_buildableWalls;
    return stream;
}

// Linux XP2 RVA 0x294ba50
IStream& operator>>(IStream& stream, GameCore::FreeCities::Instance& value) {
    int version;
    stream >> version;

    GameCore::PlayerTypes player;
    stream >> player;
    value.m_player = &GameCore::Player::Manager::GetInstance().GetPlayer(player);

    stream >> value.m_cityIndex;
    stream >> value.m_cityLocation;
    stream >> value.m_living;
    ReadVersioned(stream, value.m_turnsSinceLastUnit, version, 2, 0);
    ReadVersioned(stream, value.m_iUrbanDefenses, version, 5, 0);
    ReadVersioned(stream, value.m_retaliationTarget, version, 4, GameCore::PlayerTypes(-1));
    ReadVersioned(stream, value.m_retaliationBehaviorTree, version, 4, GameCore::INVALID_ID);

    value.m_buildableUnits.Reset();
    stream >> value.m_buildableUnits;
    ReadVersioned(stream, value.m_buildableWalls, version, 3, value.m_buildableWalls);
    return stream;
}

} // namespace Serialization
