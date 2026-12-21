#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x21b6f80
uint32 GameCore::Definition::DiplomaticVisibilitySource::GetTypeHash() const {
    return m_VisibilitySourceTypeHash;
}

// Linux XP2 RVA 0x21b6fa0
uint32 GameCore::Definition::DiplomaticVisibilitySource::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x222dc90
void GameCore::Definition::DiplomaticVisibilitySource::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x222dca0
void GameCore::Definition::DiplomaticVisibilitySource::SetIsAlly(bool ally) {
    this->m_Ally = ally;
}

// Linux XP2 RVA 0x222dcb0
void GameCore::Definition::DiplomaticVisibilitySource::SetIsDelegate(bool delegate) {
    this->m_Delegate = delegate;
}

// Linux XP2 RVA 0x222dcc0
void GameCore::Definition::DiplomaticVisibilitySource::SetIsFromCitizen(bool fromCitizen) {
    this->m_FromCitizen = fromCitizen;
}

// Linux XP2 RVA 0x222dcd0
void GameCore::Definition::DiplomaticVisibilitySource::SetLevelRequired(int32 levelRequired) {
    this->m_LevelRequired = levelRequired;
}

// Linux XP2 RVA 0x222dce0
void GameCore::Definition::DiplomaticVisibilitySource::SetIsSpy(bool spy) {
    this->m_Spy = spy;
}

// Linux XP2 RVA 0x222dcf0
void GameCore::Definition::DiplomaticVisibilitySource::SetIsTrader(bool trader) {
    this->m_Trader = trader;
}

// Linux XP2 RVA 0x228cc70
int32 GameCore::Definition::DiplomaticVisibilitySource::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22c1310
void GameCore::Definition::DiplomaticVisibilitySource::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x29b34a0
bool GameCore::Definition::DiplomaticVisibilitySource::IsSpy() const {
    return m_Spy;
}

// Linux XP2 RVA 0x29b36d0
bool GameCore::Definition::DiplomaticVisibilitySource::IsFromCitizen() const {
    return m_FromCitizen;
}

// Linux XP2 RVA 0x2ab7680
bool GameCore::Definition::DiplomaticVisibilitySource::IsTrader() const {
    return m_Trader;
}

// Linux XP2 RVA 0x2ab7690
bool GameCore::Definition::DiplomaticVisibilitySource::IsDelegate() const {
    return m_Delegate;
}

// Linux XP2 RVA 0x2ab76a0
bool GameCore::Definition::DiplomaticVisibilitySource::IsAlly() const {
    return m_Ally;
}

// Linux XP2 RVA 0x2ab76b0
int32 GameCore::Definition::DiplomaticVisibilitySource::GetLevelRequired() const {
    return m_LevelRequired;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f3fc0
void DiplomaticVisibilitySource::SetActionDescription(const char * actionDescription) {
    if (actionDescription) {
        m_ActionDescription = actionDescription;
    } else {
        m_ActionDescription.Empty();
    }
}

// Linux XP2 RVA 0x21f3fe0
void DiplomaticVisibilitySource::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}

// Linux XP2 RVA 0x21f4000
void DiplomaticVisibilitySource::SetGossipString(const char * gossipString) {
    if (gossipString) {
        m_GossipString = gossipString;
    } else {
        m_GossipString.Empty();
    }
}

// Linux XP2 RVA 0x21f4020
void DiplomaticVisibilitySource::SetGreatPersonIndividualType(const char * greatPersonIndividualType) {
    if (greatPersonIndividualType) m_GreatPersonIndividualType = greatPersonIndividualType;
    else m_GreatPersonIndividualType.Clear();
}

// Linux XP2 RVA 0x21f4080
void DiplomaticVisibilitySource::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x21f40e0
void DiplomaticVisibilitySource::SetTraitType(const char * traitType) {
    if (traitType) m_TraitType = traitType;
    else m_TraitType.Clear();
}

// Linux XP2 RVA 0x21f4140
void DiplomaticVisibilitySource::SetVisibilitySourceType(const char * visibilitySourceType) {
    if (visibilitySourceType) {
        m_VisibilitySourceType = visibilitySourceType;
        m_VisibilitySourceTypeHash = GameCore::Utilities::MakeHash(visibilitySourceType);
    } else {
        m_VisibilitySourceType.Empty();
        m_VisibilitySourceTypeHash = 0;
    }
}

// Linux XP2 RVA 0x228ccf0
void DiplomaticVisibilitySource::SetGreatPersonIndividualReference(const GameCore::Definition::GreatPersonIndividual * greatPersonIndividualReference) { m_GreatPersonIndividualReference = greatPersonIndividualReference; }

// Linux XP2 RVA 0x228cd20
void DiplomaticVisibilitySource::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) { m_PrereqTechReference = prereqTechReference; }

// Linux XP2 RVA 0x228cd50
void DiplomaticVisibilitySource::SetTraitReference(const GameCore::Definition::Trait * traitReference) { m_TraitReference = traitReference; }

// Linux XP2 RVA 0x231b970
void DiplomaticVisibilitySource::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b9a0
const char * DiplomaticVisibilitySource::GetTypeName() const { return m_VisibilitySourceType.c_str(); }

// Linux XP2 RVA 0x29b34b0
const GameCore::Definition::Technology * DiplomaticVisibilitySource::GetPrereqTechReference() const { return m_PrereqTechReference; }

// Linux XP2 RVA 0x29b34c0
const GameCore::Definition::Trait * DiplomaticVisibilitySource::GetTraitReference() const { return m_TraitReference; }

// Linux XP2 RVA 0x29b36c0
const char * DiplomaticVisibilitySource::GetGossipString() const {
    return m_GossipString.c_str();
}

// Linux XP2 RVA 0x2ab76c0
const GameCore::Definition::GreatPersonIndividual * DiplomaticVisibilitySource::GetGreatPersonIndividualReference() const { return m_GreatPersonIndividualReference; }

// Linux XP2 RVA 0x222db90
DiplomaticVisibilitySource::DiplomaticVisibilitySource() = default;

// Linux XP2 RVA 0x227aae0
// Linux XP2 RVA 0x227ab40
DiplomaticVisibilitySource::~DiplomaticVisibilitySource() = default;

} // namespace GameCore::Definition
