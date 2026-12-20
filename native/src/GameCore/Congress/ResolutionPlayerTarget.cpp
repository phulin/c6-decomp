#include "GameCore/Congress/ResolutionPlayerTarget.hpp"
#include "GameCore/Congress/TargetStreams.inl"
#include "GameCore/Player/Manager.hpp"
#include "Types/StaticArray.inl"
#include <string>

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c58480
const char * ResolutionPlayerTarget::GetResolutionTypeString() const { return "PlayerType"; }

// Linux XP2 RVA 0x2c58490
::String::Basic ResolutionPlayerTarget::GetTargetTypeString() const {
    return String::Basic(std::to_string(static_cast<int>(m_player)).c_str());
}

// Linux XP2 RVA 0x2c584f0
::String::Basic ResolutionPlayerTarget::GetTargetStringForUI() const {
    return String::Basic(std::to_string(static_cast<int>(m_player)).c_str());
}

// Linux XP2 RVA 0x2c58550
void ResolutionPlayerTarget::FindResolutionOptions() {
    const auto& players = Player::Manager::GetInstance().GetAliveMajorIDs();
    for (auto player : players) {
        const auto index = static_cast<size_t>(player);
        m_possibleTargets[index].clear();
        for (const auto& option : players)
            m_possibleTargets[index].push_back(option);
        m_chosenTargets[index] = static_cast<PlayerTypes>(-1);
    }
}

// Linux XP2 RVA 0x2c58620
void ResolutionPlayerTarget::GetPossibleResolutionTargetStrings(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        output.push_back(String::Basic(Player::Manager::GetInstance().GetCivilizationName(value)));
    }
}

// Linux XP2 RVA 0x2c586e0
void ResolutionPlayerTarget::GetPossibleResolutionTargetStringsForUI(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        String::Basic text;
        text.Format("%u", static_cast<uint>(value));
        output.push_back(text);
    }
}

// Linux XP2 RVA 0x2c61080
void ResolutionPlayerTarget::SubmitTarget(PlayerTypes player, const PlayerTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}

// Linux XP2 RVA 0x2c61370
const ::Types::Vector<PlayerTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionPlayerTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, PlayerTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

// Linux XP2 RVA 0x2c587a0
void ResolutionPlayerTarget::SetFinalTarget(uint eCollectionIndex) {
    m_player = static_cast<PlayerTypes>(eCollectionIndex);
}

// Linux XP2 RVA 0x2c587b0
void ResolutionPlayerTarget::SetPlayerChoiceToDefault(PlayerTypes ePlayer) {
    const auto index = static_cast<size_t>(ePlayer);
    m_chosenTargets[index] = m_possibleTargets[index][0];
}

// Linux XP2 RVA 0x2c587f0
void ResolutionPlayerTarget::GetPossibleResolutionTargetHashesFor(PlayerTypes player, ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    hashes.clear();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        hashes.push_back(static_cast<uint>(value));
    }
}

// Linux XP2 RVA 0x2c58880
void ResolutionPlayerTarget::SetPossibleResolutionTargetsByHashFor(PlayerTypes player, const ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    auto& options = m_possibleTargets[static_cast<size_t>(player)];
    options.clear();
    for (auto hash : hashes) {
        options.push_back(static_cast<PlayerTypes>(hash));
    }
}

// Linux XP2 RVA 0x2c58910
void ResolutionPlayerTarget::GetChosenTargetNames(::Types::StaticArray<String::Basic, 64>& output) const {
    for (uint i = 0; i < m_chosenTargets.size(); ++i) {
        const auto value = m_chosenTargets[i];
        if (value == PlayerTypes::NO_PLAYER) output[i].Empty();
        else {
            String::Basic text;
            text.Format("%u", static_cast<uint>(value));
            output[i] = text;
        }
    }
}

// Linux XP2 RVA 0x2c58a00
int ResolutionPlayerTarget::GetChosenTargetIndices(::Types::StaticArray<uint, 64>& hashes) const {
    for (uint i = 0; i < m_chosenTargets.size(); ++i)
        hashes[i] = static_cast<uint>(m_chosenTargets[i]);
    return 64;
}

// Linux XP2 RVA 0x2c61470
uint ResolutionPlayerTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_player);
}

// Linux XP2 RVA 0x2c58a60
::Serialization::OStream& ResolutionPlayerTarget::Write(::Serialization::OStream& saveTo) const {
    saveTo << 2 << m_player;
    return saveTo << m_possibleTargets << m_chosenTargets;
}

// Linux XP2 RVA 0x2c58ac0
::Serialization::IStream& ResolutionPlayerTarget::Read(::Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    loadFrom >> m_player >> m_possibleTargets;
    return Serialization::ReadVersioned(loadFrom, m_chosenTargets, version, 2, m_chosenTargets);
}

} // namespace GameCore::Congress
