#include "GameCore/Congress/ResolutionGreatWorkObjectTarget.hpp"
#include "GameCore/Congress/TargetStreams.inl"
#include "GameCore/Player/Manager.hpp"
#include "Types/StaticArray.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c5bb70
const char * ResolutionGreatWorkObjectTarget::GetResolutionTypeString() const { return "GreatWorkObjectType"; }

// Linux XP2 RVA 0x2c5bb80
::String::Basic ResolutionGreatWorkObjectTarget::GetTargetTypeString() const {
    const auto* row = Definitions::GetGreatWorkObjectTypeDefinitions().Find(static_cast<uint>(m_greatWorkObject));
    return row ? String::Basic(row->GetGreatWorkObjectType()) : String::Basic();
}

// Linux XP2 RVA 0x2c5bbd0
::String::Basic ResolutionGreatWorkObjectTarget::GetTargetStringForUI() const {
    const auto* row = Definitions::GetGreatWorkObjectTypeDefinitions().Find(static_cast<uint>(m_greatWorkObject));
    return row ? String::Basic(row->GetName()) : String::Basic();
}

// Linux XP2 RVA 0x2c5bc20
void ResolutionGreatWorkObjectTarget::FindResolutionOptions() {
    const auto& players = Player::Manager::GetInstance().GetAliveMajorIDs();
    const auto& options = Definitions::GetGreatWorkObjectTypeDefinitions();
    auto player = players.begin();
    const auto playersEnd = players.end();
    for (; player != playersEnd; ++player) {
        m_possibleTargets[static_cast<size_t>(*player)].clear();
        for (const auto& option : options)
            m_possibleTargets[static_cast<size_t>(*player)].push_back(static_cast<GreatWorkObjectTypes>(option->GetCollectionIndex()));
        m_chosenTargets[static_cast<size_t>(*player)] = static_cast<GreatWorkObjectTypes>(-1);
    }
}

// Linux XP2 RVA 0x2c5bd30
void ResolutionGreatWorkObjectTarget::GetPossibleResolutionTargetStrings(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetGreatWorkObjectTypeDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetGreatWorkObjectType()));
    }
}

// Linux XP2 RVA 0x2c5bdf0
void ResolutionGreatWorkObjectTarget::GetPossibleResolutionTargetStringsForUI(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetGreatWorkObjectTypeDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetName()));
    }
}

// Linux XP2 RVA 0x2c61660
void ResolutionGreatWorkObjectTarget::SubmitTarget(PlayerTypes player, const GreatWorkObjectTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}

// Linux XP2 RVA 0x2c61680
const ::Types::Vector<GreatWorkObjectTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionGreatWorkObjectTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, GreatWorkObjectTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

// Linux XP2 RVA 0x2c5beb0
void ResolutionGreatWorkObjectTarget::SetFinalTarget(uint eCollectionIndex) {
    m_greatWorkObject = static_cast<GreatWorkObjectTypes>(eCollectionIndex);
}

// Linux XP2 RVA 0x2c5bec0
void ResolutionGreatWorkObjectTarget::SetPlayerChoiceToDefault(PlayerTypes ePlayer) {
    m_chosenTargets[static_cast<size_t>(ePlayer)] = m_possibleTargets[static_cast<size_t>(ePlayer)][0];
}

// Linux XP2 RVA 0x2c5bf00
void ResolutionGreatWorkObjectTarget::GetPossibleResolutionTargetHashesFor(PlayerTypes player, ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetGreatWorkObjectTypeDefinitions();
    hashes.clear();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            hashes.push_back(row->GetGreatWorkObjectTypeHash());
    }
}

// Linux XP2 RVA 0x2c5bfa0
void ResolutionGreatWorkObjectTarget::SetPossibleResolutionTargetsByHashFor(PlayerTypes player, const ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetGreatWorkObjectTypeDefinitions();
    m_possibleTargets[static_cast<size_t>(player)].clear();
    for (auto hash : hashes) {
        if (const auto* row = definitions.Find(hash))
            m_possibleTargets[static_cast<size_t>(player)].push_back(static_cast<GreatWorkObjectTypes>(row->GetCollectionIndex()));
    }
}

// Linux XP2 RVA 0x2c5c060
void ResolutionGreatWorkObjectTarget::GetChosenTargetNames(::Types::StaticArray<String::Basic, 64>& output) const {
    const auto& definitions = Definitions::GetGreatWorkObjectTypeDefinitions();
    for (uint i = 0; i < m_chosenTargets.size(); ++i) {
        if (static_cast<uint>(m_chosenTargets[i]) == UINT32_MAX) output[i].Empty();
        else if (const auto* row = definitions.At(static_cast<uint>(m_chosenTargets[i]))) output[i] = row->GetName();
        else output[i].Empty();
    }
}

// Linux XP2 RVA 0x2c5c110
int ResolutionGreatWorkObjectTarget::GetChosenTargetIndices(::Types::StaticArray<uint, 64>& hashes) const {
    for (uint i = 0; i < m_chosenTargets.size(); ++i)
        hashes[i] = static_cast<uint>(m_chosenTargets[i]);
    return Definitions::GetGreatWorkObjectTypeDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c61690
uint ResolutionGreatWorkObjectTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_greatWorkObject);
}

// Linux XP2 RVA 0x2c5c180
::Serialization::OStream& ResolutionGreatWorkObjectTarget::Write(::Serialization::OStream& saveTo) const {
    saveTo << 3;
    Serialization::WriteIndexToHash(saveTo, static_cast<uint>(m_greatWorkObject), Definitions::GetGreatWorkObjectTypeDefinitions());
    saveTo << m_possibleTargets;
    saveTo << m_chosenTargets;
    return saveTo;
}

// Linux XP2 RVA 0x2c5c1e0
::Serialization::IStream& ResolutionGreatWorkObjectTarget::Read(::Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    m_greatWorkObject = static_cast<GreatWorkObjectTypes>(Serialization::ReadHashToIndex(loadFrom, Definitions::GetGreatWorkObjectTypeDefinitions()));
    Serialization::ReadVersioned(loadFrom, m_possibleTargets, version, 2, m_possibleTargets);
    Serialization::ReadVersioned(loadFrom, m_chosenTargets, version, 3, m_chosenTargets);
    return loadFrom;
}

} // namespace GameCore::Congress
