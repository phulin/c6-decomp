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
    auto player = players.begin();
    const auto playersEnd = players.end();
    for (; player != playersEnd; ++player) {
        m_possibleTargets[static_cast<size_t>(*player)].clear();
        auto option = players.begin();
        const auto optionsEnd = players.end();
        for (; option != optionsEnd; ++option)
            m_possibleTargets[static_cast<size_t>(*player)].push_back(*option);
        m_chosenTargets[static_cast<size_t>(*player)] = static_cast<PlayerTypes>(-1);
    }
}

// Linux XP2 RVA 0x2c58620
void ResolutionPlayerTarget::GetPossibleResolutionTargetStrings(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& targets = m_possibleTargets[static_cast<size_t>(player)];
    auto value = targets.begin();
    const auto targetsEnd = targets.end();
    for (; value != targetsEnd; ++value)
        output.push_back(String::Basic(Player::Manager::GetInstance().GetCivilizationName(*value)));
}

// Linux XP2 RVA 0x2c586e0
void ResolutionPlayerTarget::GetPossibleResolutionTargetStringsForUI(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& targets = m_possibleTargets[static_cast<size_t>(player)];
    auto value = targets.begin();
    const auto targetsEnd = targets.end();
    for (; value != targetsEnd; ++value) {
        String::Basic text;
        text.Format("%u", static_cast<uint>(*value));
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
    m_chosenTargets[static_cast<size_t>(ePlayer)] = m_possibleTargets[static_cast<size_t>(ePlayer)][0];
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
    m_possibleTargets[static_cast<size_t>(player)].clear();
    auto hash = hashes.begin();
    const auto hashesEnd = hashes.end();
    for (; hash != hashesEnd; ++hash)
        m_possibleTargets[static_cast<size_t>(player)].push_back(static_cast<PlayerTypes>(*hash));
}

// Linux XP2 RVA 0x2c58910
void ResolutionPlayerTarget::GetChosenTargetNames(::Types::StaticArray<String::Basic, 64>& output) const {
    for (uint i = 0; i < m_chosenTargets.size(); ++i) {
        if (m_chosenTargets[i] == PlayerTypes::NO_PLAYER) output[i].Empty();
        else {
            String::Basic text;
            text.Format("%u", static_cast<uint>(m_chosenTargets[i]));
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
    saveTo << 2;
    saveTo << m_player;
    saveTo << m_possibleTargets;
    saveTo << m_chosenTargets;
    return saveTo;
}

// Linux XP2 RVA 0x2c58ac0
::Serialization::IStream& ResolutionPlayerTarget::Read(::Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    loadFrom >> m_player;
    loadFrom >> m_possibleTargets;
    Serialization::ReadVersioned(loadFrom, m_chosenTargets, version, 2, m_chosenTargets);
    return loadFrom;
}

} // namespace GameCore::Congress
