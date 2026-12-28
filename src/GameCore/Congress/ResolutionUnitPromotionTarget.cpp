#include "GameCore/Congress/ResolutionUnitPromotionTarget.hpp"
#include "GameCore/Congress/TargetStreams.inl"
#include "GameCore/Player/Manager.hpp"
#include "Types/StaticArray.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "au/GameCore/Congress/ResolutionUnitPromotionTarget.cpp.h"

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c598c0
const char * ResolutionUnitPromotionTarget::GetResolutionTypeString() const { return "UnitPromotionClass"; }

// Linux XP2 RVA 0x2c598d0
::String::Basic ResolutionUnitPromotionTarget::GetTargetTypeString() const {
    const auto* row = Definitions::GetUnitPromotionClassDefinitions().Find(static_cast<uint>(m_promotionClass));
    if (row) return String::Basic(row->GetPromotionClassType());
    return String::Basic();
}

// Linux XP2 RVA 0x2c59920
::String::Basic ResolutionUnitPromotionTarget::GetTargetStringForUI() const {
    const auto* row = Definitions::GetUnitPromotionClassDefinitions().Find(static_cast<uint>(m_promotionClass));
    if (row) return String::Basic(row->GetName());
    return String::Basic();
}

// Linux XP2 RVA 0x2c59970
void ResolutionUnitPromotionTarget::FindResolutionOptions() {
    const auto& players = Player::Manager::GetInstance().GetAliveMajorIDs();
    const auto& options = Definitions::GetUnitPromotionClassDefinitions();
    auto player = players.begin();
    const auto playersEnd = players.end();
    for (; player != playersEnd; ++player) {
        m_possibleTargets[static_cast<size_t>(*player)].clear();
        for (const auto& option : options)
            m_possibleTargets[static_cast<size_t>(*player)].push_back(static_cast<UnitPromotionClassTypes>(option->GetCollectionIndex()));
        m_chosenTargets[static_cast<size_t>(*player)] = static_cast<UnitPromotionClassTypes>(-1);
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

// Linux XP2 RVA 0x2c59c00
void ResolutionUnitPromotionTarget::SetFinalTarget(uint eCollectionIndex) {
    m_promotionClass = static_cast<UnitPromotionClassTypes>(eCollectionIndex);
}

// Linux XP2 RVA 0x2c59c10
void ResolutionUnitPromotionTarget::SetPlayerChoiceToDefault(PlayerTypes ePlayer) {
    m_chosenTargets[static_cast<size_t>(ePlayer)] = m_possibleTargets[static_cast<size_t>(ePlayer)][0];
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
    m_possibleTargets[static_cast<size_t>(player)].clear();
    for (auto hash : hashes) {
        if (const auto* row = definitions.Find(hash))
            m_possibleTargets[static_cast<size_t>(player)].push_back(static_cast<UnitPromotionClassTypes>(row->GetCollectionIndex()));
    }
}

// Linux XP2 RVA 0x2c59db0
void ResolutionUnitPromotionTarget::GetChosenTargetNames(::Types::StaticArray<String::Basic, 64>& output) const {
    const auto& definitions = Definitions::GetUnitPromotionClassDefinitions();
    for (uint i = 0; i < m_chosenTargets.size(); ++i) {
        if (static_cast<uint>(m_chosenTargets[i]) == UINT32_MAX) output[i].Empty();
        else if (const auto* row = definitions.At(static_cast<uint>(m_chosenTargets[i]))) output[i] = row->GetName();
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
    saveTo << m_possibleTargets;
    saveTo << m_chosenTargets;
    return saveTo;
}

// Linux XP2 RVA 0x2c59f30
::Serialization::IStream& ResolutionUnitPromotionTarget::Read(::Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    m_promotionClass = static_cast<UnitPromotionClassTypes>(Serialization::ReadHashToIndex(loadFrom, Definitions::GetUnitPromotionClassDefinitions()));
    Serialization::ReadVersioned(loadFrom, m_possibleTargets, version, 2, m_possibleTargets);
    Serialization::ReadVersioned(loadFrom, m_chosenTargets, version, 3, m_chosenTargets);
    return loadFrom;
}

} // namespace GameCore::Congress
