#include "FixedPointT.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/DiplomacyBlackboard.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

template<class Key, class Value>
OStream& operator<<(OStream& stream,
                    const eastl::map<Key, Value, eastl::less<Key>, eastl::allocator>& value);
template<class Key, class Value>
IStream& operator>>(IStream& stream,
                    eastl::map<Key, Value, eastl::less<Key>, eastl::allocator>& value);

static const int CurrentVersion = 13;

// Linux XP2 RVA 0x2ada390
OStream& operator<<(OStream& stream, const GameCore::Player::DiplomacyBlackboard& value) {
    stream << CurrentVersion;
    stream << value.m_fixedPointArrays;
    stream << value.m_uintArrays;
    stream << value.m_boolArrays;
    stream << value.m_diplomaticModifiers;
    stream << value.m_warmongerScratchPlayer;
    stream << value.m_warmongerScratchValue;
    stream << value.m_warmongerScalingMultiplier;
    stream << value.m_aiOneSidedTradeValue;
    stream << value.m_aiBrokenPromises;
    stream << value.m_aiKeptPromises;
    stream << value.m_aiNoPromises;
    stream << value.m_aiFirstImpressions;
    stream << value.m_aiBrokenPromiseTurn;
    stream << value.m_aiBrokenPledges;
    stream << value.m_aiKeptPledges;
    stream << value.m_aiNoPledges;
    return stream;
}

// Linux XP2 RVA 0x2ada4a0
IStream& operator>>(IStream& stream, GameCore::Player::DiplomacyBlackboard& value) {
    int version;
    stream >> version;
    stream >> value.m_fixedPointArrays;
    stream >> value.m_uintArrays;
    stream >> value.m_boolArrays;
    stream >> value.m_diplomaticModifiers;
    ReadVersioned(stream, value.m_warmongerScratchPlayer, version, 3,
                  GameCore::PlayerTypes(-1));
    ReadVersioned(stream, value.m_warmongerScratchValue, version, 3, FixedPointT<8>(0));
    ReadVersioned(stream, value.m_warmongerScalingMultiplier, version, 4, FixedPointT<8>(1));

    if (version <= 8) {
        Types::StaticArray<int, 64> obsolete;
        ReadVersioned(stream, obsolete, version, 5, obsolete);
        ReadVersioned(stream, obsolete, version, 5, obsolete);
        ReadVersioned(stream, obsolete, version, 8, obsolete);
    }
    ReadVersioned(stream, value.m_aiOneSidedTradeValue, version, 5,
                  value.m_aiOneSidedTradeValue);
    ReadVersioned(stream, value.m_aiBrokenPromises, version, 6, value.m_aiBrokenPromises);
    ReadVersioned(stream, value.m_aiKeptPromises, version, 7, value.m_aiKeptPromises);
    ReadVersioned(stream, value.m_aiNoPromises, version, 7, value.m_aiNoPromises);
    ReadVersioned(stream, value.m_aiFirstImpressions, version, 13, value.m_aiFirstImpressions);

    if (version <= 12) {
        for (unsigned long i = 0; i < 64; ++i) {
            value.m_aiFirstImpressions[i] =
                GameCore::Context::Globals::GetGame()->GetRandNum(100, "Random Diplomatic Value");
        }
    }

    if (version <= 11) {
        Types::StaticArray<bool, 64> obsolete;
        ReadVersioned(stream, obsolete, version, 11, obsolete);
    } else {
        ReadVersioned(stream, value.m_aiBrokenPromiseTurn, version, 12,
                      value.m_aiBrokenPromiseTurn);
    }
    ReadVersioned(stream, value.m_aiBrokenPledges, version, 10, value.m_aiBrokenPledges);
    ReadVersioned(stream, value.m_aiKeptPledges, version, 10, value.m_aiKeptPledges);
    ReadVersioned(stream, value.m_aiNoPledges, version, 10, value.m_aiNoPledges);
    return stream;
}

} // namespace Serialization
