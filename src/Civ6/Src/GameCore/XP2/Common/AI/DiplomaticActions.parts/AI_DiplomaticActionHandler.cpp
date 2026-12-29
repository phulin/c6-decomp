#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/DiplomaticActionHandler.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2083de0
OStream& operator<<(OStream& stream, const GameCore::AI::DiplomaticActionHandler& value) {
    const int version = 5;
    stream << version;
    EnumToStream(stream, value.m_owner);
    EnumToStream(stream, value.m_opponent);
    if (value.m_owner != GameCore::PlayerTypes::NO_PLAYER && value.m_opponent != GameCore::PlayerTypes::NO_PLAYER) {
        WriteIndexHashArray(stream, value.m_desirability.data(), GameCore::Definitions::GetDiplomaticActionDefinitions());
        WriteIndexHashArray(stream, value.m_cost.data(), GameCore::Definitions::GetDiplomaticActionDefinitions());
    }
    stream << value.m_allianceValue;
    stream << value.m_warValue;
    stream << value.m_warValuePenalties;
    stream << value.m_isInitialized;
    return stream;
}

// Linux XP2 RVA 0x2083eb0
IStream& operator>>(IStream& stream, GameCore::AI::DiplomaticActionHandler& value) {
    int version;
    stream >> version;
    value.m_isInitialized = false;
    EnumFromStream(stream, value.m_owner);
    EnumFromStream(stream, value.m_opponent);
    if (value.m_owner != GameCore::PlayerTypes::NO_PLAYER && value.m_opponent != GameCore::PlayerTypes::NO_PLAYER) {
        value.Initialize(value.m_owner, value.m_opponent);
        ReadIndexHashArrayVersioned(stream, value.m_desirability.data(),
                                    GameCore::Definitions::GetDiplomaticActionDefinitions(), version, 2,
                                    GameCore::FixedPoint(0));
        ReadIndexHashArrayVersioned(stream, value.m_cost.data(),
                                    GameCore::Definitions::GetDiplomaticActionDefinitions(), version, 2,
                                    GameCore::FixedPoint(0));
    }
    if (version <= 1) {
        value.m_desirability.resize(GameCore::Definitions::GetDiplomaticActionDefinitions().GetCount());
        stream >> value.m_desirability;
        value.m_cost.resize(GameCore::Definitions::GetDiplomaticActionDefinitions().GetCount());
        stream >> value.m_cost;
    }
    ReadVersioned(stream, value.m_allianceValue, version, 5, GameCore::FixedPoint(0));
    ReadVersioned(stream, value.m_warValue, version, 4, GameCore::FixedPoint(0));
    ReadVersioned(stream, value.m_warValuePenalties, version, 4, GameCore::FixedPoint(0));
    ReadVersioned(stream, value.m_isInitialized, version, 3,
                  value.m_owner != GameCore::PlayerTypes::NO_PLAYER && value.m_opponent != GameCore::PlayerTypes::NO_PLAYER);
    return stream;
}

} // namespace Serialization
