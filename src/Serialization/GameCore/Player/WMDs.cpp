#include "FAutoVariableAccess.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Types/Vector.inl"
#include "GameCore/Player/WMDs.hpp"
#include "Serialization/Array.inl"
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
