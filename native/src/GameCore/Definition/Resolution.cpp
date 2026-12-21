#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Utilities/Functions.hpp"
#include <utility>
#include "GameCore/Definition/Resolution.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x226b060
Resolution::Resolution() = default;

// Linux XP2 RVA 0x227f9e0
// Linux XP2 RVA 0x227fa80
Resolution::~Resolution() = default;

// Linux XP2 RVA 0x210e420
int32 Resolution::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x226b1e0
void Resolution::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x203c6b0
uint32 Resolution::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x22fc1a0
void Resolution::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}

// Linux XP2 RVA 0x203c670
uint32 Resolution::GetTypeHash() const {
    return m_ResolutionTypeHash;
}

// Linux XP2 RVA 0x231dd20
const char * Resolution::GetTypeName() const {
    return m_ResolutionType.c_str();
}

// Linux XP2 RVA 0x2214980
void Resolution::SetAILuaTargetChooser(const char * aILuaTargetChooser) {
    if (aILuaTargetChooser) m_AILuaTargetChooser = ::String::Basic(aILuaTargetChooser);
    else m_AILuaTargetChooser.Clear();
}

// Linux XP2 RVA 0x2037af0
uint32 Resolution::GetAITargetChooserHash() const {
    return m_AITargetChooserHash;
}

// Linux XP2 RVA 0x22149e0
void Resolution::SetAITargetChooser(const char * aITargetChooser) {
    if (aITargetChooser) m_AITargetChooser = ::String::Basic(aITargetChooser);
    else m_AITargetChooser.Clear();
    m_AITargetChooserHash = aITargetChooser ? GameCore::Utilities::MakeHash(aITargetChooser) : 0;
}

// Linux XP2 RVA 0x2c4f1e0
const char * Resolution::GetEarliestEra() const {
    return m_EarliestEra.IsValid() ? m_EarliestEra.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x2c4f210
uint32 Resolution::GetEarliestEraHash() const {
    return m_EarliestEraHash;
}

// Linux XP2 RVA 0x2214a60
void Resolution::SetEarliestEra(const char * earliestEra) {
    if (earliestEra) m_EarliestEra = ::String::Basic(earliestEra);
    else m_EarliestEra.Clear();
    m_EarliestEraHash = earliestEra ? GameCore::Utilities::MakeHash(earliestEra) : 0;
}

// Linux XP2 RVA 0x280cd60
const char * Resolution::GetEffect1Description() const {
    return m_Effect1Description.IsValid() ? m_Effect1Description.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x2214ae0
void Resolution::SetEffect1Description(const char * effect1Description) {
    if (effect1Description) m_Effect1Description = ::String::Basic(effect1Description);
    else m_Effect1Description.Clear();
}

// Linux XP2 RVA 0x280cd90
const char * Resolution::GetEffect2Description() const {
    return m_Effect2Description.IsValid() ? m_Effect2Description.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x2214b40
void Resolution::SetEffect2Description(const char * effect2Description) {
    if (effect2Description) m_Effect2Description = ::String::Basic(effect2Description);
    else m_Effect2Description.Clear();
}

// Linux XP2 RVA 0x2c4f380
bool Resolution::IsInjectionOnly() const {
    return m_InjectionOnly;
}

// Linux XP2 RVA 0x226b1f0
void Resolution::SetIsInjectionOnly(bool injectionOnly) {
    m_InjectionOnly = injectionOnly;
}

// Linux XP2 RVA 0x2c4f220
const char * Resolution::GetLatestEra() const {
    return m_LatestEra.IsValid() ? m_LatestEra.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x2c4f250
uint32 Resolution::GetLatestEraHash() const {
    return m_LatestEraHash;
}

// Linux XP2 RVA 0x2214bb0
void Resolution::SetLatestEra(const char * latestEra) {
    if (latestEra) m_LatestEra = ::String::Basic(latestEra);
    else m_LatestEra.Clear();
    m_LatestEraHash = latestEra ? GameCore::Utilities::MakeHash(latestEra) : 0;
}

// Linux XP2 RVA 0x295e110
const char * Resolution::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x2214c30
void Resolution::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x2104310
const char * Resolution::GetResolutionType() const {
    return m_ResolutionType.c_str();
}

// Linux XP2 RVA 0x280cd30
uint32 Resolution::GetResolutionTypeHash() const {
    return m_ResolutionTypeHash;
}

// Linux XP2 RVA 0x2214c50
void Resolution::SetResolutionType(const char * resolutionType) {
    if (resolutionType) m_ResolutionType = resolutionType;
    else m_ResolutionType.Empty();
    m_ResolutionTypeHash = resolutionType ? GameCore::Utilities::MakeHash(resolutionType) : 0;
}

// Linux XP2 RVA 0x2038950
uint32 Resolution::GetTargetKindHash() const {
    return m_TargetKindHash;
}

// Linux XP2 RVA 0x2214c90
void Resolution::SetTargetKind(const char * targetKind) {
    if (targetKind) m_TargetKind = targetKind;
    else m_TargetKind.Empty();
    m_TargetKindHash = targetKind ? GameCore::Utilities::MakeHash(targetKind) : 0;
}

// Linux XP2 RVA 0x2c5f5f0
const char * Resolution::GetValidationLua() const {
    return m_ValidationLua.IsValid() ? m_ValidationLua.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x2214cd0
void Resolution::SetValidationLua(const char * validationLua) {
    if (validationLua) m_ValidationLua = ::String::Basic(validationLua);
    else m_ValidationLua.Clear();
}

// Linux XP2 RVA 0x231f4e0
void Resolution::SetAiChangeCollectionReference(CongressAiChangeReferenceCollection && aiChangeCollectionReference) {
    m_AiChangeCollectionReference = std::move(aiChangeCollectionReference);
}

// Linux XP2 RVA 0x242c460
const ResolutionEffectReferenceCollection & Resolution::GetEffects() const {
    return m_Effects;
}

// Linux XP2 RVA 0x231f7d0
void Resolution::SetEffects(ResolutionEffectReferenceCollection && effects) {
    m_Effects = std::move(effects);
}

// Linux XP2 RVA 0x231dcf0
void Resolution::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

} // namespace GameCore::Definition
