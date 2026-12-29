#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/Game/FalloutManager.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_FalloutManager = 4;

// Linux XP2 RVA 0x29a7ff0
OStream& operator<<(OStream& stream, const GameCore::Game::Fallout::Instance& value) {
    stream << CurrentVersion_Game_FalloutManager;
    stream << value.iTurnsRemaining;
    stream << value.bPreventWork;
    return stream;
}

// Linux XP2 RVA 0x29a8070
OStream& operator<<(OStream& stream, const GameCore::Game::Fallout::NuclearReactors& value) {
    stream << CurrentVersion_Game_FalloutManager;
    stream << value.iPlotIndex;
    stream << value.eBuildingOwner;
    stream << value.iBuildingAge;
    stream << value.iLastAccidentTurn;
    return stream;
}

// Linux XP2 RVA 0x29a80d0
IStream& operator>>(IStream& stream, GameCore::Game::Fallout::NuclearReactors& value) {
    int version;
    stream >> version;
    stream >> value.iPlotIndex;
    stream >> value.eBuildingOwner;
    stream >> value.iBuildingAge;
    stream >> value.iLastAccidentTurn;
    return stream;
}

// Linux XP2 RVA 0x29a8030
IStream& operator>>(IStream& stream, GameCore::Game::Fallout::Instance& value) {
    int version;
    stream >> version;
    stream >> value.iTurnsRemaining;
    if (version >= 2) stream >> value.bPreventWork;
    return stream;
}

} // namespace Serialization
