#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/Serialization/GameCore/AI/GreatWorkCollectionAnalysis.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2028400
OStream& operator<<(OStream& stream, const GameCore::AI::GreatWorkCollectionAnalysis& value) {
    const unsigned int version = 4;
    stream << version;
    stream << value.m_homeCity;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_building),
                     GameCore::Definitions::GetBuildingDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_collectionType),
                     GameCore::Definitions::GetGreatWorkObjectTypeDefinitions());
    stream << value.m_collectionComplete;
    stream << value.m_moveToCity;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_moveToBuilding),
                     GameCore::Definitions::GetBuildingDefinitions());
    stream << value.m_moveFromCity;
    stream << value.m_neededGreatWork;
    stream << value.m_destinationSlot;
    WriteIndexHashArray(stream, value.m_ownedGreatWorks.data(),
                        GameCore::Definitions::GetGreatWorkObjectTypeDefinitions());
    stream << value.m_greatWorksInBuilding;
    stream << value.m_isInvalid;
    return stream;
}

// Linux XP2 RVA 0x20284f0
IStream& operator>>(IStream& stream, GameCore::AI::GreatWorkCollectionAnalysis& value) {
    unsigned int version;
    stream >> version;
    stream >> value.m_homeCity;
    value.m_building = static_cast<GameCore::BuildingTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetBuildingDefinitions()));
    value.m_collectionType = static_cast<GameCore::GreatWorkObjectTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetGreatWorkObjectTypeDefinitions()));
    ReadVersioned(stream, value.m_collectionComplete, version, 3, false);
    stream >> value.m_moveToCity;
    value.m_moveToBuilding = static_cast<GameCore::BuildingTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetBuildingDefinitions()));
    stream >> value.m_moveFromCity;
    stream >> value.m_neededGreatWork;
    ReadVersioned(stream, value.m_destinationSlot, version, 4, -1);
    value.m_ownedGreatWorks.assign(
        GameCore::Definitions::GetGreatWorkObjectTypeDefinitions().GetCount(), 0u);
    ReadIndexHashArrayVersioned(stream, value.m_ownedGreatWorks.data(),
                                GameCore::Definitions::GetGreatWorkObjectTypeDefinitions(), version, 2, 0);
    ReadVersioned(stream, value.m_greatWorksInBuilding, version, 3, value.m_greatWorksInBuilding);
    ReadVersioned(stream, value.m_isInvalid, version, 2, false);
    return stream;
}

} // namespace Serialization
