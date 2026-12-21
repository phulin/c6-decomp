#include "GameCore/Congress/ResolutionFeatureTarget.hpp"
#include "GameCore/Congress/TargetStreams.inl"
#include "GameCore/Player/Manager.hpp"
#include "Types/StaticArray.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Feature.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c5e510
const char * ResolutionFeatureTarget::GetResolutionTypeString() const { return "FeatureType"; }

// Linux XP2 RVA 0x2c5e520
::String::Basic ResolutionFeatureTarget::GetTargetTypeString() const {
    const auto* row = Definitions::GetFeatureDefinitions().Find(static_cast<uint>(m_Feature));
    return row ? String::Basic(row->GetFeatureType()) : String::Basic();
}

// Linux XP2 RVA 0x2c5e570
::String::Basic ResolutionFeatureTarget::GetTargetStringForUI() const {
    const auto* row = Definitions::GetFeatureDefinitions().Find(static_cast<uint>(m_Feature));
    return row ? String::Basic(row->GetName()) : String::Basic();
}

// Linux XP2 RVA 0x2c5e5c0
void ResolutionFeatureTarget::FindResolutionOptions() {
    const auto& players = Player::Manager::GetInstance().GetAliveMajorIDs();
    const auto& options = Definitions::GetFeatureDefinitions();
    auto player = players.begin();
    const auto playersEnd = players.end();
    for (; player != playersEnd; ++player) {
        m_possibleTargets[static_cast<size_t>(*player)].clear();
        for (const auto& option : options)
            m_possibleTargets[static_cast<size_t>(*player)].push_back(static_cast<FeatureTypes>(option->GetCollectionIndex()));
        m_chosenTargets[static_cast<size_t>(*player)] = static_cast<FeatureTypes>(-1);
    }
}

// Linux XP2 RVA 0x2c5e6d0
void ResolutionFeatureTarget::GetPossibleResolutionTargetStrings(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetFeatureDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetFeatureType()));
    }
}

// Linux XP2 RVA 0x2c5e790
void ResolutionFeatureTarget::GetPossibleResolutionTargetStringsForUI(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetFeatureDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetName()));
    }
}

// Linux XP2 RVA 0x2c617e0
void ResolutionFeatureTarget::SubmitTarget(PlayerTypes player, const FeatureTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}

// Linux XP2 RVA 0x2c61800
const ::Types::Vector<FeatureTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionFeatureTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, FeatureTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

// Linux XP2 RVA 0x2c5e850
void ResolutionFeatureTarget::SetFinalTarget(uint eCollectionIndex) {
    m_Feature = static_cast<FeatureTypes>(eCollectionIndex);
}

// Linux XP2 RVA 0x2c5e860
void ResolutionFeatureTarget::SetPlayerChoiceToDefault(PlayerTypes ePlayer) {
    m_chosenTargets[static_cast<size_t>(ePlayer)] = m_possibleTargets[static_cast<size_t>(ePlayer)][0];
}

// Linux XP2 RVA 0x2c5e8a0
void ResolutionFeatureTarget::GetPossibleResolutionTargetHashesFor(PlayerTypes player, ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetFeatureDefinitions();
    hashes.clear();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            hashes.push_back(row->GetFeatureTypeHash());
    }
}

// Linux XP2 RVA 0x2c5e940
void ResolutionFeatureTarget::SetPossibleResolutionTargetsByHashFor(PlayerTypes player, const ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetFeatureDefinitions();
    m_possibleTargets[static_cast<size_t>(player)].clear();
    for (auto hash : hashes) {
        if (const auto* row = definitions.Find(hash))
            m_possibleTargets[static_cast<size_t>(player)].push_back(static_cast<FeatureTypes>(row->GetCollectionIndex()));
    }
}

// Linux XP2 RVA 0x2c5ea00
void ResolutionFeatureTarget::GetChosenTargetNames(::Types::StaticArray<String::Basic, 64>& output) const {
    const auto& definitions = Definitions::GetFeatureDefinitions();
    for (uint i = 0; i < m_chosenTargets.size(); ++i) {
        if (static_cast<uint>(m_chosenTargets[i]) == UINT32_MAX) output[i].Empty();
        else if (const auto* row = definitions.At(static_cast<uint>(m_chosenTargets[i]))) output[i] = row->GetName();
        else output[i].Empty();
    }
}

// Linux XP2 RVA 0x2c5eab0
int ResolutionFeatureTarget::GetChosenTargetIndices(::Types::StaticArray<uint, 64>& hashes) const {
    for (uint i = 0; i < m_chosenTargets.size(); ++i)
        hashes[i] = static_cast<uint>(m_chosenTargets[i]);
    return Definitions::GetFeatureDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c61810
uint ResolutionFeatureTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_Feature);
}

// Linux XP2 RVA 0x2c5eb20
::Serialization::OStream& ResolutionFeatureTarget::Write(::Serialization::OStream& saveTo) const {
    saveTo << 3;
    Serialization::WriteIndexToHash(saveTo, static_cast<uint>(m_Feature), Definitions::GetFeatureDefinitions());
    saveTo << m_possibleTargets;
    saveTo << m_chosenTargets;
    return saveTo;
}

// Linux XP2 RVA 0x2c5eb80
::Serialization::IStream& ResolutionFeatureTarget::Read(::Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    m_Feature = static_cast<FeatureTypes>(Serialization::ReadHashToIndex(loadFrom, Definitions::GetFeatureDefinitions()));
    Serialization::ReadVersioned(loadFrom, m_possibleTargets, version, 2, m_possibleTargets);
    Serialization::ReadVersioned(loadFrom, m_chosenTargets, version, 3, m_chosenTargets);
    return loadFrom;
}

} // namespace GameCore::Congress
