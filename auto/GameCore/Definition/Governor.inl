#pragma once
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Definition/Governor.inl"
#include "GameEffects/Objects/Governor.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "RecycledIDContainer.hpp"
namespace GameCore::Definition {
inline const GameCore::Definition::SecretSocietyReferenceCollection & Governor::GetSecretSocietyCollection() const {
    return m_SecretSocietyCollection;
}
}
namespace GameCore::Definition {
inline void Governor::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline int32 Governor::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
}
namespace GameCore::Definition {
inline void Governor::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}
}
namespace GameCore::Definition {
inline void Governor::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}
}
namespace GameCore::Definition {
inline uint32 Governor::GetTypeHash() const {
    return m_GovernorTypeHash;
}
}
namespace GameCore::Definition {
inline const char * Governor::GetTypeName() const {
    return m_GovernorType.c_str();
}
}
namespace GameCore::Definition {
inline bool Governor::IsAssignCityState() const {
    return m_AssignCityState;
}
}
namespace GameCore::Definition {
inline void Governor::SetIsAssignCityState(bool assignCityState) {
    m_AssignCityState = assignCityState;
}
}
namespace GameCore::Definition {
inline void Governor::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Empty();
}
}
namespace GameCore::Definition {
inline const char * Governor::GetGovernorType() const {
    return m_GovernorType.c_str();
}
}
namespace GameCore::Definition {
inline uint32 Governor::GetGovernorTypeHash() const {
    return m_GovernorTypeHash;
}
}
namespace GameCore::Definition {
inline void Governor::SetGovernorType(const char * governorType) {
    if (governorType) {
        m_GovernorType = governorType;
        m_GovernorTypeHash = GameCore::Utilities::MakeHash(governorType);
    } else {
        m_GovernorType.Empty();
        m_GovernorTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline int32 Governor::GetIdentityPressure() const {
    return m_IdentityPressure;
}
}
namespace GameCore::Definition {
inline void Governor::SetIdentityPressure(int32 identityPressure) {
    m_IdentityPressure = identityPressure;
}
}
namespace GameCore::Definition {
inline void Governor::SetImage(const char * image) {
    if (image) m_Image = image;
    else m_Image.Empty();
}
}
namespace GameCore::Definition {
inline const char * Governor::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
inline void Governor::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}
}
namespace GameCore::Definition {
inline const char * Governor::GetShortTitle() const {
    return m_ShortTitle.c_str();
}
}
namespace GameCore::Definition {
inline void Governor::SetShortTitle(const char * shortTitle) {
    if (shortTitle) m_ShortTitle = shortTitle;
    else m_ShortTitle.Empty();
}
}
namespace GameCore::Definition {
inline const char * Governor::GetTitle() const {
    return m_Title.c_str();
}
}
namespace GameCore::Definition {
inline void Governor::SetTitle(const char * title) {
    if (title) m_Title = title;
    else m_Title.Empty();
}
}
namespace GameCore::Definition {
inline const char * Governor::GetTraitType() const {
    return m_TraitType.IsValid() ? m_TraitType.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline uint32 Governor::GetTraitTypeHash() const {
    return m_TraitTypeHash;
}
}
namespace GameCore::Definition {
inline int32 Governor::GetTransitionStrength() const {
    return m_TransitionStrength;
}
}
namespace GameCore::Definition {
inline void Governor::SetTransitionStrength(int32 transitionStrength) {
    m_TransitionStrength = transitionStrength;
}
}
namespace GameCore::Definition {
inline void Governor::SetPromotionCollection(GovernorPromotionReferenceCollection && promotionCollection) {
    m_PromotionCollection = std::move(promotionCollection);
}
}
namespace GameCore::Definition {
inline void Governor::SetSecretSocietyCollection(SecretSocietyReferenceCollection && secretSocietyCollection) {
    m_SecretSocietyCollection = std::move(secretSocietyCollection);
}
}
