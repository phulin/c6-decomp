#include "GameCore/AI/BeliefAnalysis.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/BeliefAnalysis.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2171680
OStream& operator<<(OStream& stream, const GameCore::AI::BeliefAnalysis& value) {
    const int version = 1;
    stream << version;
    EnumToStream(stream, value.m_player->GetID());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_belief),
                     GameCore::Definitions::GetBeliefDefinitions());
    EnumToStream(stream, value.m_beliefClass);
    stream << value.m_isTaken;
    stream << value.m_expectedBonusValue;
    return stream;
}

// Linux XP2 RVA 0x2171710
IStream& operator>>(IStream& stream, GameCore::AI::BeliefAnalysis& value) {
    int version;
    stream >> version;
    GameCore::PlayerTypes player;
    EnumFromStream(stream, player);
    value.m_player = &GameCore::Context::Globals::GetPlayer(player);
    value.m_belief = static_cast<GameCore::BeliefTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetBeliefDefinitions()));
    EnumFromStream(stream, value.m_beliefClass);
    stream >> value.m_isTaken;
    stream >> value.m_expectedBonusValue;
    if (value.m_belief != GameCore::BeliefTypes(-1))
        value.Initialize(value.m_belief, value.m_player);
    return stream;
}

} // namespace Serialization
