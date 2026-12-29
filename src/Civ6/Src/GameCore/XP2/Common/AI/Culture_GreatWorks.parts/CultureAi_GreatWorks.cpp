#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/Serialization/GameCore/AI/CultureAi_GreatWorks.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2053dc0
OStream& operator<<(OStream& stream, const GameCore::AI::CultureAi_GreatWorks& value) {
    const int version = 3;
    stream << version;
    stream << value.m_player->GetID();
    stream << value.m_greatWorkValues;
    stream << value.m_workingGreatWorkValues;
    return stream;
}

// Linux XP2 RVA 0x2053e30
IStream& operator>>(IStream& stream, GameCore::AI::CultureAi_GreatWorks& value) {
    int version;
    stream >> version;
    GameCore::PlayerTypes player;
    stream >> player;
    value.m_player = &GameCore::Player::Manager::GetInstance().GetPlayer(player);
    ReadVersioned(stream, value.m_greatWorkValues, version, 2, value.m_greatWorkValues);
    ReadVersioned(stream, value.m_workingGreatWorkValues, version, 2, value.m_workingGreatWorkValues);
    value.m_doneOffTurn = false;
    value.m_requests.clear();
    return stream;
}

} // namespace Serialization
