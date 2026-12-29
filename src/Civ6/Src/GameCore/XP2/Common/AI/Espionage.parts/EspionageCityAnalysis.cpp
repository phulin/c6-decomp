#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/ElementArray.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/EspionageCityAnalysis.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x20af660
OStream& operator<<(OStream& stream, const GameCore::AI::EspionageCityAnalysis& value) {
    const int version = 3;
    stream << version;
    stream << value.m_cityId;
    WriteArray(stream, value.m_actionValues, 11);
    stream << value.m_numCaptures;
    return stream;
}

// Linux XP2 RVA 0x20af6c0
IStream& operator>>(IStream& stream, GameCore::AI::EspionageCityAnalysis& value) {
    int version;
    stream >> version;
    stream >> value.m_cityId;
    if (version <= 1) {
        GameCore::FixedPoint previousValue;
        stream >> previousValue;
        GameCore::AI::EspionageAct previousAction;
        EnumFromStream(stream, previousAction);
    }
    ReadArrayVersioned(stream, value.m_actionValues, 11, version, 2, GameCore::AI::ValueManager::INVALID_PV);
    ReadVersioned(stream, value.m_numCaptures, version, 3, 0);
    return stream;
}

} // namespace Serialization
