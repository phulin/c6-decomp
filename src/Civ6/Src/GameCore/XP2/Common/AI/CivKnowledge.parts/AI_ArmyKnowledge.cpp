#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/Serialization/GameCore/AI/ArmyKnowledge.cpp.h"

namespace Serialization {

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
