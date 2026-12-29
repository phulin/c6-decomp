#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/CivicNode.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_CivicNode = 6;

// Linux XP2 RVA 0x2976e00
OStream& operator<<(OStream& stream, const GameCore::Game::CivicNode& value) {
    stream << CurrentVersion_Game_CivicNode;
    stream << value.m_eType;
    stream << value.m_bActive;
    stream << value.m_xCost;
    stream << value.m_vPrereqs;
    return stream;
}

} // namespace Serialization

namespace Serialization {

// Linux XP2 RVA 0x2976e60
IStream& operator>>(IStream& stream, GameCore::Game::CivicNode& value) {
    int version;
    stream >> version;
    stream >> value.m_eType;
    stream >> value.m_bActive;
    ReadVersioned(stream, value.m_xCost, version, 6, -1);
    stream >> value.m_vPrereqs;
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/GreatWork.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_GreatWork = 6;

// Linux XP2 RVA 0x2976ee0
OStream& operator<<(OStream& stream, const GameCore::Game::GreatWork& value) {
    stream << CurrentVersion_Game_GreatWork;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_eType), GameCore::Definitions::GetGreatWorkDefinitions());
    stream << value.m_ePlayer;
    stream << value.m_iTurnCreated;
    stream << value.m_szGreatPersonName;
    return stream;
}

// Linux XP2 RVA 0x2976f40
IStream& operator>>(IStream& stream, GameCore::Game::GreatWork& value) {
    int version;
    stream >> version;
    value.m_eType = static_cast<GameCore::GreatWorkTypes>(ReadHashToIndexVersioned(
        stream, GameCore::Definitions::GetGreatWorkDefinitions(), version, 3, -1));
    if (version < 3) {
        stream >> value.m_eType;
        if (version == 1 && static_cast<int>(value.m_eType) >= 165)
            value.m_eType = static_cast<GameCore::GreatWorkTypes>(static_cast<int>(value.m_eType) - 14);
        if (static_cast<int>(value.m_eType) >=
            static_cast<int>(GameCore::Definitions::GetGreatWorkDefinitions().GetCount()))
            value.m_eType = static_cast<GameCore::GreatWorkTypes>(0);
    }
    if (version == 3) {
        GameCore::GreatWorkTypes discarded;
        ReadVersioned(stream, discarded, version, 3, static_cast<GameCore::GreatWorkTypes>(-1));
    }
    stream >> value.m_ePlayer;
    stream >> value.m_iTurnCreated;
    stream >> value.m_szGreatPersonName;
    return stream;
}

} // namespace Serialization
