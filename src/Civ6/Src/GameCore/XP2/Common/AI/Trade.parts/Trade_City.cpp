#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/Trade/City.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x21b4620
OStream& operator<<(OStream& stream, const GameCore::AI::Trade::City& value) {
    const int version = 3;
    stream << version;
    stream << value.m_city->GetComponentID();
    stream << value.m_curTradeRoutes;
    stream << value.m_curTradeUnits;
    stream << value.m_tradeConnectedCities;
    stream << value.m_knownFailedConnections;
    return stream;
}

// Linux XP2 RVA 0x21b46a0
IStream& operator>>(IStream& stream, GameCore::AI::Trade::City& value) {
    int version;
    stream >> version;
    GameCore::Player::CityID city;
    stream >> city;
    value.m_city = GameCore::City::CManager::EditCity(city);
    stream >> value.m_curTradeRoutes;
    stream >> value.m_curTradeUnits;
    if (version <= 2) {
        decltype(value.m_knownFailedConnections) connectedCities;
        stream >> connectedCities;
    } else {
        stream >> value.m_tradeConnectedCities;
    }
    ReadVersioned(stream, value.m_knownFailedConnections, version, 2, value.m_knownFailedConnections);
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/Trade/Player.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x21b4770
OStream& operator<<(OStream& stream, const GameCore::AI::Trade::Player& value) {
    const int version = 3;
    stream << version;
    stream << value.m_player->GetID();
    stream << value.m_controlId;
    stream << value.m_bestTechDrivenRoad;
    stream << value.m_turnsSinceRailroadTree;
    return stream;
}

// Linux XP2 RVA 0x21b47e0
IStream& operator>>(IStream& stream, GameCore::AI::Trade::Player& value) {
    int version;
    stream >> version;
    GameCore::PlayerTypes player;
    EnumFromStream(stream, player);
    value.m_player = &GameCore::Context::Globals::GetPlayer(player);
    stream >> value.m_controlId;
    ReadVersioned(stream, value.m_bestTechDrivenRoad, version, 2, GameCore::RouteTypes(-1));
    ReadVersioned(stream, value.m_turnsSinceRailroadTree, version, 3, -1);
    value.m_Initialized = true;
    return stream;
}

} // namespace Serialization
