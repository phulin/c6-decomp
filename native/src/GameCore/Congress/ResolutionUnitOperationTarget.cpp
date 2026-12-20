#include "GameCore/Congress/ResolutionUnitOperationTarget.hpp"
#include "GameCore/Congress/TargetStreams.inl"
#include "GameCore/Player/Manager.hpp"
#include "Types/StaticArray.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Definition/Unit.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c5ec00
const char * ResolutionUnitOperationTarget::GetResolutionTypeString() const { return "OperationType"; }

// Linux XP2 RVA 0x2c5ec10
::String::Basic ResolutionUnitOperationTarget::GetTargetTypeString() const {
    const auto* row = Definitions::GetUnitOperationDefinitions().Find(static_cast<uint>(m_Operation));
    return row ? String::Basic(row->GetOperationType()) : String::Basic();
}

// Linux XP2 RVA 0x2c5ec60
::String::Basic ResolutionUnitOperationTarget::GetTargetStringForUI() const {
    const auto* row = Definitions::GetUnitOperationDefinitions().Find(static_cast<uint>(m_Operation));
    return row ? String::Basic(row->GetDescription()) : String::Basic();
}

// Linux XP2 RVA 0x2c5ecb0
void ResolutionUnitOperationTarget::FindResolutionOptions() {
    const auto& players = Player::Manager::GetInstance().GetAliveMajorIDs();
    const auto& options = Definitions::GetUnitOperationDefinitions();
    for (auto player : players) {
        const auto index = static_cast<size_t>(player);
        m_possibleTargets[index].clear();
        for (const auto& option : options)
            m_possibleTargets[index].push_back(static_cast<UnitOperationTypes>(option->GetCollectionIndex()));
        m_chosenTargets[index] = static_cast<UnitOperationTypes>(-1);
    }
}

// Linux XP2 RVA 0x2c5edc0
void ResolutionUnitOperationTarget::GetPossibleResolutionTargetStrings(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetUnitOperationDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetOperationType()));
    }
}

// Linux XP2 RVA 0x2c5ee80
void ResolutionUnitOperationTarget::GetPossibleResolutionTargetStringsForUI(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetUnitOperationDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetDescription()));
    }
}

// Linux XP2 RVA 0x2c61820
void ResolutionUnitOperationTarget::SubmitTarget(PlayerTypes player, const UnitOperationTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}

// Linux XP2 RVA 0x2c61840
const ::Types::Vector<UnitOperationTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionUnitOperationTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, UnitOperationTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

// Linux XP2 RVA 0x2c5ef40
void ResolutionUnitOperationTarget::SetFinalTarget(uint eCollectionIndex) {
    m_Operation = static_cast<UnitOperationTypes>(eCollectionIndex);
}

// Linux XP2 RVA 0x2c5ef50
void ResolutionUnitOperationTarget::SetPlayerChoiceToDefault(PlayerTypes ePlayer) {
    const auto index = static_cast<size_t>(ePlayer);
    m_chosenTargets[index] = m_possibleTargets[index][0];
}

// Linux XP2 RVA 0x2c5ef90
void ResolutionUnitOperationTarget::GetPossibleResolutionTargetHashesFor(PlayerTypes player, ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetUnitOperationDefinitions();
    hashes.clear();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            hashes.push_back(row->GetOperationTypeHash());
    }
}

// Linux XP2 RVA 0x2c5f030
void ResolutionUnitOperationTarget::SetPossibleResolutionTargetsByHashFor(PlayerTypes player, const ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetUnitOperationDefinitions();
    auto& options = m_possibleTargets[static_cast<size_t>(player)];
    options.clear();
    for (auto hash : hashes) {
        if (const auto* row = definitions.Find(hash))
            options.push_back(static_cast<UnitOperationTypes>(row->GetCollectionIndex()));
    }
}

// Linux XP2 RVA 0x2c5f0f0
void ResolutionUnitOperationTarget::GetChosenTargetNames(::Types::StaticArray<String::Basic, 64>& output) const {
    const auto& definitions = Definitions::GetUnitOperationDefinitions();
    for (uint i = 0; i < m_chosenTargets.size(); ++i) {
        const auto value = m_chosenTargets[i];
        const auto* row = static_cast<uint>(value) == UINT32_MAX ? nullptr
            : definitions.At(static_cast<uint>(value));
        if (row) output[i] = row->GetDescription();
        else output[i].Empty();
    }
}

// Linux XP2 RVA 0x2c5f1a0
int ResolutionUnitOperationTarget::GetChosenTargetIndices(::Types::StaticArray<uint, 64>& hashes) const {
    for (uint i = 0; i < m_chosenTargets.size(); ++i)
        hashes[i] = static_cast<uint>(m_chosenTargets[i]);
    return Definitions::GetUnitOperationDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c61850
uint ResolutionUnitOperationTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_Operation);
}

// Linux XP2 RVA 0x2c5f210
::Serialization::OStream& ResolutionUnitOperationTarget::Write(::Serialization::OStream& saveTo) const {
    saveTo << 3;
    Serialization::WriteIndexToHash(saveTo, static_cast<uint>(m_Operation), Definitions::GetUnitDefinitions());
    return saveTo << m_possibleTargets << m_chosenTargets;
}

// Linux XP2 RVA 0x2c5f270
::Serialization::IStream& ResolutionUnitOperationTarget::Read(::Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    m_Operation = static_cast<UnitOperationTypes>(Serialization::ReadHashToIndex(loadFrom, Definitions::GetUnitDefinitions()));
    Serialization::ReadVersioned(loadFrom, m_possibleTargets, version, 2, m_possibleTargets);
    return Serialization::ReadVersioned(loadFrom, m_chosenTargets, version, 3, m_chosenTargets);
}

} // namespace GameCore::Congress
