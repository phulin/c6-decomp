#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Player/ChopFeatureBehavior.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2b4ecc0
OStream& operator<<(OStream& stream, const GameCore::Player::ChopFeatureBehavior& value) {
    stream << static_cast<int>(value.m_eFeatureType);
    stream << value.m_bBan;
    stream << value.m_eYield;
    stream << value.m_iAmount;
    return stream;
}

} // namespace Serialization
