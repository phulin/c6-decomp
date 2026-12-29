#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Player/GovernmentSlotReplacement.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2a6dde0
IStream& operator>>(IStream& stream, GameCore::Player::GovernmentSlotReplacement& value) {
    int version;
    stream >> version;
    stream >> value.m_eReplacedSlotType;
    stream >> value.m_eAddedSlotType;
    ReadVersioned(stream, value.m_bReplacesAll, version, 27, false);
    return stream;
}

} // namespace Serialization
