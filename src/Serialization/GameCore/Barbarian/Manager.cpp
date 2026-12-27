#include "FAutoVariableCopy.inl"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definitions/GetImprovementDefinitions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "Serialization/Array.inl"
#include "Serialization/Enum.inl"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Barbarian/Manager.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x282d310
OStream& operator<<(OStream& stream, const GameCore::Barbarian::Manager& value) {
    const int version = 5;
    stream << version;
    const int playerId = value.m_player ? static_cast<int>(value.m_player->GetID()) : -1;
    stream << playerId;
    stream << value.m_desiredCamps;
    stream << value.m_numCamps;
    stream << value.m_totalCampsPlaced;
    EnumToStream(stream, value.m_priority.get());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_campImprovement.get()),
                     GameCore::Definitions::GetImprovementDefinitions());
    stream << value.m_managingCampsDirectly;
    stream << value.m_allowedRaidOnPlayerTurn;
    stream << value.m_tribes;
    stream << value.m_aCampLocations;
    stream << value.m_kClansManager;
    return stream;
}

// Linux XP2 RVA 0x282d410
IStream& operator>>(IStream& stream, GameCore::Barbarian::Manager& value) {
    int version;
    stream >> version;
    int playerId;
    stream >> playerId;
    if (playerId != -1) {
        value.m_player = &GameCore::Player::Manager::GetInstance().GetPlayer(
            static_cast<GameCore::PlayerTypes>(playerId));
    }
    stream >> value.m_desiredCamps;
    stream >> value.m_numCamps;
    stream >> value.m_totalCampsPlaced;
    EnumFromStream(stream, value.m_priority.edit());
    value.m_campImprovement = static_cast<GameCore::ImprovementTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetImprovementDefinitions()));
    ReadVersioned(stream, value.m_managingCampsDirectly, version, 2, false);
    value.m_allowedRaidOnPlayerTurn.edit().assign(64, 0);
    ReadVersioned(stream, value.m_allowedRaidOnPlayerTurn, version, 3,
                  value.m_allowedRaidOnPlayerTurn);
    stream >> value.m_tribes;
    ReadVersioned(stream, value.m_aCampLocations, version, 4, value.m_aCampLocations);
    ReadVersioned(stream, value.m_kClansManager, version, 5, value.m_kClansManager);
    if (value.m_player) {
        value.InitializeSignals();
        value.InitializeCampEvaluators();
    }
    return stream;
}

} // namespace Serialization
