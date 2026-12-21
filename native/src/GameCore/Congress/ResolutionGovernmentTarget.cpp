#include "GameCore/Congress/ResolutionGovernmentTarget.hpp"
#include "GameCore/Congress/TargetStreams.inl"
#include "GameCore/Player/Manager.hpp"
#include "Types/StaticArray.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Government.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c5ad90
const char * ResolutionGovernmentTarget::GetResolutionTypeString() const { return "GovernmentType"; }

// Linux XP2 RVA 0x2c5ada0
::String::Basic ResolutionGovernmentTarget::GetTargetTypeString() const {
    const auto* row = Definitions::GetGovernmentDefinitions().Find(static_cast<uint>(m_government));
    return row ? String::Basic(row->GetGovernmentType()) : String::Basic();
}

// Linux XP2 RVA 0x2c5adf0
::String::Basic ResolutionGovernmentTarget::GetTargetStringForUI() const {
    const auto* row = Definitions::GetGovernmentDefinitions().Find(static_cast<uint>(m_government));
    return row ? String::Basic(row->GetName()) : String::Basic();
}

// Linux XP2 RVA 0x2c5ae40
void ResolutionGovernmentTarget::FindResolutionOptions() {
    const auto& players = Player::Manager::GetInstance().GetAliveMajorIDs();
    const auto& options = Definitions::GetGovernmentDefinitions();
    auto player = players.begin();
    const auto playersEnd = players.end();
    for (; player != playersEnd; ++player) {
        m_possibleTargets[static_cast<size_t>(*player)].clear();
        for (const auto& option : options)
            m_possibleTargets[static_cast<size_t>(*player)].push_back(static_cast<GovernmentTypes>(option->GetCollectionIndex()));
        m_chosenTargets[static_cast<size_t>(*player)] = static_cast<GovernmentTypes>(-1);
    }
}

// Linux XP2 RVA 0x2c5af50
void ResolutionGovernmentTarget::GetPossibleResolutionTargetStrings(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetGovernmentDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetGovernmentType()));
    }
}

// Linux XP2 RVA 0x2c5b010
void ResolutionGovernmentTarget::GetPossibleResolutionTargetStringsForUI(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetGovernmentDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetName()));
    }
}

// Linux XP2 RVA 0x2c615e0
void ResolutionGovernmentTarget::SubmitTarget(PlayerTypes player, const GovernmentTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}

// Linux XP2 RVA 0x2c61600
const ::Types::Vector<GovernmentTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionGovernmentTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, GovernmentTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

// Linux XP2 RVA 0x2c5b0d0
void ResolutionGovernmentTarget::SetFinalTarget(uint eCollectionIndex) {
    m_government = static_cast<GovernmentTypes>(eCollectionIndex);
}

// Linux XP2 RVA 0x2c5b0e0
void ResolutionGovernmentTarget::SetPlayerChoiceToDefault(PlayerTypes ePlayer) {
    m_chosenTargets[static_cast<size_t>(ePlayer)] = m_possibleTargets[static_cast<size_t>(ePlayer)][0];
}

// Linux XP2 RVA 0x2c5b120
void ResolutionGovernmentTarget::GetPossibleResolutionTargetHashesFor(PlayerTypes player, ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetGovernmentDefinitions();
    hashes.clear();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            hashes.push_back(row->GetGovernmentTypeHash());
    }
}

// Linux XP2 RVA 0x2c5b1c0
void ResolutionGovernmentTarget::SetPossibleResolutionTargetsByHashFor(PlayerTypes player, const ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetGovernmentDefinitions();
    m_possibleTargets[static_cast<size_t>(player)].clear();
    for (auto hash : hashes) {
        if (const auto* row = definitions.Find(hash))
            m_possibleTargets[static_cast<size_t>(player)].push_back(static_cast<GovernmentTypes>(row->GetCollectionIndex()));
    }
}

// Linux XP2 RVA 0x2c5b280
void ResolutionGovernmentTarget::GetChosenTargetNames(::Types::StaticArray<String::Basic, 64>& output) const {
    const auto& definitions = Definitions::GetGovernmentDefinitions();
    for (uint i = 0; i < m_chosenTargets.size(); ++i) {
        if (static_cast<uint>(m_chosenTargets[i]) == UINT32_MAX) output[i].Empty();
        else if (const auto* row = definitions.At(static_cast<uint>(m_chosenTargets[i]))) output[i] = row->GetName();
        else output[i].Empty();
    }
}

// Linux XP2 RVA 0x2c5b330
int ResolutionGovernmentTarget::GetChosenTargetIndices(::Types::StaticArray<uint, 64>& hashes) const {
    for (uint i = 0; i < m_chosenTargets.size(); ++i)
        hashes[i] = static_cast<uint>(m_chosenTargets[i]);
    return Definitions::GetGovernmentDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c61610
uint ResolutionGovernmentTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_government);
}

// Linux XP2 RVA 0x2c5b3a0
::Serialization::OStream& ResolutionGovernmentTarget::Write(::Serialization::OStream& saveTo) const {
    saveTo << 3;
    Serialization::WriteIndexToHash(saveTo, static_cast<uint>(m_government), Definitions::GetGovernmentDefinitions());
    saveTo << m_possibleTargets;
    saveTo << m_chosenTargets;
    return saveTo;
}

// Linux XP2 RVA 0x2c5b400
::Serialization::IStream& ResolutionGovernmentTarget::Read(::Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    m_government = static_cast<GovernmentTypes>(Serialization::ReadHashToIndex(loadFrom, Definitions::GetGovernmentDefinitions()));
    Serialization::ReadVersioned(loadFrom, m_possibleTargets, version, 2, m_possibleTargets);
    Serialization::ReadVersioned(loadFrom, m_chosenTargets, version, 3, m_chosenTargets);
    return loadFrom;
}

} // namespace GameCore::Congress
