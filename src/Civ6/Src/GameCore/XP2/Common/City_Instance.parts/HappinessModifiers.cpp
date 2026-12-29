#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/City/HappinessModifiers.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2890d00
OStream& operator<<(OStream& stream, const GameCore::City::HappinessModifiers& value) {
    stream << static_cast<int>(value.m_eHappinessType);
    stream << value.m_eGreatPersonClassType;
    stream << value.m_eYieldType;
    stream << value.iYieldAmount;
    stream << value.iGreatPersonAmount;
    return stream;
}

} // namespace Serialization
