#include "FAutoVariableAccess.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/GoodyHut.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Types/Vector.inl"
#include "GameCore/Player/Goody_Hut.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/Player/Goody_Hut.cpp.h"

namespace Serialization {

static const int CurrentVersion_Player_Goody_Hut = 1;

// Linux XP2 RVA 0x2b06130
OStream& operator<<(OStream& stream, const GameCore::Player::Goody_Hut& value) {
    stream << CurrentVersion_Player_Goody_Hut;
    WriteIndexHashArray(stream, &value.m_aiPlayerGoodies.get().front(),
                        GameCore::Definitions::GetGoodyHutDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2b06180
IStream& operator>>(IStream& stream, GameCore::Player::Goody_Hut& value) {
    int version;
    stream >> version;
    ReadIndexHashArray(stream, &value.m_aiPlayerGoodies.edit().front(),
                       GameCore::Definitions::GetGoodyHutDefinitions());
    return stream;
}

} // namespace Serialization
