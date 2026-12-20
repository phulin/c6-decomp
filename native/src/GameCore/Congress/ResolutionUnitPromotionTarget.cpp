#include "GameCore/Congress/ResolutionUnitPromotionTarget.hpp"
#include "GameCore/Congress/TargetStreams.inl"
#include "GameCore/Player/Manager.hpp"
#include "Types/StaticArray.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c598c0
const char * ResolutionUnitPromotionTarget::GetResolutionTypeString() const { return "UnitPromotionClass"; }

// Linux XP2 RVA 0x2c598d0
::String::Basic ResolutionUnitPromotionTarget::GetTargetTypeString() const {
    const auto* row = Definitions::GetUnitPromotionClassDefinitions().Find(static_cast<uint>(m_promotionClass));
    return row ? String::Basic(row->GetPromotionClassType()) : String::Basic();
}

// Linux XP2 RVA 0x2c59920
::String::Basic ResolutionUnitPromotionTarget::GetTargetStringForUI() const {
    const auto* row = Definitions::GetUnitPromotionClassDefinitions().Find(static_cast<uint>(m_promotionClass));
    return row ? String::Basic(row->GetName()) : String::Basic();
}

// Linux XP2 RVA 0x2c59970
void ResolutionUnitPromotionTarget::FindResolutionOptions() {
    const auto& players = Player::Manager::GetInstance().GetAliveMajorIDs();
    const auto& options = Definitions::GetUnitPromotionClassDefinitions();
    for (auto player : players) {
        const auto index = static_cast<size_t>(player);
        m_possibleTargets[index].clear();
        for (const auto& option : options)
            m_possibleTargets[index].push_back(static_cast<UnitPromotionClassTypes>(option->GetCollectionIndex()));
        m_chosenTargets[index] = static_cast<UnitPromotionClassTypes>(-1);
    }
}

// Linux XP2 RVA 0x2c59a80
void ResolutionUnitPromotionTarget::GetPossibleResolutionTargetStrings(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetUnitPromotionClassDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetPromotionClassType()));
    }
}

// Linux XP2 RVA 0x2c59b40
void ResolutionUnitPromotionTarget::GetPossibleResolutionTargetStringsForUI(PlayerTypes player, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    output.clear();
    const auto& definitions = Definitions::GetUnitPromotionClassDefinitions();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            output.push_back(String::Basic(row->GetName()));
    }
}

// Linux XP2 RVA 0x2c61520
void ResolutionUnitPromotionTarget::SubmitTarget(PlayerTypes player, const UnitPromotionClassTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}

// Linux XP2 RVA 0x2c61540
const ::Types::Vector<UnitPromotionClassTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionUnitPromotionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, UnitPromotionClassTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

// Linux XP2 RVA 0x2c59c00
void ResolutionUnitPromotionTarget::SetFinalTarget(uint eCollectionIndex) {
    m_promotionClass = static_cast<UnitPromotionClassTypes>(eCollectionIndex);
}

// Linux XP2 RVA 0x2c59c10
void ResolutionUnitPromotionTarget::SetPlayerChoiceToDefault(PlayerTypes ePlayer) {
    const auto index = static_cast<size_t>(ePlayer);
    m_chosenTargets[index] = m_possibleTargets[index][0];
}

// Linux XP2 RVA 0x2c59c50
void ResolutionUnitPromotionTarget::GetPossibleResolutionTargetHashesFor(PlayerTypes player, ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetUnitPromotionClassDefinitions();
    hashes.clear();
    for (auto value : m_possibleTargets[static_cast<size_t>(player)]) {
        if (const auto* row = definitions.At(static_cast<uint>(value)))
            hashes.push_back(row->GetPromotionClassTypeHash());
    }
}

// Linux XP2 RVA 0x2c59cf0
void ResolutionUnitPromotionTarget::SetPossibleResolutionTargetsByHashFor(PlayerTypes player, const ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>>& hashes) {
    const auto& definitions = Definitions::GetUnitPromotionClassDefinitions();
    auto& options = m_possibleTargets[static_cast<size_t>(player)];
    options.clear();
    for (auto hash : hashes) {
        if (const auto* row = definitions.Find(hash))
            options.push_back(static_cast<UnitPromotionClassTypes>(row->GetCollectionIndex()));
    }
}

// Linux XP2 RVA 0x2c59db0
void ResolutionUnitPromotionTarget::GetChosenTargetNames(::Types::StaticArray<String::Basic, 64>& output) const {
    const auto& definitions = Definitions::GetUnitPromotionClassDefinitions();
    for (uint i = 0; i < m_chosenTargets.size(); ++i) {
        const auto value = m_chosenTargets[i];
        const auto* row = static_cast<uint>(value) == UINT32_MAX ? nullptr
            : definitions.At(static_cast<uint>(value));
        if (row) output[i] = row->GetName();
        else output[i].Empty();
    }
}

// Linux XP2 RVA 0x2c59e60
int ResolutionUnitPromotionTarget::GetChosenTargetIndices(::Types::StaticArray<uint, 64>& hashes) const {
    for (uint i = 0; i < m_chosenTargets.size(); ++i)
        hashes[i] = static_cast<uint>(m_chosenTargets[i]);
    return Definitions::GetUnitPromotionClassDefinitions().GetCount();
}

// Linux XP2 RVA 0x2c61550
uint ResolutionUnitPromotionTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_promotionClass);
}

// Linux XP2 RVA 0x2c59ed0
::Serialization::OStream& ResolutionUnitPromotionTarget::Write(::Serialization::OStream& saveTo) const {
    saveTo << 3;
    Serialization::WriteIndexToHash(saveTo, static_cast<uint>(m_promotionClass), Definitions::GetUnitPromotionClassDefinitions());
    return saveTo << m_possibleTargets << m_chosenTargets;
}

// Linux XP2 RVA 0x2c59f30
::Serialization::IStream& ResolutionUnitPromotionTarget::Read(::Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    m_promotionClass = static_cast<UnitPromotionClassTypes>(Serialization::ReadHashToIndex(loadFrom, Definitions::GetUnitPromotionClassDefinitions()));
    Serialization::ReadVersioned(loadFrom, m_possibleTargets, version, 2, m_possibleTargets);
    return Serialization::ReadVersioned(loadFrom, m_chosenTargets, version, 3, m_chosenTargets);
}

} // namespace GameCore::Congress
