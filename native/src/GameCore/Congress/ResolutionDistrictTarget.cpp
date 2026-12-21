#include "GameCore/Congress/ResolutionDistrictTarget.hpp"
#include "GameCore/Congress/TargetStreams.inl"
#include "GameCore/Player/Manager.hpp"
#include "Types/StaticArray.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/District.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c59fb0
const char * ResolutionDistrictTarget::GetResolutionTypeString() const { return "DistrictType"; }

// Linux XP2 RVA 0x2c59fc0
::String::Basic ResolutionDistrictTarget::GetTargetTypeString() const {
    const auto* row = Definitions::GetDistrictDefinitions().Find(static_cast<uint>(m_district));
    return row ? String::Basic(row->GetDistrictType()) : String::Basic();
}

// Linux XP2 RVA 0x2c5a010
::String::Basic ResolutionDistrictTarget::GetTargetStringForUI() const {
    const auto* row = Definitions::GetDistrictDefinitions().Find(static_cast<uint>(m_district));
    return row ? String::Basic(row->GetName()) : String::Basic();
}

// Linux XP2 RVA 0x2c5a060
void ResolutionDistrictTarget::FindResolutionOptions() {
    const auto& players = Player::Manager::GetInstance().GetAliveMajorIDs();
    const auto& options = Definitions::GetDistrictDefinitions();
    auto player = players.begin();
    const auto playerEnd = players.end();
    for (; player != playerEnd; ++player) {
        m_possibleTargets[static_cast<size_t>(*player)].clear();
        for (const auto& option : options)
            m_possibleTargets[static_cast<size_t>(*player)].push_back(static_cast<DistrictTypes>(option->GetCollectionIndex()));
        m_chosenTargets[static_cast<size_t>(*player)] = static_cast<DistrictTypes>(-1);
    }
}

// Linux XP2 RVA 0x2c5a170
void ResolutionDistrictTarget::GetPossibleResolutionTargetStrings(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetDistrictDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetDistrictType()));
    }
}

// Linux XP2 RVA 0x2c5a230
void ResolutionDistrictTarget::GetPossibleResolutionTargetStringsForUI(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetDistrictDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetName()));
    }
}

// Linux XP2 RVA 0x2c61560
void ResolutionDistrictTarget::SubmitTarget(PlayerTypes player, const DistrictTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}

// Linux XP2 RVA 0x2c61580
const ::Types::Vector<DistrictTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionDistrictTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, DistrictTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

// Linux XP2 RVA 0x2c5a2f0
void ResolutionDistrictTarget::SetFinalTarget(uint eCollectionIndex) {
    m_district = static_cast<DistrictTypes>(eCollectionIndex);
}

// Linux XP2 RVA 0x2c5a300
void ResolutionDistrictTarget::SetPlayerChoiceToDefault(PlayerTypes ePlayer) {
    m_chosenTargets[static_cast<size_t>(ePlayer)] = m_possibleTargets[static_cast<size_t>(ePlayer)][0];
}

// Linux XP2 RVA 0x2c5a340
void ResolutionDistrictTarget::GetPossibleResolutionTargetHashesFor(PlayerTypes player, ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetDistrictDefinitions();
    hashes.clear();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            hashes.push_back(row->GetDistrictTypeHash());
    }
}

// Linux XP2 RVA 0x2c5a3e0
void ResolutionDistrictTarget::SetPossibleResolutionTargetsByHashFor(PlayerTypes player, const ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetDistrictDefinitions();
    m_possibleTargets[static_cast<size_t>(player)].clear();
    for (auto hash : hashes) {
        if (const auto* row = definitions.Find(hash))
            m_possibleTargets[static_cast<size_t>(player)].push_back(static_cast<DistrictTypes>(row->GetCollectionIndex()));
    }
}

// Linux XP2 RVA 0x2c5a4a0
void ResolutionDistrictTarget::GetChosenTargetNames(::Types::StaticArray<String::Basic, 64>& output) const {
    const auto& definitions = Definitions::GetDistrictDefinitions();
    for (uint i = 0; i < m_chosenTargets.size(); ++i) {
        const auto* row = static_cast<uint>(m_chosenTargets[i]) == UINT32_MAX ? nullptr
            : definitions.At(static_cast<uint>(m_chosenTargets[i]));
        if (row) output[i] = row->GetName();
        else output[i].Empty();
    }
}

// Linux XP2 RVA 0x2c5a550
int ResolutionDistrictTarget::GetChosenTargetIndices(::Types::StaticArray<uint, 64>& hashes) const {
    for (uint i = 0; i < m_chosenTargets.size(); ++i)
        hashes[i] = static_cast<uint>(m_chosenTargets[i]);
    return Definitions::GetDistrictDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c61590
uint ResolutionDistrictTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_district);
}

// Linux XP2 RVA 0x2c5a5c0
::Serialization::OStream& ResolutionDistrictTarget::Write(::Serialization::OStream& saveTo) const {
    saveTo << 3;
    Serialization::WriteIndexToHash(saveTo, static_cast<uint>(m_district), Definitions::GetDistrictDefinitions());
    saveTo << m_possibleTargets;
    saveTo << m_chosenTargets;
    return saveTo;
}

// Linux XP2 RVA 0x2c5a620
::Serialization::IStream& ResolutionDistrictTarget::Read(::Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    m_district = static_cast<DistrictTypes>(Serialization::ReadHashToIndex(loadFrom, Definitions::GetDistrictDefinitions()));
    Serialization::ReadVersioned(loadFrom, m_possibleTargets, version, 2, m_possibleTargets);
    Serialization::ReadVersioned(loadFrom, m_chosenTargets, version, 3, m_chosenTargets);
    return loadFrom;
}

} // namespace GameCore::Congress
