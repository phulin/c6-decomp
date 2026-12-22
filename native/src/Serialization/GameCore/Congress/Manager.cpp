#include "FAutoVariableAccess.inl"
#include "GameCore/Congress/Discussion.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Congress/Resolution.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Resolution.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CongressManagerCurrentVersion = 11;

// Linux XP2 RVA 0x2c496e0
OStream& operator<<(OStream& stream, const GameCore::Congress::Manager& value) {
    stream << CongressManagerCurrentVersion;
    stream << value.m_iAccumulateStartVotes.get();
    stream << value.m_iLastNormalSession.get();
    stream << value.m_iLastSpecialSession.get();
    stream << value.m_iEstablishedTurns.get();
    stream << value.m_Resolutions.get();
    stream << value.m_Discussions.get();
    stream << value.m_ResolutionsForInjection.get();
    stream << value.m_LastResolutionsOfTypes.get();
    return stream;
}

} // namespace Serialization
