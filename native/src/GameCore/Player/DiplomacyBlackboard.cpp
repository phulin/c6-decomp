#include "FixedPointT.inl"
#include "GameCore/ParentPtr.inl"
#include "Types/Vector.inl"
#include "String/BasicT.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Player/DiplomaticModifierTracker.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/PlayerDiploInitParameters.hpp"
#include "GameCore/Player/DiplomacyBlackboard.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"

namespace GameCore::Player {

static GameCore::FixedPoint ms_EmptyFixedPoint;
static unsigned int ms_EmptyUint;
static bool ms_EmptyBool;

// Linux XP2 RVA 0x2adb3c0
DiplomacyBlackboard::DiplomacyBlackboard() = default;

// Linux XP2 RVA 0x2adb4b0
void DiplomacyBlackboard::Initialize(GameCore::Player::Instance * pPlayer, const GameCore::Player::PlayerDiploInitParameters & kParams) {
    m_pPlayer = pPlayer;
    m_diplomaticModifiers.resize(64);
    m_warmongerScratchPlayer = GameCore::PlayerTypes(-1);
    m_warmongerScratchValue = 0;
    m_warmongerScalingMultiplier = 1;
    for (unsigned int i = 0; i < 64; ++i) {
        m_aiOneSidedTradeValue[i] = 0;
        m_aiBrokenPromises[i] = 0;
        m_aiKeptPromises[i] = 0;
        m_aiNoPromises[i] = 0;
        if (!kParams.m_bSerialization && !kParams.m_bIsScratch) {
            m_aiFirstImpressions[i] = GameCore::Context::Globals::GetGame()->GetRandNum(100, "Random Diplomatic Value");
        }
        m_aiBrokenPromiseTurn[i] = -1;
        m_aiBrokenPledges[i] = 0;
        m_aiKeptPledges[i] = 0;
        m_aiNoPledges[i] = 0;
    }
    m_fixedPointArrays.clear();
    m_uintArrays.clear();
    m_boolArrays.clear();

    String::Basic header("Game Turn, Player, Opponent, Modifier, Change, Value, Max, Accum Amt, Accum Turns, Cooldown Turns, Reduction");
    String::Basic * headerPtr = &header;
    GameCore::Context::Globals::GetLogging()->SetLogFileName(0x17fd77bcu, L"DiplomacyModifiers.csv", 0, headerPtr->c_str());
    GameCore::Context::Globals::GetLogging()->SetTypeEnabled(0x17fd77bcu, true);
}

// Linux XP2 RVA 0x2adb910
void DiplomacyBlackboard::LogModifierActivation(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eOpponent, String::Basic name, GameCore::FixedPoint value, GameCore::FixedPoint max, GameCore::FixedPoint accumulateAmount, int accumulateTurns, int cooldownTurns, GameCore::FixedPoint reduction) {
    GameCore::Interfaces::ILogFile1 * log = GameCore::Context::Globals::GetLogging()->GetLogFile(0x17fd77bcu);
    if (log && log->IsEnabled()) {
        int turn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
        String::Basic event("");
        event.Format("%d, %d, %d, %s, %s, %6.1f, %6.1f, %6.1f, %d, %d, %6.1f",
                     turn, ePlayer, eOpponent, Localization::Lookup(name.c_str()).toUTF8(), "Activate", value.AsFloat(), max.AsFloat(),
                     accumulateAmount.AsFloat(), accumulateTurns, cooldownTurns, reduction.AsFloat());
        log->Message(event.c_str());
    }
}

// Linux XP2 RVA 0x2adbb90
void DiplomacyBlackboard::LogModifierDeactivation(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eOpponent, String::Basic name) {
    GameCore::Interfaces::ILogFile1 * log = GameCore::Context::Globals::GetLogging()->GetLogFile(0x17fd77bcu);
    if (log && log->IsEnabled()) {
        int turn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
        String::Basic event("");
        event.Format("%d, %d,  %d, %s, %s", turn, ePlayer, eOpponent, Localization::Lookup(name.c_str()).toUTF8(), "Deactivate");
        log->Message(event.c_str());
    }
}

// Linux XP2 RVA 0x2adbe10
void DiplomacyBlackboard::LogModifierUpdate(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eOpponent, String::Basic name, GameCore::FixedPoint newValue) {
    GameCore::Interfaces::ILogFile1 * log = GameCore::Context::Globals::GetLogging()->GetLogFile(0x17fd77bcu);
    if (log && log->IsEnabled()) {
        int turn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
        String::Basic event("");
        event.Format("%d, %d, %d, %s, %s, %6.1f", turn, ePlayer, eOpponent, Localization::Lookup(name.c_str()).toUTF8(), "Update", newValue.AsFloat());
        log->Message(event.c_str());
    }
}

// Linux XP2 RVA 0x2adb740
void DiplomacyBlackboard::Activate(GameCore::PlayerTypes opponent, GameCore::IDType modifierId, GameCore::FixedPoint value, GameCore::FixedPoint max, GameCore::FixedPoint accumulateAmount, int accumulateTurns, int cooldownTurns, GameCore::FixedPoint reduction, const char * modifierName, GameCore::DiplomaticVisibilityTypes visibility) {
    auto & modifier = m_diplomaticModifiers[static_cast<size_t>(opponent)][modifierId];
    GameCore::FixedPoint curValue = modifier.Value();
    modifier.Initialize(value, max, accumulateAmount, accumulateTurns, cooldownTurns, reduction, modifierName, visibility);
    if (!modifier.IsActive() || value != curValue) {
        modifier.Activate();
        LogModifierActivation(GetPlayer().GetID(), opponent, modifier.GetName(), modifier.Value(), max, accumulateAmount, accumulateTurns, cooldownTurns, reduction);
    }
}

// Linux XP2 RVA 0x2adbab0
void DiplomacyBlackboard::Deactivate(GameCore::PlayerTypes opponent, GameCore::IDType modifierId) {
    auto & modifier = m_diplomaticModifiers[static_cast<size_t>(opponent)][modifierId];
    if (modifier.IsActive()) {
        modifier.Deactivate();
        if (modifier.Value() != GameCore::FixedPoint(0)) {
            LogModifierDeactivation(GetPlayer().GetID(), opponent, modifier.GetName());
        }
    }
}

// Linux XP2 RVA 0x2adbcb0
void DiplomacyBlackboard::Update() {
    for (int iI = 0; iI < 64; ++iI) {
        for (auto & [modifierId, modifier] : m_diplomaticModifiers[static_cast<size_t>(iI)]) {
            GameCore::FixedPoint curValue = modifier.Value();
            modifier.Update();
            GameCore::FixedPoint newValue = modifier.Value();
            if (newValue != curValue) {
                LogModifierUpdate(GetPlayer().GetID(), GameCore::PlayerTypes(iI), modifier.GetName(), newValue);
            }
        }
    }
}

// Linux XP2 RVA 0x2adbf40
GameCore::FixedPoint DiplomacyBlackboard::GetDiplomaticModifier(GameCore::PlayerTypes opponent, GameCore::DiplomaticVisibilityTypes vis) const {
    GameCore::FixedPoint mod(0);
    const auto & modifiers = m_diplomaticModifiers[static_cast<size_t>(opponent)];
    for (const auto & modifier : modifiers) {
        if (vis == GameCore::DiplomaticVisibilityTypes(-1) || modifier.second.Visibility() <= vis) {
            mod += modifier.second.Value();
        }
    }
    return mod;
}

// Linux XP2 RVA 0x2adc020
void DiplomacyBlackboard::ChangeOneSidedTradeValueTo(GameCore::PlayerTypes ePlayer, int iDelta) {
    int iMaxValue = 10 * GameCore::Context::Globals::GetParameters()->DIPLOMACY_MAXIMUM_LOPSIDED_DEAL_MODIFIER();
    m_aiOneSidedTradeValue[static_cast<size_t>(ePlayer)] += iDelta;
    if (m_aiOneSidedTradeValue[static_cast<size_t>(ePlayer)] > iMaxValue) {
        m_aiOneSidedTradeValue[static_cast<size_t>(ePlayer)] = iMaxValue;
    }
}

// Linux XP2 RVA 0x2adc090
GameCore::FixedPoint DiplomacyBlackboard::GetDiplomaticModifierFrom(GameCore::PlayerTypes opponent, GameCore::DiplomaticVisibilityTypes vis, GameCore::IDType modifierId) const {
    GameCore::FixedPoint mod(0);
    const auto & modifiers = m_diplomaticModifiers[static_cast<size_t>(opponent)];
    for (const auto & modifier : modifiers) {
        if (modifier.first == modifierId && (vis == GameCore::DiplomaticVisibilityTypes(-1) || modifier.second.Visibility() <= vis)) {
            mod += modifier.second.Value();
        }
    }
    return mod;
}

// Linux XP2 RVA 0x2adc180
void DiplomacyBlackboard::ChangeBrokenPromisesOn(GameCore::PlayerTypes ePlayer, int iDelta) {
    m_aiBrokenPromises[static_cast<size_t>(ePlayer)] += iDelta;
    m_aiBrokenPromiseTurn[static_cast<size_t>(ePlayer)] = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
}

// Linux XP2 RVA 0x2adc1d0
template <>
GameCore::FixedPoint & DiplomacyBlackboard::Get<GameCore::FixedPoint>(uint32 id, uint32 tag, int index) {
    long hashId = GetId(id, tag);
    if (m_fixedPointArrays.find(hashId) == m_fixedPointArrays.end()) {
        GameCore::FixedPoint defValue(0);
        m_fixedPointArrays[hashId].fill(defValue);
    }
    const long secondId = GetId(id, tag);
    return m_fixedPointArrays[secondId][static_cast<size_t>(index)];
}

// Linux XP2 RVA 0x2adc290
template <>
const GameCore::FixedPoint & DiplomacyBlackboard::Get<GameCore::FixedPoint>(uint32 id, uint32 tag, int index) const {
    auto arrayIt = m_fixedPointArrays.find(GetId(id, tag));
    if (arrayIt != m_fixedPointArrays.end()) {
        return arrayIt->second[static_cast<size_t>(index)];
    }
    return ms_EmptyFixedPoint;
}

// Linux XP2 RVA 0x2adc300
template <>
void DiplomacyBlackboard::Set<GameCore::FixedPoint>(uint32 id, uint32 tag, int index, GameCore::FixedPoint & value) {
    long hashId = GetId(id, tag);
    auto arrayIt = m_fixedPointArrays.find(hashId);
    if (arrayIt == m_fixedPointArrays.end()) {
        GameCore::FixedPoint defValue(0);
        m_fixedPointArrays[hashId].fill(defValue);
    }
    const long secondId = GetId(id, tag);
    m_fixedPointArrays[secondId][static_cast<size_t>(index)] = value;
}

// Linux XP2 RVA 0x2adc3d0
template <>
unsigned int & DiplomacyBlackboard::Get<unsigned int>(uint32 id, uint32 tag, int index) {
    long hashId = GetId(id, tag);
    if (m_uintArrays.find(hashId) == m_uintArrays.end()) {
        unsigned int defValue = 0;
        m_uintArrays[hashId].fill(defValue);
    }
    const long secondId = GetId(id, tag);
    return m_uintArrays[secondId][static_cast<size_t>(index)];
}

// Linux XP2 RVA 0x2adc490
template <>
const unsigned int & DiplomacyBlackboard::Get<unsigned int>(uint32 id, uint32 tag, int index) const {
    auto arrayIt = m_uintArrays.find(GetId(id, tag));
    if (arrayIt != m_uintArrays.end()) {
        return arrayIt->second[static_cast<size_t>(index)];
    }
    return ms_EmptyUint;
}

// Linux XP2 RVA 0x2adc500
template <>
void DiplomacyBlackboard::Set<unsigned int>(uint32 id, uint32 tag, int index, unsigned int & value) {
    long hashId = GetId(id, tag);
    auto arrayIt = m_uintArrays.find(hashId);
    if (arrayIt == m_uintArrays.end()) {
        unsigned int defValue = 0;
        m_uintArrays[hashId].fill(defValue);
    }
    unsigned int newValue = value;
    const long secondId = GetId(id, tag);
    m_uintArrays[secondId][static_cast<size_t>(index)] = newValue;
}

// Linux XP2 RVA 0x2adc5d0
template <>
bool & DiplomacyBlackboard::Get<bool>(uint32 id, uint32 tag, int index) {
    long hashId = GetId(id, tag);
    if (m_boolArrays.find(hashId) == m_boolArrays.end()) {
        bool defValue = false;
        m_boolArrays[hashId].fill(defValue);
    }
    const long secondId = GetId(id, tag);
    return m_boolArrays[secondId][static_cast<size_t>(index)];
}

// Linux XP2 RVA 0x2adc690
template <>
const bool & DiplomacyBlackboard::Get<bool>(uint32 id, uint32 tag, int index) const {
    auto arrayIt = m_boolArrays.find(GetId(id, tag));
    if (arrayIt != m_boolArrays.end()) {
        return arrayIt->second[static_cast<size_t>(index)];
    }
    return ms_EmptyBool;
}

// Linux XP2 RVA 0x2adc700
template <>
void DiplomacyBlackboard::Set<bool>(uint32 id, uint32 tag, int index, bool & value) {
    long hashId = GetId(id, tag);
    auto arrayIt = m_boolArrays.find(hashId);
    if (arrayIt == m_boolArrays.end()) {
        bool defValue = false;
        m_boolArrays[hashId].fill(defValue);
    }
    bool newValue = value;
    const long secondId = GetId(id, tag);
    m_boolArrays[secondId][static_cast<size_t>(index)] = newValue;
}

// Linux XP2 RVA 0x20a08f0
const eastl::map<unsigned int, GameCore::Player::DiplomaticModifierTracker, eastl::less<unsigned int>, eastl::allocator> & DiplomacyBlackboard::GetAllDiplomaticModifiersFrom(GameCore::PlayerTypes opponent) const {
    return m_diplomaticModifiers[static_cast<size_t>(opponent)];
}

// Linux XP2 RVA 0x2423870
int DiplomacyBlackboard::GetBrokenPromisesOn(GameCore::PlayerTypes ePlayer) const {
    return m_aiBrokenPromises[static_cast<size_t>(ePlayer)];
}

// Linux XP2 RVA 0x2423890
void DiplomacyBlackboard::ResetBrokenPromisesOn(GameCore::PlayerTypes ePlayer) {
    m_aiBrokenPromises[static_cast<size_t>(ePlayer)] = 0;
}

// Linux XP2 RVA 0x2423910
int DiplomacyBlackboard::GetKeptPromisesOn(GameCore::PlayerTypes ePlayer) const {
    return m_aiKeptPromises[static_cast<size_t>(ePlayer)];
}

// Linux XP2 RVA 0x2423960
int DiplomacyBlackboard::GetNoPromisesOn(GameCore::PlayerTypes ePlayer) const {
    return m_aiNoPromises[static_cast<size_t>(ePlayer)];
}

// Linux XP2 RVA 0x24239b0
int DiplomacyBlackboard::GetOneSidedTradeValueTo(GameCore::PlayerTypes ePlayer) const {
    return m_aiOneSidedTradeValue[static_cast<size_t>(ePlayer)];
}

// Linux XP2 RVA 0x2429360
int DiplomacyBlackboard::GetBrokenPledgesOn(GameCore::PlayerTypes ePlayer) const {
    return m_aiBrokenPledges[static_cast<size_t>(ePlayer)];
}

// Linux XP2 RVA 0x2429380
void DiplomacyBlackboard::ResetBrokenPledgesOn(GameCore::PlayerTypes ePlayer) {
    m_aiBrokenPledges[static_cast<size_t>(ePlayer)] = 0;
}

// Linux XP2 RVA 0x24293b0
int DiplomacyBlackboard::GetKeptPledgesOn(GameCore::PlayerTypes ePlayer) const {
    return m_aiKeptPledges[static_cast<size_t>(ePlayer)];
}

// Linux XP2 RVA 0x2429400
int DiplomacyBlackboard::GetNoPledgesOn(GameCore::PlayerTypes ePlayer) const {
    return m_aiNoPledges[static_cast<size_t>(ePlayer)];
}

// Linux XP2 RVA 0x2429450
int DiplomacyBlackboard::GetFirstImpression(GameCore::PlayerTypes ePlayer) const {
    return m_aiFirstImpressions[static_cast<size_t>(ePlayer)];
}

// Linux XP2 RVA 0x2ab6db0
int DiplomacyBlackboard::GetBrokenPromiseTurn(GameCore::PlayerTypes ePlayer) const {
    return m_aiBrokenPromiseTurn[static_cast<size_t>(ePlayer)];
}

// Linux XP2 RVA 0x2adb730
void DiplomacyBlackboard::Uninitialize() {
    m_diplomaticModifiers.clear();
}

// Linux XP2 RVA 0x2adccd0
const GameCore::Player::Instance & DiplomacyBlackboard::GetPlayer() const {
    return *m_pPlayer;
}

// Linux XP2 RVA 0x2423930
void DiplomacyBlackboard::ChangeKeptPromisesOn(GameCore::PlayerTypes ePlayer, int iDelta) {
    m_aiKeptPromises[static_cast<size_t>(ePlayer)] += iDelta;
}

// Linux XP2 RVA 0x2423980
void DiplomacyBlackboard::ChangeNoPromisesOn(GameCore::PlayerTypes ePlayer, int iDelta) {
    m_aiNoPromises[static_cast<size_t>(ePlayer)] += iDelta;
}

// Linux XP2 RVA 0x24293d0
void DiplomacyBlackboard::ChangeKeptPledgesOn(GameCore::PlayerTypes ePlayer, int iDelta) {
    m_aiKeptPledges[static_cast<size_t>(ePlayer)] += iDelta;
}

// Linux XP2 RVA 0x2429420
void DiplomacyBlackboard::ChangeNoPledgesOn(GameCore::PlayerTypes ePlayer, int iDelta) {
    m_aiNoPledges[static_cast<size_t>(ePlayer)] += iDelta;
}

// Linux XP2 RVA 0x2ab89d0
void DiplomacyBlackboard::ChangeBrokenPledgesOn(GameCore::PlayerTypes ePlayer, int iDelta) {
    m_aiBrokenPledges[static_cast<size_t>(ePlayer)] += iDelta;
}

} // namespace GameCore::Player
