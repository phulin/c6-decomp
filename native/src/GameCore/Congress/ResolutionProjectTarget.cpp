#include "GameCore/Congress/ResolutionProjectTarget.hpp"
#include "GameCore/Congress/TargetStreams.inl"
#include "GameCore/Player/Manager.hpp"
#include "Types/StaticArray.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Project.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c5b480
const char * ResolutionProjectTarget::GetResolutionTypeString() const { return "ProjectType"; }

// Linux XP2 RVA 0x2c5b490
::String::Basic ResolutionProjectTarget::GetTargetTypeString() const {
    const auto* row = Definitions::GetProjectDefinitions().Find(static_cast<uint>(m_project));
    return row ? String::Basic(row->GetProjectType()) : String::Basic();
}

// Linux XP2 RVA 0x2c5b4e0
::String::Basic ResolutionProjectTarget::GetTargetStringForUI() const {
    const auto* row = Definitions::GetProjectDefinitions().Find(static_cast<uint>(m_project));
    return row ? String::Basic(row->GetName()) : String::Basic();
}

// Linux XP2 RVA 0x2c5b530
void ResolutionProjectTarget::FindResolutionOptions() {
    const auto& players = Player::Manager::GetInstance().GetAliveMajorIDs();
    const auto& options = Definitions::GetProjectDefinitions();
    for (auto player : players) {
        const auto index = static_cast<size_t>(player);
        m_possibleTargets[index].clear();
        for (const auto& option : options)
            m_possibleTargets[index].push_back(static_cast<ProjectTypes>(option->GetCollectionIndex()));
        m_chosenTargets[index] = static_cast<ProjectTypes>(-1);
    }
}

// Linux XP2 RVA 0x2c5b640
void ResolutionProjectTarget::GetPossibleResolutionTargetStrings(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetProjectDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetProjectType()));
    }
}

// Linux XP2 RVA 0x2c5b700
void ResolutionProjectTarget::GetPossibleResolutionTargetStringsForUI(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetProjectDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetName()));
    }
}

// Linux XP2 RVA 0x2c61620
void ResolutionProjectTarget::SubmitTarget(PlayerTypes player, const ProjectTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}

// Linux XP2 RVA 0x2c61640
const ::Types::Vector<ProjectTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionProjectTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, ProjectTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

// Linux XP2 RVA 0x2c5b7c0
void ResolutionProjectTarget::SetFinalTarget(uint eCollectionIndex) {
    m_project = static_cast<ProjectTypes>(eCollectionIndex);
}

// Linux XP2 RVA 0x2c5b7d0
void ResolutionProjectTarget::SetPlayerChoiceToDefault(PlayerTypes ePlayer) {
    const auto index = static_cast<size_t>(ePlayer);
    m_chosenTargets[index] = m_possibleTargets[index][0];
}

// Linux XP2 RVA 0x2c5b810
void ResolutionProjectTarget::GetPossibleResolutionTargetHashesFor(PlayerTypes player, ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetProjectDefinitions();
    hashes.clear();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            hashes.push_back(row->GetProjectTypeHash());
    }
}

// Linux XP2 RVA 0x2c5b8b0
void ResolutionProjectTarget::SetPossibleResolutionTargetsByHashFor(PlayerTypes player, const ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetProjectDefinitions();
    auto& options = m_possibleTargets[static_cast<size_t>(player)];
    options.clear();
    for (auto hash : hashes) {
        if (const auto* row = definitions.Find(hash))
            options.push_back(static_cast<ProjectTypes>(row->GetCollectionIndex()));
    }
}

// Linux XP2 RVA 0x2c5b970
void ResolutionProjectTarget::GetChosenTargetNames(::Types::StaticArray<String::Basic, 64>& output) const {
    const auto& definitions = Definitions::GetProjectDefinitions();
    for (uint i = 0; i < m_chosenTargets.size(); ++i) {
        const auto value = m_chosenTargets[i];
        const auto* row = static_cast<uint>(value) == UINT32_MAX ? nullptr
            : definitions.At(static_cast<uint>(value));
        if (row) output[i] = row->GetName();
        else output[i].Empty();
    }
}

// Linux XP2 RVA 0x2c5ba20
int ResolutionProjectTarget::GetChosenTargetIndices(::Types::StaticArray<uint, 64>& hashes) const {
    for (uint i = 0; i < m_chosenTargets.size(); ++i)
        hashes[i] = static_cast<uint>(m_chosenTargets[i]);
    return Definitions::GetProjectDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c61650
uint ResolutionProjectTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_project);
}

// Linux XP2 RVA 0x2c5ba90
::Serialization::OStream& ResolutionProjectTarget::Write(::Serialization::OStream& saveTo) const {
    saveTo << 3;
    Serialization::WriteIndexToHash(saveTo, static_cast<uint>(m_project), Definitions::GetProjectDefinitions());
    return saveTo << m_possibleTargets << m_chosenTargets;
}

// Linux XP2 RVA 0x2c5baf0
::Serialization::IStream& ResolutionProjectTarget::Read(::Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    m_project = static_cast<ProjectTypes>(Serialization::ReadHashToIndex(loadFrom, Definitions::GetProjectDefinitions()));
    Serialization::ReadVersioned(loadFrom, m_possibleTargets, version, 2, m_possibleTargets);
    return Serialization::ReadVersioned(loadFrom, m_chosenTargets, version, 3, m_chosenTargets);
}

} // namespace GameCore::Congress
