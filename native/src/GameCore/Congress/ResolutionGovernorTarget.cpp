#include "GameCore/Congress/ResolutionGovernorTarget.hpp"
#include "GameCore/Congress/TargetStreams.inl"
#include "GameCore/Player/Manager.hpp"
#include "Types/StaticArray.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Governor.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c5d040
const char * ResolutionGovernorTarget::GetResolutionTypeString() const { return "GovernorType"; }

// Linux XP2 RVA 0x2c5d050
::String::Basic ResolutionGovernorTarget::GetTargetTypeString() const {
    const auto* row = Definitions::GetGovernorDefinitions().Find(static_cast<uint>(m_governor));
    return row ? String::Basic(row->GetGovernorType()) : String::Basic();
}

// Linux XP2 RVA 0x2c5d0a0
::String::Basic ResolutionGovernorTarget::GetTargetStringForUI() const {
    const auto* row = Definitions::GetGovernorDefinitions().Find(static_cast<uint>(m_governor));
    return row ? String::Basic(row->GetName()) : String::Basic();
}

// Linux XP2 RVA 0x2c5d0f0
void ResolutionGovernorTarget::FindResolutionOptions() {
    const auto& players = Player::Manager::GetInstance().GetAliveMajorIDs();
    const auto& options = Definitions::GetGovernorDefinitions();
    auto player = players.begin();
    const auto playersEnd = players.end();
    for (; player != playersEnd; ++player) {
        m_possibleTargets[static_cast<size_t>(*player)].clear();
        for (const auto& option : options)
            m_possibleTargets[static_cast<size_t>(*player)].push_back(static_cast<GovernorTypes>(option->GetCollectionIndex()));
        m_chosenTargets[static_cast<size_t>(*player)] = static_cast<GovernorTypes>(-1);
    }
}

// Linux XP2 RVA 0x2c5d200
void ResolutionGovernorTarget::GetPossibleResolutionTargetStrings(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetGovernorDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetGovernorType()));
    }
}

// Linux XP2 RVA 0x2c5d2c0
void ResolutionGovernorTarget::GetPossibleResolutionTargetStringsForUI(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetGovernorDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetName()));
    }
}

// Linux XP2 RVA 0x2c61720
void ResolutionGovernorTarget::SubmitTarget(PlayerTypes player, const GovernorTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}

// Linux XP2 RVA 0x2c61740
const ::Types::Vector<GovernorTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionGovernorTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, GovernorTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

// Linux XP2 RVA 0x2c5d380
void ResolutionGovernorTarget::SetFinalTarget(uint eCollectionIndex) {
    m_governor = static_cast<GovernorTypes>(eCollectionIndex);
}

// Linux XP2 RVA 0x2c5d390
void ResolutionGovernorTarget::SetPlayerChoiceToDefault(PlayerTypes ePlayer) {
    m_chosenTargets[static_cast<size_t>(ePlayer)] = m_possibleTargets[static_cast<size_t>(ePlayer)][0];
}

// Linux XP2 RVA 0x2c5d3d0
void ResolutionGovernorTarget::GetPossibleResolutionTargetHashesFor(PlayerTypes player, ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetGovernorDefinitions();
    hashes.clear();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            hashes.push_back(row->GetGovernorTypeHash());
    }
}

// Linux XP2 RVA 0x2c5d470
void ResolutionGovernorTarget::SetPossibleResolutionTargetsByHashFor(PlayerTypes player, const ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetGovernorDefinitions();
    m_possibleTargets[static_cast<size_t>(player)].clear();
    for (auto hash : hashes) {
        if (const auto* row = definitions.Find(hash))
            m_possibleTargets[static_cast<size_t>(player)].push_back(static_cast<GovernorTypes>(row->GetCollectionIndex()));
    }
}

// Linux XP2 RVA 0x2c5d530
void ResolutionGovernorTarget::GetChosenTargetNames(::Types::StaticArray<String::Basic, 64>& output) const {
    const auto& definitions = Definitions::GetGovernorDefinitions();
    for (uint i = 0; i < m_chosenTargets.size(); ++i) {
        if (static_cast<uint>(m_chosenTargets[i]) == UINT32_MAX) output[i].Empty();
        else if (const auto* row = definitions.At(static_cast<uint>(m_chosenTargets[i]))) output[i] = row->GetName();
        else output[i].Empty();
    }
}

// Linux XP2 RVA 0x2c5d5e0
int ResolutionGovernorTarget::GetChosenTargetIndices(::Types::StaticArray<uint, 64>& hashes) const {
    for (uint i = 0; i < m_chosenTargets.size(); ++i)
        hashes[i] = static_cast<uint>(m_chosenTargets[i]);
    return Definitions::GetGovernorDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c61750
uint ResolutionGovernorTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_governor);
}

// Linux XP2 RVA 0x2c5d650
::Serialization::OStream& ResolutionGovernorTarget::Write(::Serialization::OStream& saveTo) const {
    saveTo << 3;
    Serialization::WriteIndexToHash(saveTo, static_cast<uint>(m_governor), Definitions::GetGovernorDefinitions());
    saveTo << m_possibleTargets;
    saveTo << m_chosenTargets;
    return saveTo;
}

// Linux XP2 RVA 0x2c5d6b0
::Serialization::IStream& ResolutionGovernorTarget::Read(::Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    m_governor = static_cast<GovernorTypes>(Serialization::ReadHashToIndex(loadFrom, Definitions::GetGovernorDefinitions()));
    Serialization::ReadVersioned(loadFrom, m_possibleTargets, version, 2, m_possibleTargets);
    Serialization::ReadVersioned(loadFrom, m_chosenTargets, version, 3, m_chosenTargets);
    return loadFrom;
}

} // namespace GameCore::Congress
