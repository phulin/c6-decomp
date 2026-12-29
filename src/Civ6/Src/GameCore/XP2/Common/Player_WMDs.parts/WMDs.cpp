#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/Player/WMDs.cpp.h"

namespace Serialization {

static const int CurrentVersion_Player_WMDs = 1;

// Linux XP2 RVA 0x2bc5fb0
OStream& operator<<(OStream& stream, const GameCore::Player::WMDs& value) {
    stream << CurrentVersion_Player_WMDs;
    WriteIndexHashArray(stream, &value.m_aiWMDs.get().front(),
                        GameCore::Definitions::GetWMDDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2bc6000
IStream& operator>>(IStream& stream, GameCore::Player::WMDs& value) {
    int version;
    stream >> version;
    ReadIndexHashArray(stream, &value.m_aiWMDs.edit().front(),
                       GameCore::Definitions::GetWMDDefinitions());
    return stream;
}

} // namespace Serialization
