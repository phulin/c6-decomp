#include "String/BasicT.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Definition/Improvement_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Operations/BuildImprovement.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231cbb0
void Improvement_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231cbe0
const char * Improvement_XP2::GetTypeName() const {
    return m_ImprovementType.c_str();
}

// Linux XP2 RVA 0x223d5a0
Improvement_XP2::Improvement_XP2() = default;

// Linux XP2 RVA 0x227d9d0
// Linux XP2 RVA 0x227da00
Improvement_XP2::~Improvement_XP2() = default;

// Linux XP2 RVA 0x223d5e0
void Improvement_XP2::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22e0c10
void Improvement_XP2::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22e1140
uint32 Improvement_XP2::GetTypeHash() const {
    return m_ImprovementTypeHash;
}

// Linux XP2 RVA 0x2dc5190
bool Improvement_XP2::IsAllowImpassableMovement() const {
    return m_AllowImpassableMovement;
}

// Linux XP2 RVA 0x223d5f0
void Improvement_XP2::SetIsAllowImpassableMovement(bool allowImpassableMovement) {
    m_AllowImpassableMovement = allowImpassableMovement;
}

// Linux XP2 RVA 0x2a3e000
bool Improvement_XP2::IsBuildOnAdjacentPlot() const {
    return m_BuildOnAdjacentPlot;
}

// Linux XP2 RVA 0x223d600
void Improvement_XP2::SetIsBuildOnAdjacentPlot(bool buildOnAdjacentPlot) {
    m_BuildOnAdjacentPlot = buildOnAdjacentPlot;
}

// Linux XP2 RVA 0x2a13850
bool Improvement_XP2::IsDisasterResistant() const {
    return m_DisasterResistant;
}

// Linux XP2 RVA 0x223d610
void Improvement_XP2::SetIsDisasterResistant(bool disasterResistant) {
    m_DisasterResistant = disasterResistant;
}

// Linux XP2 RVA 0x288c650
uint32 Improvement_XP2::GetImprovementTypeHash() const {
    return m_ImprovementTypeHash;
}

// Linux XP2 RVA 0x2200f00
void Improvement_XP2::SetImprovementType(const char * improvementType) {
    if (improvementType) m_ImprovementType = improvementType;
    else m_ImprovementType.Empty();
    m_ImprovementTypeHash = improvementType ? GameCore::Utilities::MakeHash(improvementType) : 0;
}

// Linux XP2 RVA 0x288c640
bool Improvement_XP2::IsPreventsDrought() const {
    return m_PreventsDrought;
}

// Linux XP2 RVA 0x223d620
void Improvement_XP2::SetIsPreventsDrought(bool preventsDrought) {
    m_PreventsDrought = preventsDrought;
}

} // namespace GameCore::Definition
