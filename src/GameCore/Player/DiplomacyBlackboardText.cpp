#include "AutoVariable/ToString.inl"
#include "AutoVariableString.hpp"
#include "FixedPointT.inl"
#include "GameCore/Player/DiplomacyBlackboard.hpp"
#include "GameCore/Player/DiplomaticModifierTracker.hpp"
#include "String/BasicT.inl"
#include "Types/Vector.inl"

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
    for (size_t player = 0; player < 64; ++player) {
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
