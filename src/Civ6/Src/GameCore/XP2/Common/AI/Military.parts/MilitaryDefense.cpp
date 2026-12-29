#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/MilitaryDefense.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2145270
OStream& operator<<(OStream& stream, const GameCore::AI::MilitaryDefense::Assignment& value) {
    const unsigned int version = 1;
    stream << version;
    stream << value.AssignedUnit;
    stream << value.Location;
    return stream;
}

// Linux XP2 RVA 0x21452b0
IStream& operator>>(IStream& stream, GameCore::AI::MilitaryDefense::Assignment& value) {
    unsigned int version;
    stream >> version;
    stream >> value.AssignedUnit;
    stream >> value.Location;
    return stream;
}

// Linux XP2 RVA 0x21452f0
OStream& operator<<(OStream& stream, const GameCore::AI::MilitaryDefense& value) {
    const unsigned int version = 1;
    stream << version;
    EnumToStream(stream, value.m_player->GetID());
    EnumToStream(stream, value.m_type);
    stream << value.m_subject;
    stream << value.m_desiredNumUnits;
    stream << value.m_currentNumUnits;
    stream << value.m_assignments;
    return stream;
}

// Linux XP2 RVA 0x2145370
IStream& operator>>(IStream& stream, GameCore::AI::MilitaryDefense& value) {
    unsigned int version;
    stream >> version;
    GameCore::PlayerTypes player;
    EnumFromStream(stream, player);
    value.m_player = &GameCore::Context::Globals::GetPlayer(player);
    EnumFromStream(stream, value.m_type);
    stream >> value.m_subject;
    stream >> value.m_desiredNumUnits;
    stream >> value.m_currentNumUnits;
    stream >> value.m_assignments;
    return stream;
}

} // namespace Serialization
