#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Utilities/Functions.hpp"
#include <utility>
#include "GameCore/Definition/Governor.hpp"
#include "Database/IDatabaseQuery1.hpp"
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
#include "GameEffects/Objects/Governor.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "RecycledIDContainer.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2118eb0
const GameCore::Definition::SecretSocietyReferenceCollection & Governor::GetSecretSocietyCollection() const {
    return m_SecretSocietyCollection;
}

// Linux XP2 RVA 0x231c4a0
void Governor::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x2236850
Governor::Governor() = default;

// Linux XP2 RVA 0x227c760
// Linux XP2 RVA 0x227c7d0
Governor::~Governor() = default;

// Linux XP2 RVA 0x2294f30
int32 Governor::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x2236960
void Governor::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x20e9f30
uint32 Governor::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x22d4070
void Governor::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}

// Linux XP2 RVA 0x20e9870
uint32 Governor::GetTypeHash() const {
    return m_GovernorTypeHash;
}

// Linux XP2 RVA 0x231c4d0
const char * Governor::GetTypeName() const {
    return m_GovernorType.c_str();
}

// Linux XP2 RVA 0x2118f20
bool Governor::IsAssignCityState() const {
    return m_AssignCityState;
}

// Linux XP2 RVA 0x2236970
void Governor::SetIsAssignCityState(bool assignCityState) {
    m_AssignCityState = assignCityState;
}

// Linux XP2 RVA 0x21fb3e0
void Governor::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Empty();
}

// Linux XP2 RVA 0x2104340
const char * Governor::GetGovernorType() const {
    return m_GovernorType.c_str();
}

// Linux XP2 RVA 0x21d5c80
uint32 Governor::GetGovernorTypeHash() const {
    return m_GovernorTypeHash;
}

// Linux XP2 RVA 0x21fb400
void Governor::SetGovernorType(const char * governorType) {
    if (governorType) m_GovernorType = governorType;
    else m_GovernorType.Empty();
    m_GovernorTypeHash = governorType ? GameCore::Utilities::MakeHash(governorType) : 0;
}

// Linux XP2 RVA 0x21d5ca0
int32 Governor::GetIdentityPressure() const {
    return m_IdentityPressure;
}

// Linux XP2 RVA 0x2236980
void Governor::SetIdentityPressure(int32 identityPressure) {
    m_IdentityPressure = identityPressure;
}

// Linux XP2 RVA 0x21fb440
void Governor::SetImage(const char * image) {
    if (image) m_Image = image;
    else m_Image.Empty();
}

// Linux XP2 RVA 0x295d3d0
const char * Governor::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x21fb460
void Governor::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x29e1300
const char * Governor::GetShortTitle() const {
    return m_ShortTitle.c_str();
}

// Linux XP2 RVA 0x21fb480
void Governor::SetShortTitle(const char * shortTitle) {
    if (shortTitle) m_ShortTitle = shortTitle;
    else m_ShortTitle.Empty();
}

// Linux XP2 RVA 0x2b0d540
const char * Governor::GetTitle() const {
    return m_Title.c_str();
}

// Linux XP2 RVA 0x21fb4a0
void Governor::SetTitle(const char * title) {
    if (title) m_Title = title;
    else m_Title.Empty();
}

// Linux XP2 RVA 0x2b0d5d0
const char * Governor::GetTraitType() const {
    return m_TraitType.IsValid() ? m_TraitType.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x2b0d600
uint32 Governor::GetTraitTypeHash() const {
    return m_TraitTypeHash;
}

// Linux XP2 RVA 0x21fb4c0
void Governor::SetTraitType(const char * traitType) {
    if (traitType) m_TraitType = ::String::Basic(traitType);
    else m_TraitType.Clear();
    m_TraitTypeHash = traitType ? GameCore::Utilities::MakeHash(traitType) : 0;
}

// Linux XP2 RVA 0x27d8130
int32 Governor::GetTransitionStrength() const {
    return m_TransitionStrength;
}

// Linux XP2 RVA 0x2236990
void Governor::SetTransitionStrength(int32 transitionStrength) {
    m_TransitionStrength = transitionStrength;
}

// Linux XP2 RVA 0x21192f0
const GovernorPromotionReferenceCollection & Governor::GetPromotionCollection() const {
    return m_PromotionCollection;
}

// Linux XP2 RVA 0x2295210
void Governor::SetPromotionCollection(GovernorPromotionReferenceCollection && promotionCollection) {
    m_PromotionCollection = std::move(promotionCollection);
}

// Linux XP2 RVA 0x2295590
void Governor::SetSecretSocietyCollection(SecretSocietyReferenceCollection && secretSocietyCollection) {
    m_SecretSocietyCollection = std::move(secretSocietyCollection);
}

} // namespace GameCore::Definition
