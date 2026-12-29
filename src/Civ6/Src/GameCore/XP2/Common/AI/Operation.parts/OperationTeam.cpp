#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/ElementArray.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorSize.inl"
#include "au/Serialization/GameCore/AI/Operation/OperationTeam.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x215c250
OStream& operator<<(OStream& stream, const GameCore::AI::Operation::OperationTeam& value) {
    const unsigned int version = 3;
    stream << version;
    stream << value.m_isAtMinimums;
    stream << value.m_isReady;
    stream << value.m_isFullStrength;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_neededUnit),
                     GameCore::Definitions::GetUnitDefinitions());
    stream << value.m_teamMembers;
    stream << value.m_newTeamMembers;
    stream << value.m_memberStorage;
    stream << value.m_memberStorageLocation;
    stream << value.m_endangeredMembers;
    stream << value.m_hasEnemiesNear;
    WriteArray(stream, value.m_opPositions, 6);
    stream << value.m_localEnemyStrength;
    stream << value.m_localTeamStrength;
    return stream;
}

// Linux XP2 RVA 0x215c340
IStream& operator>>(IStream& stream, GameCore::AI::Operation::OperationTeam& value) {
    unsigned int version;
    stream >> version;
    stream >> value.m_isAtMinimums;
    stream >> value.m_isReady;
    ReadVersioned(stream, value.m_isFullStrength, version, 3, false);
    value.m_neededUnit = static_cast<GameCore::UnitTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetUnitDefinitions()));
    stream >> value.m_teamMembers;
    stream >> value.m_newTeamMembers;
    stream >> value.m_memberStorage;
    ReadVersioned(stream, value.m_memberStorageLocation, version, 2,
                  decltype(value.m_memberStorageLocation)(value.m_memberStorage.size()));
    stream >> value.m_endangeredMembers;
    stream >> value.m_hasEnemiesNear;
    ReadArray(stream, value.m_opPositions, 6);
    stream >> value.m_localEnemyStrength;
    stream >> value.m_localTeamStrength;
    return stream;
}

} // namespace Serialization
