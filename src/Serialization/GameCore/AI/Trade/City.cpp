#include "GameCore/City/CManager.hpp"
#include "Types/Vector.inl"
#include "GameCore/AI/Trade/City.hpp"
#include "GameCore/AI/Trade/CityTradeConnection.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "Serialization/FieldStreams.inl"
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
