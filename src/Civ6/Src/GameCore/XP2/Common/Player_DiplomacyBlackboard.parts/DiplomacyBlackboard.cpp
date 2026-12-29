#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.parts/Sequence.inl"
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Player/DiplomacyBlackboard.cpp.h"

namespace Serialization {

template<class Key, class Value>
OStream& operator<<(OStream& stream,
                    const eastl::map<Key, Value, eastl::less<Key>, eastl::allocator>& value);
template<class Key, class Value>
IStream& operator>>(IStream& stream,
                    eastl::map<Key, Value, eastl::less<Key>, eastl::allocator>& value);

static const int CurrentVersion_Player_DiplomacyBlackboard = 13;

// Linux XP2 RVA 0x2ada390
OStream& operator<<(OStream& stream, const GameCore::Player::DiplomacyBlackboard& value) {
    stream << CurrentVersion_Player_DiplomacyBlackboard;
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
        for (std::uint64_t i = 0; i < 64; ++i) {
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

namespace GameCore::Player {

// Linux XP2 RVA 0x2ada980
AutoVariableString DiplomacyBlackboard::toString() const {
    AutoVariableString text;
    text.reserve(0x2000);
    text.sprintf("Warmonger %d=%3.2f, multiplier = %3.2f, ",
        m_warmongerScratchPlayer, m_warmongerScratchValue.AsFloat(),
        m_warmongerScalingMultiplier.AsFloat());
    for (const auto & modifiers : m_diplomaticModifiers) {
        text.append_sprintf("Player %d mods: ", 0);
        for (const auto & modifier : modifiers) text.append_sprintf("MOD %d %s", modifier.first, modifier.second.toString().c_str());
    }
    for (const auto & entry : m_fixedPointArrays) {
        text.append_sprintf("FP %d: ", entry.first);
        text << entry.second;
    }
    for (const auto & entry : m_uintArrays) {
        text.append_sprintf("int %d: ", entry.first);
        text << entry.second;
    }
    for (const auto & entry : m_boolArrays) {
        text.append_sprintf("bool %d: ", entry.first);
        text << entry.second;
    }
    for (int player = 0; player < 64; ++player) {
        text.append_sprintf("Player %d promises: %d broken, %d kept, %d refused, %d turn broken, %d extra Trade ", static_cast<int>(player),
            m_aiBrokenPromises[player], m_aiKeptPromises[player], m_aiNoPromises[player],
            m_aiBrokenPromiseTurn[player], m_aiOneSidedTradeValue[player]);
        text.append_sprintf("Player %d pledges: %d broken, %d kept, %d refused, ", static_cast<int>(player),
            m_aiBrokenPledges[player], m_aiKeptPledges[player], m_aiNoPledges[player]);
    }
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2ada930
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DiplomacyBlackboard & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Player/DiplomaticModifierTracker.cpp.h"

namespace Serialization {

static const int CurrentVersion_Player_DiplomaticModifierTracker = 13;

// Linux XP2 RVA 0x2ada7c0
OStream& operator<<(OStream& stream, const GameCore::Player::DiplomaticModifierTracker& value) {
    stream << CurrentVersion_Player_DiplomaticModifierTracker;
    stream << value.m_isActive;
    stream << value.m_currentValue;
    stream << value.m_initialValue;
    stream << value.m_maxValue;
    stream << value.m_increment;
    stream << value.m_incrementTurns;
    stream << value.m_cooldownTurns;
    stream << value.m_accumulationTurnCount;
    stream << value.m_reduction;
    stream << value.m_modifierName;
    EnumToStream(stream, value.m_visibility);
    return stream;
}

// Linux XP2 RVA 0x2ada870
IStream& operator>>(IStream& stream, GameCore::Player::DiplomaticModifierTracker& value) {
    int version;
    stream >> version;
    stream >> value.m_isActive;
    stream >> value.m_currentValue;
    stream >> value.m_initialValue;
    stream >> value.m_maxValue;
    stream >> value.m_increment;
    stream >> value.m_incrementTurns;
    stream >> value.m_cooldownTurns;
    stream >> value.m_accumulationTurnCount;
    stream >> value.m_reduction;
    ReadVersioned(stream, value.m_modifierName, version, 2, "Unknown");
    EnumFromStream(stream, value.m_visibility);
    return stream;
}

} // namespace Serialization
