#include "GameCore/AI/CitySiteEvaluation.hpp"
#include "GameCore/Context/Globals.hpp"
#include "Types/Vector.inl"
#include "GameCore/AI/CityPlanner.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/CityPlanner.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x211e990
OStream& operator<<(OStream& stream, const GameCore::AI::CityPlanner& value) {
    const unsigned int version = 2;
    stream << version;
    EnumToStream(stream, value.m_player->GetID());
    stream << value.m_expansionScore;
    stream << value.m_turnsSinceCityFounding;
    return stream;
}

// Linux XP2 RVA 0x211e9f0
IStream& operator>>(IStream& stream, GameCore::AI::CityPlanner& value) {
    unsigned int version;
    stream >> version;
    int player;
    stream >> player;
    value.m_player = &GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes(player));
    value.Initialize(value.m_player);
    stream >> value.m_expansionScore;
    stream >> value.m_turnsSinceCityFounding;
    if (version <= 1) {
        Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1, 0>> sites;
        stream >> sites;
    }
    return stream;
}

} // namespace Serialization
