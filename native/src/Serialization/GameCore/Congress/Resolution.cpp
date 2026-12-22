#include "GameCore/Congress/Resolution.hpp"
#include "GameCore/Congress/ResolutionTarget.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Resolution.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CongressResolutionCurrentVersion = 7;

// Linux XP2 RVA 0x2c55a20
OStream& operator<<(OStream& stream, const GameCore::Congress::Resolution& value) {
    stream << CongressResolutionCurrentVersion;
    stream << value.iPlayerVotes;
    stream << value.eResolution;
    const unsigned hash = value.eResolution == GameCore::ResolutionTypes{-1}
        ? ~0u
        : GameCore::Definitions::GetResolutionDefinitions()
              .At(static_cast<unsigned>(value.eResolution))->GetTargetKindHash();
    stream << hash;
    stream << value.eWinningPlayer;
    stream << value.iSelectedOption;
    if (value.m_target) stream << *value.m_target;
    return stream;
}

} // namespace Serialization
