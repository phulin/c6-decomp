#include "FixedPointT.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/Game/CivicNode.hpp"
#include "GameCore/Game/GreatWork.hpp"
#include "GameCore/Game/Culture.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/Culture.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_Culture = 6;

// Linux XP2 RVA 0x2977030
OStream& operator<<(OStream& stream, const GameCore::Game::Culture& value) {
    stream << CurrentVersion_Game_Culture;
    stream << value.m_vCivicNodes;
    stream << value.m_vActiveCivics;
    stream << value.m_kGreatWorks;
    return stream;
}

// Linux XP2 RVA 0x2977090
IStream& operator>>(IStream& stream, GameCore::Game::Culture& value) {
    int version;
    stream >> version;
    value.ClearCivics();
    ReadVersioned(stream, value.m_vCivicNodes.edit(), version, 5, value.m_vCivicNodes.get());
    ReadVersioned(stream, value.m_vActiveCivics.edit(), version, 5, value.m_vActiveCivics.get());
    stream >> value.m_kGreatWorks;
    value.ValidateCivics();
    return stream;
}

} // namespace Serialization
