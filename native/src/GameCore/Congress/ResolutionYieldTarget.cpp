#include "GameCore/Congress/ResolutionYieldTarget.hpp"
#include "GameCore/Congress/TargetStreams.inl"
#include "GameCore/Player/Manager.hpp"
#include "Types/StaticArray.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Yield.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c5d730
const char * ResolutionYieldTarget::GetResolutionTypeString() const { return "YieldType"; }

// Linux XP2 RVA 0x2c5d740
::String::Basic ResolutionYieldTarget::GetTargetTypeString() const {
    const auto* row = Definitions::GetYieldDefinitions().Find(static_cast<uint>(m_yield));
    return row ? String::Basic(row->GetYieldType()) : String::Basic();
}

// Linux XP2 RVA 0x2c5d790
::String::Basic ResolutionYieldTarget::GetTargetStringForUI() const {
    const auto* row = Definitions::GetYieldDefinitions().Find(static_cast<uint>(m_yield));
    return row ? String::Basic(row->GetName()) : String::Basic();
}

// Linux XP2 RVA 0x2c5d7e0
void ResolutionYieldTarget::FindResolutionOptions() {
    const auto& players = Player::Manager::GetInstance().GetAliveMajorIDs();
    const auto& options = Definitions::GetYieldDefinitions();
    for (auto player : players) {
        const auto index = static_cast<size_t>(player);
        m_possibleTargets[index].clear();
        for (const auto& option : options)
            m_possibleTargets[index].push_back(static_cast<YieldTypes>(option->GetCollectionIndex()));
        m_chosenTargets[index] = static_cast<YieldTypes>(-1);
    }
}

// Linux XP2 RVA 0x2c5d8f0
void ResolutionYieldTarget::GetPossibleResolutionTargetStrings(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetYieldDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetYieldType()));
    }
}

// Linux XP2 RVA 0x2c5d9b0
void ResolutionYieldTarget::GetPossibleResolutionTargetStringsForUI(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetYieldDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetName()));
    }
}

// Linux XP2 RVA 0x2c61760
void ResolutionYieldTarget::SubmitTarget(PlayerTypes player, const YieldTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}

// Linux XP2 RVA 0x2c61780
const ::Types::Vector<YieldTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionYieldTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, YieldTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

// Linux XP2 RVA 0x2c5da70
void ResolutionYieldTarget::SetFinalTarget(uint eCollectionIndex) {
    m_yield = static_cast<YieldTypes>(eCollectionIndex);
}

// Linux XP2 RVA 0x2c5da80
void ResolutionYieldTarget::SetPlayerChoiceToDefault(PlayerTypes ePlayer) {
    const auto index = static_cast<size_t>(ePlayer);
    m_chosenTargets[index] = m_possibleTargets[index][0];
}

// Linux XP2 RVA 0x2c5dac0
void ResolutionYieldTarget::GetPossibleResolutionTargetHashesFor(PlayerTypes player, ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetYieldDefinitions();
    hashes.clear();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            hashes.push_back(row->GetYieldTypeHash());
    }
}

// Linux XP2 RVA 0x2c5db60
void ResolutionYieldTarget::SetPossibleResolutionTargetsByHashFor(PlayerTypes player, const ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetYieldDefinitions();
    auto& options = m_possibleTargets[static_cast<size_t>(player)];
    options.clear();
    for (auto hash : hashes) {
        if (const auto* row = definitions.Find(hash))
            options.push_back(static_cast<YieldTypes>(row->GetCollectionIndex()));
    }
}

// Linux XP2 RVA 0x2c5dc20
void ResolutionYieldTarget::GetChosenTargetNames(::Types::StaticArray<String::Basic, 64>& output) const {
    const auto& definitions = Definitions::GetYieldDefinitions();
    for (uint i = 0; i < m_chosenTargets.size(); ++i) {
        const auto value = m_chosenTargets[i];
        const auto* row = static_cast<uint>(value) == UINT32_MAX ? nullptr
            : definitions.At(static_cast<uint>(value));
        if (row) output[i] = row->GetName();
        else output[i].Empty();
    }
}

// Linux XP2 RVA 0x2c5dcd0
int ResolutionYieldTarget::GetChosenTargetIndices(::Types::StaticArray<uint, 64>& hashes) const {
    for (uint i = 0; i < m_chosenTargets.size(); ++i)
        hashes[i] = static_cast<uint>(m_chosenTargets[i]);
    return Definitions::GetYieldDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c61790
uint ResolutionYieldTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_yield);
}

// Linux XP2 RVA 0x2c5dd40
::Serialization::OStream& ResolutionYieldTarget::Write(::Serialization::OStream& saveTo) const {
    saveTo << 3;
    Serialization::WriteIndexToHash(saveTo, static_cast<uint>(m_yield), Definitions::GetYieldDefinitions());
    return saveTo << m_possibleTargets << m_chosenTargets;
}

// Linux XP2 RVA 0x2c5dda0
::Serialization::IStream& ResolutionYieldTarget::Read(::Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    m_yield = static_cast<YieldTypes>(Serialization::ReadHashToIndex(loadFrom, Definitions::GetYieldDefinitions()));
    Serialization::ReadVersioned(loadFrom, m_possibleTargets, version, 2, m_possibleTargets);
    return Serialization::ReadVersioned(loadFrom, m_chosenTargets, version, 3, m_chosenTargets);
}

} // namespace GameCore::Congress
