#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.parts/DiplomaticVisibilitySource.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::DiplomaticVisibilitySource::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::DiplomaticVisibilitySource::SetIsAlly(bool ally) {
    this->m_Ally = ally;
}
inline void GameCore::Definition::DiplomaticVisibilitySource::SetIsDelegate(bool delegate) {
    this->m_Delegate = delegate;
}
inline void GameCore::Definition::DiplomaticVisibilitySource::SetIsFromCitizen(bool fromCitizen) {
    this->m_FromCitizen = fromCitizen;
}
inline void GameCore::Definition::DiplomaticVisibilitySource::SetLevelRequired(int32 levelRequired) {
    this->m_LevelRequired = levelRequired;
}
inline void GameCore::Definition::DiplomaticVisibilitySource::SetIsSpy(bool spy) {
    this->m_Spy = spy;
}
inline void GameCore::Definition::DiplomaticVisibilitySource::SetIsTrader(bool trader) {
    this->m_Trader = trader;
}
inline int32 GameCore::Definition::DiplomaticVisibilitySource::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::DiplomaticVisibilitySource::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline bool GameCore::Definition::DiplomaticVisibilitySource::IsSpy() const {
    return m_Spy;
}
inline bool GameCore::Definition::DiplomaticVisibilitySource::IsFromCitizen() const {
    return m_FromCitizen;
}
inline bool GameCore::Definition::DiplomaticVisibilitySource::IsTrader() const {
    return m_Trader;
}
inline bool GameCore::Definition::DiplomaticVisibilitySource::IsDelegate() const {
    return m_Delegate;
}
inline bool GameCore::Definition::DiplomaticVisibilitySource::IsAlly() const {
    return m_Ally;
}
inline int32 GameCore::Definition::DiplomaticVisibilitySource::GetLevelRequired() const {
    return m_LevelRequired;
}
namespace GameCore::Definition {
inline void DiplomaticVisibilitySource::SetActionDescription(const char * actionDescription) {
    if (actionDescription) {
        m_ActionDescription = actionDescription;
    } else {
        m_ActionDescription.Empty();
    }
}
}
namespace GameCore::Definition {
inline void DiplomaticVisibilitySource::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}
}
namespace GameCore::Definition {
inline void DiplomaticVisibilitySource::SetGossipString(const char * gossipString) {
    if (gossipString) {
        m_GossipString = gossipString;
    } else {
        m_GossipString.Empty();
    }
}
}
namespace GameCore::Definition {
inline void DiplomaticVisibilitySource::SetVisibilitySourceType(const char * visibilitySourceType) {
    if (visibilitySourceType) {
        m_VisibilitySourceType = visibilitySourceType;
        m_VisibilitySourceTypeHash = GameCore::Utilities::MakeHash(visibilitySourceType);
    } else {
        m_VisibilitySourceType.Empty();
        m_VisibilitySourceTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void DiplomaticVisibilitySource::SetGreatPersonIndividualReference(const GameCore::Definition::GreatPersonIndividual * greatPersonIndividualReference) { m_GreatPersonIndividualReference = greatPersonIndividualReference; }
}
namespace GameCore::Definition {
inline void DiplomaticVisibilitySource::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) { m_PrereqTechReference = prereqTechReference; }
}
namespace GameCore::Definition {
inline void DiplomaticVisibilitySource::SetTraitReference(const GameCore::Definition::Trait * traitReference) { m_TraitReference = traitReference; }
}
namespace GameCore::Definition {
inline void DiplomaticVisibilitySource::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Technology * DiplomaticVisibilitySource::GetPrereqTechReference() const { return m_PrereqTechReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Trait * DiplomaticVisibilitySource::GetTraitReference() const { return m_TraitReference; }
}
namespace GameCore::Definition {
inline const char * DiplomaticVisibilitySource::GetGossipString() const {
    return m_GossipString.c_str();
}
}
namespace GameCore::Definition {
inline const GameCore::Definition::GreatPersonIndividual * DiplomaticVisibilitySource::GetGreatPersonIndividualReference() const { return m_GreatPersonIndividualReference; }
}
namespace GameCore::Definition {
}
