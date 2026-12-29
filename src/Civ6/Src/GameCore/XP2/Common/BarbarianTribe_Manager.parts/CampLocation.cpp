#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Barbarian/CampLocation.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x282d290
OStream& operator<<(OStream& stream, const GameCore::Barbarian::CampLocation& value) {
    const int version = 1;
    stream << version;
    stream << value.GetPlotIndex();
    return stream;
}

// Linux XP2 RVA 0x282d2d0
IStream& operator>>(IStream& stream, GameCore::Barbarian::CampLocation& value) {
    int version;
    stream >> version;
    int index;
    stream >> index;
    value.SetPlotIndex(index);
    return stream;
}

} // namespace Serialization

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Reconstruction/inc/GameCore/Definitions/GetImprovementDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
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
