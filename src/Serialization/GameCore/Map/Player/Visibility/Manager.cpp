#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/Map/Player/Visibility/Manager.cpp.h"

namespace Serialization {

static const int CurrentVersion_Map_Player_Visibility_Manager = 1;

// Linux XP2 RVA 0x2bc0f50
OStream& operator<<(OStream& stream, const GameCore::Map::Player::Visibility::Manager& value) {
    stream << CurrentVersion_Map_Player_Visibility_Manager;
    stream << value.m_uiPlayerCount;
    for (unsigned i = 0; i < value.m_uiPlayerCount; ++i) {
        EnumToStream(stream, value.GetVisibilityByIndex(i).GetPlayerID());
        stream << value.GetVisibilityByIndex(i);
    }
    return stream;
}

// Linux XP2 RVA 0x2bc0fe0
IStream& operator>>(IStream& stream, GameCore::Map::Player::Visibility::Manager& value) {
    int version;
    stream >> version;
    stream >> value.m_uiPlayerCount;
    for (unsigned i = 0; i < value.m_uiPlayerCount; ++i) {
        GameCore::PlayerTypes player;
        EnumFromStream(stream, player);
        value.InitializeIndex(i, player);
        stream >> value.EditVisibilityByIndex(i);
    }
    value.InitializeCachedValues();
    return stream;
}

} // namespace Serialization
