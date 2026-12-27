#include "FixedPointT.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/AI/ResolutionAnalysis.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Resolution.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/ResolutionAnalysis.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2028950
OStream& operator<<(OStream& stream, const GameCore::AI::ResolutionAnalysis& value) {
    const unsigned int version = 2;
    stream << version;
    stream << value.m_player->GetID();
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_resolution),
                     GameCore::Definitions::GetResolutionDefinitions());
    stream << value.m_value;
    stream << value.m_optionOneValue;
    stream << value.m_optionTwoValue;
    stream << value.m_bestOption;
    return stream;
}

// Linux XP2 RVA 0x20289e0
IStream& operator>>(IStream& stream, GameCore::AI::ResolutionAnalysis& value) {
    unsigned int version;
    stream >> version;
    GameCore::PlayerTypes player;
    stream >> player;
    value.m_player = &GameCore::Player::Manager::GetInstance().GetPlayer(player);
    value.m_resolution = static_cast<GameCore::ResolutionTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetResolutionDefinitions()));
    stream >> value.m_value;
    ReadVersioned(stream, value.m_optionOneValue, version, 2, GameCore::FixedPoint(0));
    ReadVersioned(stream, value.m_optionTwoValue, version, 2, GameCore::FixedPoint(0));
    ReadVersioned(stream, value.m_bestOption, version, 2, 0);
    value.Initialize(value.m_resolution, value.m_player);
    return stream;
}

} // namespace Serialization
