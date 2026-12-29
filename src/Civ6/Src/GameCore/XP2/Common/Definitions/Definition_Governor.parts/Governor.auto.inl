#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.parts/Governor.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Governor.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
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
