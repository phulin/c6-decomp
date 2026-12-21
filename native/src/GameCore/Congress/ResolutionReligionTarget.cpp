#include "GameCore/Congress/ResolutionReligionTarget.hpp"
#include "GameCore/Congress/TargetStreams.inl"
#include "GameCore/Player/Manager.hpp"
#include "Types/StaticArray.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/ReligionData.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c58b20
const char * ResolutionReligionTarget::GetResolutionTypeString() const { return "ReligionType"; }

// Linux XP2 RVA 0x2c58b30
::String::Basic ResolutionReligionTarget::GetTargetTypeString() const {
    const auto* row = Definitions::GetReligionDefinitions().Find(static_cast<uint>(m_religion));
    return row ? String::Basic(row->GetReligionType()) : String::Basic();
}

// Linux XP2 RVA 0x2c58b80
::String::Basic ResolutionReligionTarget::GetTargetStringForUI() const {
    const auto* religion = Game::Religion::Get().GetReligion(m_religion);
    return religion ? religion->GetName() : String::Basic();
}

// Linux XP2 RVA 0x2c58bc0
void ResolutionReligionTarget::FindResolutionOptions() {
    const auto& players = Player::Manager::GetInstance().GetAliveMajorIDs();
    const auto& options = Game::Religion::Get().GetReligions();
    auto player = players.begin();
    const auto playersEnd = players.end();
    for (; player != playersEnd; ++player) {
        m_possibleTargets[static_cast<size_t>(*player)].clear();
        for (const auto& option : options)
            m_possibleTargets[static_cast<size_t>(*player)].push_back(option.m_eReligion);
        m_chosenTargets[static_cast<size_t>(*player)] = static_cast<ReligionTypes>(-1);
    }
}

// Linux XP2 RVA 0x2c58ca0
void ResolutionReligionTarget::GetPossibleResolutionTargetStrings(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Game::Religion::Get();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* religion = definitions.GetReligion(value))
            output.push_back(religion->GetName());
    }
}

// Linux XP2 RVA 0x2c58d60
void ResolutionReligionTarget::GetPossibleResolutionTargetStringsForUI(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Game::Religion::Get();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* religion = definitions.GetReligion(value))
            output.push_back(religion->GetName());
    }
}

// Linux XP2 RVA 0x2c61490
void ResolutionReligionTarget::SubmitTarget(PlayerTypes player, const ReligionTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}

// Linux XP2 RVA 0x2c614c0
const ::Types::Vector<ReligionTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionReligionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, ReligionTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

// Linux XP2 RVA 0x2c58e20
void ResolutionReligionTarget::SetFinalTarget(uint eCollectionIndex) {
    m_religion = static_cast<ReligionTypes>(eCollectionIndex);
}

// Linux XP2 RVA 0x2c58e30
void ResolutionReligionTarget::SetPlayerChoiceToDefault(PlayerTypes ePlayer) {
    m_chosenTargets[static_cast<size_t>(ePlayer)] = m_possibleTargets[static_cast<size_t>(ePlayer)][0];
}

// Linux XP2 RVA 0x2c58e70
void ResolutionReligionTarget::GetPossibleResolutionTargetHashesFor(PlayerTypes player, ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetReligionDefinitions();
    hashes.clear();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            hashes.push_back(row->GetReligionTypeHash());
    }
}

// Linux XP2 RVA 0x2c58f10
void ResolutionReligionTarget::SetPossibleResolutionTargetsByHashFor(PlayerTypes player, const ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetReligionDefinitions();
    m_possibleTargets[static_cast<size_t>(player)].clear();
    for (auto hash : hashes) {
        if (const auto* row = definitions.Find(hash))
            m_possibleTargets[static_cast<size_t>(player)].push_back(static_cast<ReligionTypes>(row->GetCollectionIndex()));
    }
}

// Linux XP2 RVA 0x2c58fd0
void ResolutionReligionTarget::GetChosenTargetNames(::Types::StaticArray<String::Basic, 64>& output) const {
    const auto& definitions = Game::Religion::Get();
    for (uint i = 0; i < m_chosenTargets.size(); ++i) {
        if (static_cast<uint>(m_chosenTargets[i]) == UINT32_MAX) output[i].Empty();
        else if (const auto* row = definitions.GetReligion(m_chosenTargets[i])) output[i] = row->GetName().c_str();
        else output[i].Empty();
    }
}

// Linux XP2 RVA 0x2c590c0
int ResolutionReligionTarget::GetChosenTargetIndices(::Types::StaticArray<uint, 64>& hashes) const {
    for (uint i = 0; i < m_chosenTargets.size(); ++i)
        hashes[i] = static_cast<uint>(m_chosenTargets[i]);
    return Definitions::GetReligionDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c614d0
uint ResolutionReligionTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_religion);
}

// Linux XP2 RVA 0x2c59130
::Serialization::OStream& ResolutionReligionTarget::Write(::Serialization::OStream& saveTo) const {
    saveTo << 2;
    saveTo << m_religion;
    saveTo << m_possibleTargets;
    saveTo << m_chosenTargets;
    return saveTo;
}

// Linux XP2 RVA 0x2c59190
::Serialization::IStream& ResolutionReligionTarget::Read(::Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    loadFrom >> m_religion;
    loadFrom >> m_possibleTargets;
    Serialization::ReadVersioned(loadFrom, m_chosenTargets, version, 2, m_chosenTargets);
    return loadFrom;
}

} // namespace GameCore::Congress
