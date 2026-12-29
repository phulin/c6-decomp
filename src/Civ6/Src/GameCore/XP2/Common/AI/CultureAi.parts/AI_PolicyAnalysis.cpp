#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/PolicyAnalysis.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2028680
OStream& operator<<(OStream& stream, const GameCore::AI::PolicyAnalysis& value) {
    const unsigned int version = 4;
    stream << version;
    stream << value.m_player->GetID();
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_policy),
                     GameCore::Definitions::GetPolicyDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_slotType),
                     GameCore::Definitions::GetGovernmentSlotDefinitions());
    stream << value.m_darkAgePolicy;
    stream << value.m_goldenAgePolicy;
    stream << value.m_minEraChronology;
    stream << value.m_maxEraChronology;
    stream << value.m_value;
    return stream;
}

// Linux XP2 RVA 0x2028730
IStream& operator>>(IStream& stream, GameCore::AI::PolicyAnalysis& value) {
    unsigned int version;
    stream >> version;
    GameCore::PlayerTypes player;
    stream >> player;
    value.m_player = &GameCore::Player::Manager::GetInstance().GetPlayer(player);
    value.m_policy = static_cast<GameCore::PolicyTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetPolicyDefinitions()));
    value.m_slotType = static_cast<GameCore::GovernmentSlotTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetGovernmentSlotDefinitions(), version, 2, -1));
    ReadVersioned(stream, value.m_darkAgePolicy, version, 3, false);
    ReadVersioned(stream, value.m_goldenAgePolicy, version, 4, false);
    ReadVersioned(stream, value.m_minEraChronology, version, 3, -1);
    ReadVersioned(stream, value.m_maxEraChronology, version, 3, -1);
    stream >> value.m_value;
    value.Initialize(value.m_policy, value.m_player);
    return stream;
}

} // namespace Serialization
