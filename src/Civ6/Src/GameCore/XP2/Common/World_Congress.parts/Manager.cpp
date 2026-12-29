#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Reconstruction/inc/GameCore/Definitions/GetPolicyDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.parts/Sequence.inl"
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

#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Congress/Discussion.cpp.h"

namespace Serialization {

static const int CongressDiscussionCurrentVersion = 6;

// Linux XP2 RVA 0x2c49a10
OStream& operator<<(OStream& stream, const GameCore::Congress::Discussion& value) {
    stream << CongressDiscussionCurrentVersion;
    stream << value.eTargetItem;
    stream << value.iPlayerVotes;
    stream << value.eProposingPlayer;
    stream << value.eDiscussionPoint;
    stream << value.vPossibleDiscussions;
    stream << value.ePassed;
    stream << value.iActivatedTurn;
    return stream;
}

// Linux XP2 RVA 0x2c49aa0
IStream& operator>>(IStream& stream, GameCore::Congress::Discussion& value) {
    int version;
    stream >> version;
    ReadVersioned(stream, value.eTargetItem, version, 1, static_cast<GameCore::PlayerTypes>(-1));
    if (version <= 2) {
        ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> oldDiscussions;
        stream >> oldDiscussions;
    }
    ReadVersioned(stream, value.iPlayerVotes, version, 3, value.iPlayerVotes);
    ReadVersioned(stream, value.eProposingPlayer, version, 1, static_cast<GameCore::PlayerTypes>(-1));
    ReadVersioned(stream, value.eDiscussionPoint, version, 1, static_cast<GameCore::DiscussionTypes>(-1));
    value.vPossibleDiscussions.clear();
    ReadVersioned(stream, value.vPossibleDiscussions, version, 1, value.vPossibleDiscussions);
    if ((version | 1) == 5) {
        bool passed;
        stream >> passed;
        value.ePassed = passed ? 1 : -1;
    }
    ReadVersioned(stream, value.ePassed, version, 6, true);
    ReadVersioned(stream, value.iActivatedTurn, version, 5, -1);
    return stream;
}

} // namespace Serialization
