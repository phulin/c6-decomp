#include "GameCore/AI/ArmyKnowledge.hpp"
#include "GameCore/AI/UnitInfo.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Serialization/FieldStreams.inl"
#include "Types/Vector.inl"
#include "au/Serialization/GameCore/AI/ArmyKnowledge.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x1ffceb0
OStream& operator<<(OStream& stream, const GameCore::AI::ArmyKnowledge& value) {
    const unsigned int version = 4;
    stream << version;
    const bool hasUnits = value.m_armySize.size() != 0;
    stream << hasUnits;
    if (hasUnits) {
        WriteIndexHashArray(stream, &value.m_armySize.front(), GameCore::Definitions::GetUnitDefinitions());
    }
    return stream;
}

// Linux XP2 RVA 0x1ffcf20
IStream& operator>>(IStream& stream, GameCore::AI::ArmyKnowledge& value) {
    unsigned int version;
    stream >> version;
    bool hasUnits;
    ReadVersioned(stream, hasUnits, version, 4, false);
    if (version <= 2) {
        stream >> value.m_armySize;
        value.m_armySize.resize(GameCore::Definitions::GetUnitDefinitions().GetCount());
    } else if (hasUnits) {
        value.m_armySize.resize(GameCore::Definitions::GetUnitDefinitions().GetCount());
        ReadIndexHashArray(stream, &value.m_armySize.front(), GameCore::Definitions::GetUnitDefinitions());
    }
    return stream;
}

} // namespace Serialization
