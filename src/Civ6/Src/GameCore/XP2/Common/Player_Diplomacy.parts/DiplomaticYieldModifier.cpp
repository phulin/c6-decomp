#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Player/DiplomaticYieldModifier.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2a9c210
IStream& operator>>(IStream& stream, GameCore::Player::DiplomaticYieldModifier& value) {
    int version;
    stream >> version;
    stream >> value.m_eSource;
    stream >> value.m_iTurnsActive;
    stream >> value.m_eYieldType;
    stream >> value.m_iYieldModifier;
    ReadVersioned(stream, value.m_bStackWithOtherDiploYieldModifiers, version, 2, false);
    return stream;
}

} // namespace Serialization
