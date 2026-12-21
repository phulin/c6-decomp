#include "GameCore/Congress/ResolutionPolicyTarget.hpp"
#include "GameCore/Congress/TargetStreams.inl"
#include "GameCore/Player/Manager.hpp"
#include "Types/StaticArray.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Policy.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c5a6a0
const char * ResolutionPolicyTarget::GetResolutionTypeString() const { return "PolicyType"; }

// Linux XP2 RVA 0x2c5a6b0
::String::Basic ResolutionPolicyTarget::GetTargetTypeString() const {
    const auto* row = Definitions::GetPolicyDefinitions().Find(static_cast<uint>(m_policy));
    return row ? String::Basic(row->GetPolicyType()) : String::Basic();
}

// Linux XP2 RVA 0x2c5a700
::String::Basic ResolutionPolicyTarget::GetTargetStringForUI() const {
    const auto* row = Definitions::GetPolicyDefinitions().Find(static_cast<uint>(m_policy));
    return row ? String::Basic(row->GetName()) : String::Basic();
}

// Linux XP2 RVA 0x2c5a750
void ResolutionPolicyTarget::FindResolutionOptions() {
    const auto& players = Player::Manager::GetInstance().GetAliveMajorIDs();
    const auto& options = Definitions::GetPolicyDefinitions();
    auto player = players.begin();
    const auto playersEnd = players.end();
    for (; player != playersEnd; ++player) {
        m_possibleTargets[static_cast<size_t>(*player)].clear();
        for (const auto& option : options)
            m_possibleTargets[static_cast<size_t>(*player)].push_back(static_cast<PolicyTypes>(option->GetCollectionIndex()));
        m_chosenTargets[static_cast<size_t>(*player)] = static_cast<PolicyTypes>(-1);
    }
}

// Linux XP2 RVA 0x2c5a860
void ResolutionPolicyTarget::GetPossibleResolutionTargetStrings(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetPolicyDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetPolicyType()));
    }
}

// Linux XP2 RVA 0x2c5a920
void ResolutionPolicyTarget::GetPossibleResolutionTargetStringsForUI(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetPolicyDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetName()));
    }
}

// Linux XP2 RVA 0x2c615a0
void ResolutionPolicyTarget::SubmitTarget(PlayerTypes player, const PolicyTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}

// Linux XP2 RVA 0x2c615c0
const ::Types::Vector<PolicyTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionPolicyTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, PolicyTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

// Linux XP2 RVA 0x2c5a9e0
void ResolutionPolicyTarget::SetFinalTarget(uint eCollectionIndex) {
    m_policy = static_cast<PolicyTypes>(eCollectionIndex);
}

// Linux XP2 RVA 0x2c5a9f0
void ResolutionPolicyTarget::SetPlayerChoiceToDefault(PlayerTypes ePlayer) {
    m_chosenTargets[static_cast<size_t>(ePlayer)] =
        m_possibleTargets[static_cast<size_t>(ePlayer)][0];
}

// Linux XP2 RVA 0x2c5aa30
void ResolutionPolicyTarget::GetPossibleResolutionTargetHashesFor(PlayerTypes player, ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetPolicyDefinitions();
    hashes.clear();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            hashes.push_back(row->GetPolicyTypeHash());
    }
}

// Linux XP2 RVA 0x2c5aad0
void ResolutionPolicyTarget::SetPossibleResolutionTargetsByHashFor(PlayerTypes player, const ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetPolicyDefinitions();
    m_possibleTargets[static_cast<size_t>(player)].clear();
    for (auto hash : hashes) {
        if (const auto* row = definitions.Find(hash))
            m_possibleTargets[static_cast<size_t>(player)].push_back(static_cast<PolicyTypes>(row->GetCollectionIndex()));
    }
}

// Linux XP2 RVA 0x2c5ab90
void ResolutionPolicyTarget::GetChosenTargetNames(::Types::StaticArray<String::Basic, 64>& output) const {
    const auto& definitions = Definitions::GetPolicyDefinitions();
    for (uint i = 0; i < m_chosenTargets.size(); ++i) {
        if (static_cast<uint>(m_chosenTargets[i]) == UINT32_MAX) output[i].Empty();
        else if (const auto* row = definitions.At(static_cast<uint>(m_chosenTargets[i]))) output[i] = row->GetName();
        else output[i].Empty();
    }
}

// Linux XP2 RVA 0x2c5ac40
int ResolutionPolicyTarget::GetChosenTargetIndices(::Types::StaticArray<uint, 64>& hashes) const {
    for (uint i = 0; i < m_chosenTargets.size(); ++i)
        hashes[i] = static_cast<uint>(m_chosenTargets[i]);
    return Definitions::GetPolicyDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c615d0
uint ResolutionPolicyTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_policy);
}

// Linux XP2 RVA 0x2c5acb0
::Serialization::OStream& ResolutionPolicyTarget::Write(::Serialization::OStream& saveTo) const {
    saveTo << 3;
    Serialization::WriteIndexToHash(saveTo, static_cast<uint>(m_policy), Definitions::GetPolicyDefinitions());
    saveTo << m_possibleTargets;
    saveTo << m_chosenTargets;
    return saveTo;
}

// Linux XP2 RVA 0x2c5ad10
::Serialization::IStream& ResolutionPolicyTarget::Read(::Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    m_policy = static_cast<PolicyTypes>(Serialization::ReadHashToIndex(loadFrom, Definitions::GetPolicyDefinitions()));
    Serialization::ReadVersioned(loadFrom, m_possibleTargets, version, 2, m_possibleTargets);
    Serialization::ReadVersioned(loadFrom, m_chosenTargets, version, 3, m_chosenTargets);
    return loadFrom;
}

} // namespace GameCore::Congress
