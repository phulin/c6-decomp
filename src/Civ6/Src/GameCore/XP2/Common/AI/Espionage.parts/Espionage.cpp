#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/Espionage.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x20af790
OStream& operator<<(OStream& stream, const GameCore::AI::Espionage& value) {
    const int version = 4;
    stream << version;
    stream << value.m_player->GetID();
    stream << value.m_priority;
    stream << value.m_analyses;
    stream << value.m_doneOffTurn;
    stream << value.m_citySpyMemoryCityId;
    stream << value.m_citySpyMemoryCaptures;
    stream << value.m_citySpyMemoryTurn;
    stream << value.m_spyMissionsAgainstMe;
    return stream;
}

// Linux XP2 RVA 0x20af840
IStream& operator>>(IStream& stream, GameCore::AI::Espionage& value) {
    int version;
    stream >> version;
    GameCore::PlayerTypes player;
    stream >> player;
    value.m_player = &GameCore::Player::Manager::GetInstance().GetPlayer(player);
    stream >> value.m_priority;
    stream >> value.m_analyses;
    ReadVersioned(stream, value.m_doneOffTurn, version, 2, false);
    ReadVersioned(stream, value.m_citySpyMemoryCityId, version, 3, value.m_citySpyMemoryCityId);
    ReadVersioned(stream, value.m_citySpyMemoryCaptures, version, 3, value.m_citySpyMemoryCaptures);
    ReadVersioned(stream, value.m_citySpyMemoryTurn, version, 3, value.m_citySpyMemoryTurn);
    ReadVersioned(stream, value.m_spyMissionsAgainstMe, version, 4, value.m_spyMissionsAgainstMe);
    value.m_spyMissionsAgainstMe.edit().resize(11, 0);
    value.InitializeSignals();
    value.InitArchive();
    value.m_Initialized = true;
    return stream;
}

} // namespace Serialization
