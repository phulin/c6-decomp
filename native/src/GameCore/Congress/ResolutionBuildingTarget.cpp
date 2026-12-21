#include "GameCore/Congress/ResolutionBuildingTarget.hpp"
#include "GameCore/Congress/TargetStreams.inl"
#include "GameCore/Player/Manager.hpp"
#include "Types/StaticArray.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Building.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c5de20
const char * ResolutionBuildingTarget::GetResolutionTypeString() const { return "BuildingType"; }

// Linux XP2 RVA 0x2c5de30
::String::Basic ResolutionBuildingTarget::GetTargetTypeString() const {
    const auto* row = Definitions::GetBuildingDefinitions().Find(static_cast<uint>(m_building));
    return row ? String::Basic(row->GetBuildingType()) : String::Basic();
}

// Linux XP2 RVA 0x2c5de80
::String::Basic ResolutionBuildingTarget::GetTargetStringForUI() const {
    const auto* row = Definitions::GetBuildingDefinitions().Find(static_cast<uint>(m_building));
    return row ? String::Basic(row->GetName()) : String::Basic();
}

// Linux XP2 RVA 0x2c5ded0
void ResolutionBuildingTarget::FindResolutionOptions() {
    const auto& players = Player::Manager::GetInstance().GetAliveMajorIDs();
    const auto& options = Definitions::GetBuildingDefinitions();
    auto player = players.begin();
    const auto playersEnd = players.end();
    for (; player != playersEnd; ++player) {
        m_possibleTargets[static_cast<size_t>(*player)].clear();
        for (const auto& option : options)
            m_possibleTargets[static_cast<size_t>(*player)].push_back(static_cast<BuildingTypes>(option->GetCollectionIndex()));
        m_chosenTargets[static_cast<size_t>(*player)] = static_cast<BuildingTypes>(-1);
    }
}

// Linux XP2 RVA 0x2c5dfe0
void ResolutionBuildingTarget::GetPossibleResolutionTargetStrings(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetBuildingDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetBuildingType()));
    }
}

// Linux XP2 RVA 0x2c5e0a0
void ResolutionBuildingTarget::GetPossibleResolutionTargetStringsForUI(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetBuildingDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetName()));
    }
}

// Linux XP2 RVA 0x2c617a0
void ResolutionBuildingTarget::SubmitTarget(PlayerTypes player, const BuildingTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}

// Linux XP2 RVA 0x2c617c0
const ::Types::Vector<BuildingTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionBuildingTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, BuildingTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

// Linux XP2 RVA 0x2c5e160
void ResolutionBuildingTarget::SetFinalTarget(uint eCollectionIndex) {
    m_building = static_cast<BuildingTypes>(eCollectionIndex);
}

// Linux XP2 RVA 0x2c5e170
void ResolutionBuildingTarget::SetPlayerChoiceToDefault(PlayerTypes ePlayer) {
    m_chosenTargets[static_cast<size_t>(ePlayer)] = m_possibleTargets[static_cast<size_t>(ePlayer)][0];
}

// Linux XP2 RVA 0x2c5e1b0
void ResolutionBuildingTarget::GetPossibleResolutionTargetHashesFor(PlayerTypes player, ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetBuildingDefinitions();
    hashes.clear();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            hashes.push_back(row->GetBuildingTypeHash());
    }
}

// Linux XP2 RVA 0x2c5e250
void ResolutionBuildingTarget::SetPossibleResolutionTargetsByHashFor(PlayerTypes player, const ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetBuildingDefinitions();
    m_possibleTargets[static_cast<size_t>(player)].clear();
    for (auto hash : hashes) {
        if (const auto* row = definitions.Find(hash))
            m_possibleTargets[static_cast<size_t>(player)].push_back(static_cast<BuildingTypes>(row->GetCollectionIndex()));
    }
}

// Linux XP2 RVA 0x2c5e310
void ResolutionBuildingTarget::GetChosenTargetNames(::Types::StaticArray<String::Basic, 64>& output) const {
    const auto& definitions = Definitions::GetBuildingDefinitions();
    for (uint i = 0; i < m_chosenTargets.size(); ++i) {
        if (static_cast<uint>(m_chosenTargets[i]) == UINT32_MAX) output[i].Empty();
        else if (const auto* row = definitions.At(static_cast<uint>(m_chosenTargets[i]))) output[i] = row->GetName();
        else output[i].Empty();
    }
}

// Linux XP2 RVA 0x2c5e3c0
int ResolutionBuildingTarget::GetChosenTargetIndices(::Types::StaticArray<uint, 64>& hashes) const {
    for (uint i = 0; i < m_chosenTargets.size(); ++i)
        hashes[i] = static_cast<uint>(m_chosenTargets[i]);
    return Definitions::GetBuildingDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c617d0
uint ResolutionBuildingTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_building);
}

// Linux XP2 RVA 0x2c5e430
::Serialization::OStream& ResolutionBuildingTarget::Write(::Serialization::OStream& saveTo) const {
    saveTo << 3;
    Serialization::WriteIndexToHash(saveTo, static_cast<uint>(m_building), Definitions::GetBuildingDefinitions());
    saveTo << m_possibleTargets;
    saveTo << m_chosenTargets;
    return saveTo;
}

// Linux XP2 RVA 0x2c5e490
::Serialization::IStream& ResolutionBuildingTarget::Read(::Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    m_building = static_cast<BuildingTypes>(Serialization::ReadHashToIndex(loadFrom, Definitions::GetBuildingDefinitions()));
    Serialization::ReadVersioned(loadFrom, m_possibleTargets, version, 2, m_possibleTargets);
    Serialization::ReadVersioned(loadFrom, m_chosenTargets, version, 3, m_chosenTargets);
    return loadFrom;
}

} // namespace GameCore::Congress
