#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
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
