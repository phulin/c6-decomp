#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/CivicAnalysis.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x20280d0
OStream& operator<<(OStream& stream, const GameCore::AI::CivicAnalysis& value) {
    const unsigned int version = 2;
    stream << version;
    stream << value.m_player->GetID();
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_civic),
                     GameCore::Definitions::GetCivicDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_nextCivicNeeded),
                     GameCore::Definitions::GetCivicDefinitions());
    stream << value.m_isOwned;
    stream << value.m_isFavored;
    stream << value.m_hasBoost;
    stream << value.m_isRepeatable;
    stream << value.m_soloValue;
    stream << value.m_fullValue;
    stream << value.m_turnsToUnlock;
    return stream;
}

// Linux XP2 RVA 0x20281a0
IStream& operator>>(IStream& stream, GameCore::AI::CivicAnalysis& value) {
    unsigned int version;
    stream >> version;
    GameCore::PlayerTypes player;
    stream >> player;
    value.m_player = &GameCore::Player::Manager::GetInstance().GetPlayer(player);
    value.m_civic = static_cast<GameCore::CivicTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetCivicDefinitions()));
    value.m_nextCivicNeeded = static_cast<GameCore::CivicTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetCivicDefinitions()));
    stream >> value.m_isOwned;
    stream >> value.m_isFavored;
    stream >> value.m_hasBoost;
    ReadVersioned(stream, value.m_isRepeatable, version, 2,
                  value.m_civic != GameCore::CivicTypes(-1) &&
                      GameCore::Definitions::GetCivicDefinitions().At(
                          static_cast<unsigned int>(value.m_civic))->IsRepeatable());
    stream >> value.m_soloValue;
    stream >> value.m_fullValue;
    stream >> value.m_turnsToUnlock;
    if (value.m_civic != GameCore::CivicTypes(-1)) {
        value.Initialize(value.m_civic, value.m_player);
    }
    return stream;
}

} // namespace Serialization
