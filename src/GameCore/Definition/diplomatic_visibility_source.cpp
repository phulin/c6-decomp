#include "GameCore/Definition/diplomatic_visibility_source.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f3fc0
void DiplomaticVisibilitySource::SetActionDescription(const char* actionDescription) {
    m_ActionDescription = actionDescription ? actionDescription : "";
}

// Linux XP2 RVA 0x21f3fe0
void DiplomaticVisibilitySource::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x21f4000
void DiplomaticVisibilitySource::SetGossipString(const char* gossipString) {
    m_GossipString = gossipString ? gossipString : "";
}

// Linux XP2 RVA 0x21f4020
void DiplomaticVisibilitySource::SetGreatPersonIndividualType(const char* greatPersonIndividualType) {
    if (greatPersonIndividualType) m_GreatPersonIndividualType = greatPersonIndividualType;
    else m_GreatPersonIndividualType.reset();
}

// Linux XP2 RVA 0x21f4080
void DiplomaticVisibilitySource::SetPrereqTech(const char* prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.reset();
}

// Linux XP2 RVA 0x21f40e0
void DiplomaticVisibilitySource::SetTraitType(const char* traitType) {
    if (traitType) m_TraitType = traitType;
    else m_TraitType.reset();
}

// Linux XP2 RVA 0x21f4140
void DiplomaticVisibilitySource::SetVisibilitySourceType(const char* visibilitySourceType) {
    m_VisibilitySourceType = visibilitySourceType ? visibilitySourceType : "";
    m_VisibilitySourceTypeHash = visibilitySourceType ? c6::initialization::MakeHash(visibilitySourceType) : 0;
}

// Linux XP2 RVA 0x222db90
DiplomaticVisibilitySource::DiplomaticVisibilitySource() = default;

// Linux XP2 RVA 0x227aae0
// Linux XP2 RVA 0x227ab40
DiplomaticVisibilitySource::~DiplomaticVisibilitySource() = default;

// Linux XP2 RVA 0x231b970
void DiplomaticVisibilitySource::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x29b36c0
const char* DiplomaticVisibilitySource::GetGossipString() const {
    return m_GossipString.c_str();
}

} // namespace GameCore::Definition
