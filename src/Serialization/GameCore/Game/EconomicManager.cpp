#include "GameCore/Game/Economic/PlayerIndustry.hpp"
#include "GameCore/Game/Economic/ResourceMonopolySummary.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/Game/EconomicManager.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_EconomicManager = 2;

// Linux XP2 RVA 0x2646140
OStream& operator<<(OStream& stream, const GameCore::Game::Economic::ResourceMonopolySummary& value) {
    stream << CurrentVersion_Game_EconomicManager;
    stream << value.m_ePlayer;
    stream << value.m_iResourceAmount;
    return stream;
}

// Linux XP2 RVA 0x2646180
IStream& operator>>(IStream& stream, GameCore::Game::Economic::ResourceMonopolySummary& value) {
    int version;
    stream >> version;
    stream >> value.m_ePlayer;
    stream >> value.m_iResourceAmount;
    return stream;
}

// Linux XP2 RVA 0x26461c0
OStream& operator<<(OStream& stream, const GameCore::Game::Economic::PlayerIndustry& value) {
    stream << CurrentVersion_Game_EconomicManager;
    stream << value.m_ePlayer;
    stream << value.m_eResource;
    stream << value.m_bDisabled;
    return stream;
}

} // namespace Serialization
