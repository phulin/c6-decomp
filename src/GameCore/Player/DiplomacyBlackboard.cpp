#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/DiplomacyBlackboard.hpp"

namespace GameCore::Player {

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

// Linux XP2 RVA 0x2adcf60
int64 DiplomacyBlackboard::GetId(uint32 id, uint32 tag) const {
    return static_cast<int64>((static_cast<uint64>(id) << 32) | tag);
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

// Linux XP2 RVA 0x2ab8a90
int Diplomacy::GetJointWarExperienceRange() const {
    return m_iJointWarExperienceRange.get();
}

// Linux XP2 RVA 0x2ab8aa0
int Diplomacy::GetJointWarPlunderMultiplier() const {
    return m_iJointWarPlunderMultiplier.get();
}

} // namespace GameCore::Player
