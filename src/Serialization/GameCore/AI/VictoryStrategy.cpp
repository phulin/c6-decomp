#include "FixedPointT.inl"
#include "GameCore/AI/VictoryStrategy.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Strategy.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/ParentPtr.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "Serialization/FieldStreams.inl"
#include "Types/Vector.inl"
#include "au/Serialization/GameCore/AI/VictoryStrategy.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x21d7fe0
OStream& operator<<(OStream& stream, const GameCore::AI::VictoryStrategy& value) {
    const unsigned int version = 4;
    stream << version;
    stream << (value.m_player != nullptr ? value.m_player->GetID() : GameCore::PlayerTypes::NO_PLAYER);
    WriteIndexHashArray(stream, value.m_pursuingStrategies.data(),
                        GameCore::Definitions::GetStrategyDefinitions());
    WriteIndexHashArray(stream, value.m_forbiddenStrategies.data(),
                        GameCore::Definitions::GetStrategyDefinitions());
    WriteIndexHashArray(stream, value.m_mustChangeState.data(),
                        GameCore::Definitions::GetStrategyDefinitions());
    WriteIndexHashArray(stream, value.m_meetsExclusiveCondition.data(),
                        GameCore::Definitions::GetStrategyDefinitions());
    WriteIndexHashArray(stream, value.m_nextTurnChangeAllowed.data(),
                        GameCore::Definitions::GetStrategyDefinitions());
    WriteIndexHashArray(stream, value.m_yieldPriorities.data(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_pseudoYieldPriorities.data(),
                        GameCore::Definitions::GetYieldDefinitions());
    return stream;
}

// Linux XP2 RVA 0x21d8170
IStream& operator>>(IStream& stream, GameCore::AI::VictoryStrategy& value) {
    unsigned int version;
    stream >> version;
    GameCore::PlayerTypes player;
    stream >> player;
    if (player != GameCore::PlayerTypes::NO_PLAYER) {
        value.m_player = &GameCore::Player::Manager::GetInstance().GetPlayer(player);
        value.InitializeLists(value.m_player.edit());
    }
    ReadIndexHashArray(stream, value.m_pursuingStrategies.data(),
                        GameCore::Definitions::GetStrategyDefinitions());
    ReadIndexHashArray(stream, value.m_forbiddenStrategies.data(),
                        GameCore::Definitions::GetStrategyDefinitions());
    ReadIndexHashArrayVersioned(stream, value.m_mustChangeState.data(),
                                GameCore::Definitions::GetStrategyDefinitions(), version, 2, false);
    ReadIndexHashArrayVersioned(stream, value.m_meetsExclusiveCondition.data(),
                                GameCore::Definitions::GetStrategyDefinitions(), version, 4, false);
    ReadIndexHashArrayVersioned(stream, value.m_nextTurnChangeAllowed.data(),
                                GameCore::Definitions::GetStrategyDefinitions(), version, 3, -1);
    ReadIndexHashArrayVersioned(stream, value.m_yieldPriorities.data(),
                                GameCore::Definitions::GetYieldDefinitions(), version, 2, GameCore::FixedPoint(0));
    ReadIndexHashArrayVersioned(stream, value.m_pseudoYieldPriorities.data(),
                                GameCore::Definitions::GetYieldDefinitions(), version, 2, GameCore::FixedPoint(0));
    return stream;
}

} // namespace Serialization
