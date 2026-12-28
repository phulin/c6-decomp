#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "RecycledIDContainer.inl"
#include "Serialization/RecycledIDStreams.inl"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Player/Governors.cpp.h"

namespace Serialization {

static const int CurrentVersion_Player_Governors = 6;

template<class T>
void SkipEASTLArrayOf(IStream& stream);

// Linux XP2 RVA 0x2b0cef0
template<>
void SkipEASTLArrayOf<GameCore::GovernorTypes>(IStream& stream) {
    uint size;
    stream >> size;
    if (size) {
        uint index = 0;
        GameCore::GovernorTypes governor;
        do {
            stream >> governor;
            ++index;
        } while (index < size);
    }
}

// Linux XP2 RVA 0x2b09260
OStream& operator<<(OStream& stream, const GameCore::Player::Governors& value) {
    stream << CurrentVersion_Player_Governors;
    stream << value.m_iGovernorPoints;
    stream << value.m_aPlayerGovernors;
    stream << value.m_iNeutralizedIndefinitely;
    stream << value.m_bTitleConsidered;
    stream << value.m_eFavoredGovernor;
    stream << value.m_iDiplomaticFavor;
    return stream;
}

// Linux XP2 RVA 0x2b092e0
IStream& operator>>(IStream& stream, GameCore::Player::Governors& value) {
    int version;
    stream >> version;
    if (version == 1) {
        int oldGovernorCount;
        stream >> oldGovernorCount;
        SkipEASTLArrayOf<GameCore::GovernorTypes>(stream);
        stream >> value.m_aPlayerGovernors;
        SkipEASTLArrayOf<GameCore::GovernorTypes>(stream);
    } else {
        stream >> value.m_iGovernorPoints;
        stream >> value.m_aPlayerGovernors;
    }
    ReadVersioned(stream, value.m_iNeutralizedIndefinitely, version, 6, 0);
    ReadVersioned(stream, value.m_bTitleConsidered, version, 4, false);
    ReadVersioned(stream, value.m_eFavoredGovernor, version, 5,
                  static_cast<GameCore::GovernorTypes>(-1));
    ReadVersioned(stream, value.m_iDiplomaticFavor, version, 5, 0);
    return stream;
}

} // namespace Serialization
