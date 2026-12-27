#include "Types/Vector.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/IndexList.inl"
#include "GameCore/Congress/Discussion.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Congress/Resolution.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Resolution.hpp"
#include "GameCore/Definitions/GetPolicyDefinitions.hpp"
#include "Serialization/Array.inl"
#include "Serialization/FieldStreams.inl"
#include "Serialization/Sequence.inl"
#include "au/Serialization/GameCore/Congress/Manager.cpp.h"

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

// Linux XP2 RVA 0x2c49780
IStream& operator>>(IStream& stream, GameCore::Congress::Manager& value) {
    int version;
    stream >> version;
    ReadVersioned(stream, value.m_iAccumulateStartVotes.edit(), version, 2, 0);
    ReadVersioned(stream, value.m_iLastNormalSession.edit(), version, 8, -1);
    ReadVersioned(stream, value.m_iLastSpecialSession.edit(), version, 10, -1);
    ReadVersioned(stream, value.m_iEstablishedTurns.edit(), version, 9, 0);
    if (version >= 3 && version <= 4) {
        {
            int m_bResolutionsUnlocked;
            stream >> m_bResolutionsUnlocked;
        }
        if (version == 4) {
            GameCore::IndexList<int,
                GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>,
                &GameCore::Definitions::GetPolicyDefinitions, void> tempFella;
            stream >> tempFella;
        }
    }
    value.m_Resolutions.edit().clear();
    ReadVersioned(stream, value.m_Resolutions.edit(), version, 5, value.m_Resolutions.get());
    value.m_Discussions.edit().clear();
    ReadVersioned(stream, value.m_Discussions.edit(), version, 5, value.m_Discussions.get());
    if (version == 5) {
        using IntVector = ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>;
        using IntVectorVector = ::Types::Vector<IntVector, ::Types::LinearAlloc::Default<1, 0>>;
        ::Types::Vector<IntVectorVector, ::Types::LinearAlloc::Default<1, 0>> resOptions;
        stream >> resOptions;
    }
    value.m_ResolutionsForInjection.edit().clear();
    ReadVersioned(stream, value.m_ResolutionsForInjection.edit(), version, 7,
                  value.m_ResolutionsForInjection.get());
    ReadVersioned(stream, value.m_LastResolutionsOfTypes.edit(), version, 11,
                  value.m_LastResolutionsOfTypes.get());
    return stream;
}

} // namespace Serialization
