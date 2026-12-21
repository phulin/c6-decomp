#include "GameCore/Congress/ResolutionMinorCivBonusTarget.hpp"
#include "GameCore/Congress/TargetStreams.inl"
#include "GameCore/Player/Manager.hpp"
#include "Types/StaticArray.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/MinorCivBonus.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c5c950
const char * ResolutionMinorCivBonusTarget::GetResolutionTypeString() const { return "MinorCivBonusType"; }

// Linux XP2 RVA 0x2c5c960
::String::Basic ResolutionMinorCivBonusTarget::GetTargetTypeString() const {
    const auto* row = Definitions::GetMinorCivBonusDefinitions().Find(static_cast<uint>(m_minorCivBonus));
    return row ? String::Basic(row->GetMinorCivBonusType()) : String::Basic();
}

// Linux XP2 RVA 0x2c5c9b0
::String::Basic ResolutionMinorCivBonusTarget::GetTargetStringForUI() const {
    const auto* row = Definitions::GetMinorCivBonusDefinitions().Find(static_cast<uint>(m_minorCivBonus));
    return row ? String::Basic(row->GetName()) : String::Basic();
}

// Linux XP2 RVA 0x2c5ca00
void ResolutionMinorCivBonusTarget::FindResolutionOptions() {
    const auto& players = Player::Manager::GetInstance().GetAliveMajorIDs();
    const auto& options = Definitions::GetMinorCivBonusDefinitions();
    auto player = players.begin();
    const auto playersEnd = players.end();
    for (; player != playersEnd; ++player) {
        m_possibleTargets[static_cast<size_t>(*player)].clear();
        for (const auto& option : options)
            m_possibleTargets[static_cast<size_t>(*player)].push_back(static_cast<MinorCivBonusTypes>(option->GetCollectionIndex()));
        m_chosenTargets[static_cast<size_t>(*player)] = static_cast<MinorCivBonusTypes>(-1);
    }
}

// Linux XP2 RVA 0x2c5cb10
void ResolutionMinorCivBonusTarget::GetPossibleResolutionTargetStrings(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetMinorCivBonusDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetMinorCivBonusType()));
    }
}

// Linux XP2 RVA 0x2c5cbd0
void ResolutionMinorCivBonusTarget::GetPossibleResolutionTargetStringsForUI(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetMinorCivBonusDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetName()));
    }
}

// Linux XP2 RVA 0x2c616e0
void ResolutionMinorCivBonusTarget::SubmitTarget(PlayerTypes player, const MinorCivBonusTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}

// Linux XP2 RVA 0x2c61700
const ::Types::Vector<MinorCivBonusTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionMinorCivBonusTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, MinorCivBonusTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

// Linux XP2 RVA 0x2c5cc90
void ResolutionMinorCivBonusTarget::SetFinalTarget(uint eCollectionIndex) {
    m_minorCivBonus = static_cast<MinorCivBonusTypes>(eCollectionIndex);
}

// Linux XP2 RVA 0x2c5cca0
void ResolutionMinorCivBonusTarget::SetPlayerChoiceToDefault(PlayerTypes ePlayer) {
    m_chosenTargets[static_cast<size_t>(ePlayer)] = m_possibleTargets[static_cast<size_t>(ePlayer)][0];
}

// Linux XP2 RVA 0x2c5cce0
void ResolutionMinorCivBonusTarget::GetPossibleResolutionTargetHashesFor(PlayerTypes player, ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetMinorCivBonusDefinitions();
    hashes.clear();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            hashes.push_back(row->GetMinorCivBonusTypeHash());
    }
}

// Linux XP2 RVA 0x2c5cd80
void ResolutionMinorCivBonusTarget::SetPossibleResolutionTargetsByHashFor(PlayerTypes player, const ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetMinorCivBonusDefinitions();
    m_possibleTargets[static_cast<size_t>(player)].clear();
    for (auto hash : hashes) {
        if (const auto* row = definitions.Find(hash))
            m_possibleTargets[static_cast<size_t>(player)].push_back(static_cast<MinorCivBonusTypes>(row->GetCollectionIndex()));
    }
}

// Linux XP2 RVA 0x2c5ce40
void ResolutionMinorCivBonusTarget::GetChosenTargetNames(::Types::StaticArray<String::Basic, 64>& output) const {
    const auto& definitions = Definitions::GetMinorCivBonusDefinitions();
    for (uint i = 0; i < m_chosenTargets.size(); ++i) {
        if (static_cast<uint>(m_chosenTargets[i]) == UINT32_MAX) output[i].Empty();
        else if (const auto* row = definitions.At(static_cast<uint>(m_chosenTargets[i]))) output[i] = row->GetName();
        else output[i].Empty();
    }
}

// Linux XP2 RVA 0x2c5cef0
int ResolutionMinorCivBonusTarget::GetChosenTargetIndices(::Types::StaticArray<uint, 64>& hashes) const {
    for (uint i = 0; i < m_chosenTargets.size(); ++i)
        hashes[i] = static_cast<uint>(m_chosenTargets[i]);
    return Definitions::GetMinorCivBonusDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c61710
uint ResolutionMinorCivBonusTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_minorCivBonus);
}

// Linux XP2 RVA 0x2c5cf60
::Serialization::OStream& ResolutionMinorCivBonusTarget::Write(::Serialization::OStream& saveTo) const {
    saveTo << 3;
    Serialization::WriteIndexToHash(saveTo, static_cast<uint>(m_minorCivBonus), Definitions::GetMinorCivBonusDefinitions());
    saveTo << m_possibleTargets;
    saveTo << m_chosenTargets;
    return saveTo;
}

// Linux XP2 RVA 0x2c5cfc0
::Serialization::IStream& ResolutionMinorCivBonusTarget::Read(::Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    m_minorCivBonus = static_cast<MinorCivBonusTypes>(Serialization::ReadHashToIndex(loadFrom, Definitions::GetMinorCivBonusDefinitions()));
    Serialization::ReadVersioned(loadFrom, m_possibleTargets, version, 2, m_possibleTargets);
    Serialization::ReadVersioned(loadFrom, m_chosenTargets, version, 3, m_chosenTargets);
    return loadFrom;
}

} // namespace GameCore::Congress
