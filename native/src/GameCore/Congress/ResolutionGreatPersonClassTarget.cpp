#include "GameCore/Congress/ResolutionGreatPersonClassTarget.hpp"
#include "GameCore/Congress/TargetStreams.inl"
#include "GameCore/Player/Manager.hpp"
#include "Types/StaticArray.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c5c260
const char * ResolutionGreatPersonClassTarget::GetResolutionTypeString() const { return "GreatPersonClassType"; }

// Linux XP2 RVA 0x2c5c270
::String::Basic ResolutionGreatPersonClassTarget::GetTargetTypeString() const {
    const auto* row = Definitions::GetGreatPersonClassDefinitions().Find(static_cast<uint>(m_greatPersonClass));
    return row ? String::Basic(row->GetGreatPersonClassType()) : String::Basic();
}

// Linux XP2 RVA 0x2c5c2c0
::String::Basic ResolutionGreatPersonClassTarget::GetTargetStringForUI() const {
    const auto* row = Definitions::GetGreatPersonClassDefinitions().Find(static_cast<uint>(m_greatPersonClass));
    return row ? String::Basic(row->GetName()) : String::Basic();
}

// Linux XP2 RVA 0x2c5c310
void ResolutionGreatPersonClassTarget::FindResolutionOptions() {
    const auto& players = Player::Manager::GetInstance().GetAliveMajorIDs();
    const auto& options = Definitions::GetGreatPersonClassDefinitions();
    auto player = players.begin();
    const auto playersEnd = players.end();
    for (; player != playersEnd; ++player) {
        m_possibleTargets[static_cast<size_t>(*player)].clear();
        for (const auto& option : options)
            m_possibleTargets[static_cast<size_t>(*player)].push_back(static_cast<GreatPersonClassTypes>(option->GetCollectionIndex()));
        m_chosenTargets[static_cast<size_t>(*player)] = static_cast<GreatPersonClassTypes>(-1);
    }
}

// Linux XP2 RVA 0x2c5c420
void ResolutionGreatPersonClassTarget::GetPossibleResolutionTargetStrings(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetGreatPersonClassDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetGreatPersonClassType()));
    }
}

// Linux XP2 RVA 0x2c5c4e0
void ResolutionGreatPersonClassTarget::GetPossibleResolutionTargetStringsForUI(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetGreatPersonClassDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetName()));
    }
}

// Linux XP2 RVA 0x2c616a0
void ResolutionGreatPersonClassTarget::SubmitTarget(PlayerTypes player, const GreatPersonClassTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}

// Linux XP2 RVA 0x2c616c0
const ::Types::Vector<GreatPersonClassTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionGreatPersonClassTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, GreatPersonClassTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

// Linux XP2 RVA 0x2c5c5a0
void ResolutionGreatPersonClassTarget::SetFinalTarget(uint eCollectionIndex) {
    m_greatPersonClass = static_cast<GreatPersonClassTypes>(eCollectionIndex);
}

// Linux XP2 RVA 0x2c5c5b0
void ResolutionGreatPersonClassTarget::SetPlayerChoiceToDefault(PlayerTypes ePlayer) {
    m_chosenTargets[static_cast<size_t>(ePlayer)] = m_possibleTargets[static_cast<size_t>(ePlayer)][0];
}

// Linux XP2 RVA 0x2c5c5f0
void ResolutionGreatPersonClassTarget::GetPossibleResolutionTargetHashesFor(PlayerTypes player, ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetGreatPersonClassDefinitions();
    hashes.clear();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            hashes.push_back(row->GetGreatPersonClassTypeHash());
    }
}

// Linux XP2 RVA 0x2c5c690
void ResolutionGreatPersonClassTarget::SetPossibleResolutionTargetsByHashFor(PlayerTypes player, const ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetGreatPersonClassDefinitions();
    m_possibleTargets[static_cast<size_t>(player)].clear();
    for (auto hash : hashes) {
        if (const auto* row = definitions.Find(hash))
            m_possibleTargets[static_cast<size_t>(player)].push_back(static_cast<GreatPersonClassTypes>(row->GetCollectionIndex()));
    }
}

// Linux XP2 RVA 0x2c5c750
void ResolutionGreatPersonClassTarget::GetChosenTargetNames(::Types::StaticArray<String::Basic, 64>& output) const {
    const auto& definitions = Definitions::GetGreatPersonClassDefinitions();
    for (uint i = 0; i < m_chosenTargets.size(); ++i) {
        if (static_cast<uint>(m_chosenTargets[i]) == UINT32_MAX) output[i].Empty();
        else if (const auto* row = definitions.At(static_cast<uint>(m_chosenTargets[i]))) output[i] = row->GetName();
        else output[i].Empty();
    }
}

// Linux XP2 RVA 0x2c5c800
int ResolutionGreatPersonClassTarget::GetChosenTargetIndices(::Types::StaticArray<uint, 64>& hashes) const {
    for (uint i = 0; i < m_chosenTargets.size(); ++i)
        hashes[i] = static_cast<uint>(m_chosenTargets[i]);
    return Definitions::GetGreatPersonClassDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c616d0
uint ResolutionGreatPersonClassTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_greatPersonClass);
}

// Linux XP2 RVA 0x2c5c870
::Serialization::OStream& ResolutionGreatPersonClassTarget::Write(::Serialization::OStream& saveTo) const {
    saveTo << 3;
    Serialization::WriteIndexToHash(saveTo, static_cast<uint>(m_greatPersonClass), Definitions::GetGreatPersonClassDefinitions());
    saveTo << m_possibleTargets;
    saveTo << m_chosenTargets;
    return saveTo;
}

// Linux XP2 RVA 0x2c5c8d0
::Serialization::IStream& ResolutionGreatPersonClassTarget::Read(::Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    m_greatPersonClass = static_cast<GreatPersonClassTypes>(Serialization::ReadHashToIndex(loadFrom, Definitions::GetGreatPersonClassDefinitions()));
    Serialization::ReadVersioned(loadFrom, m_possibleTargets, version, 2, m_possibleTargets);
    Serialization::ReadVersioned(loadFrom, m_chosenTargets, version, 3, m_chosenTargets);
    return loadFrom;
}

} // namespace GameCore::Congress
