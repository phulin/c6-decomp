#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Congress/Resolution.cpp.h"

namespace Serialization {

static const int CongressResolutionCurrentVersion = 7;

// Linux XP2 RVA 0x2c55a20
OStream& operator<<(OStream& stream, const GameCore::Congress::Resolution& value) {
    stream << CongressResolutionCurrentVersion;
    stream << value.iPlayerVotes;
    stream << value.eResolution;
    const unsigned hash = value.eResolution == static_cast<GameCore::ResolutionTypes>(-1)
        ? ~0u
        : GameCore::Definitions::GetResolutionDefinitions()
              .At(static_cast<unsigned>(value.eResolution))->GetTargetKindHash();
    stream << hash;
    stream << value.eWinningPlayer;
    stream << value.iSelectedOption;
    if (value.m_target) stream << *value.m_target;
    return stream;
}

// Linux XP2 RVA 0x2c55b00
IStream& operator>>(IStream& stream, GameCore::Congress::Resolution& value) {
    int iVersion;
    stream >> iVersion;
    if (iVersion <= 3) {
        int dummy;
        stream >> dummy;
    }
    if (iVersion <= 2) {
        ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> dummyVar;
        stream >> dummyVar;
    }

    ReadVersioned(stream, value.iPlayerVotes, iVersion, 3, value.iPlayerVotes);
    stream >> value.eResolution;
    unsigned targetHash;
    ReadVersioned(stream, targetHash, iVersion, 7, ~0u);
    if ((iVersion & ~1) == 2) {
        int dummy;
        stream >> dummy;
    }
    ReadVersioned(stream, value.eWinningPlayer, iVersion, 1,
                  static_cast<GameCore::PlayerTypes>(-1));
    if (iVersion <= 5) {
        int dummy;
        ReadVersioned(stream, dummy, iVersion, 1, 0);
    }
    ReadVersioned(stream, value.iSelectedOption, iVersion, 6,
                  value.iSelectedOption);
    value.InitializeTarget(targetHash);
    if (value.m_target && iVersion >= 5) stream >> *value.m_target;
    return stream;
}

} // namespace Serialization
