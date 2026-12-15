#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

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
    m_VisibilitySourceTypeHash = visibilitySourceType ? GameCore::Utilities::MakeHash(visibilitySourceType) : 0;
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


namespace GameCore::Definition {

    // Linux XP2 RVA 0x228cc70
    [[nodiscard]] std::int32_t DiplomaticVisibilitySource::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x222dc90
    void DiplomaticVisibilitySource::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22c1310
    void DiplomaticVisibilitySource::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x222dca0
    void DiplomaticVisibilitySource::SetIsAlly(bool ally) { m_Ally = ally; }

    // Linux XP2 RVA 0x222dcb0
    void DiplomaticVisibilitySource::SetIsDelegate(bool delegate) { m_Delegate = delegate; }

    // Linux XP2 RVA 0x29b36d0
    [[nodiscard]] bool DiplomaticVisibilitySource::IsFromCitizen() const { return m_FromCitizen; }

    // Linux XP2 RVA 0x222dcc0
    void DiplomaticVisibilitySource::SetIsFromCitizen(bool fromCitizen) { m_FromCitizen = fromCitizen; }

    // Linux XP2 RVA 0x222dcd0
    void DiplomaticVisibilitySource::SetLevelRequired(std::int32_t levelRequired) { m_LevelRequired = levelRequired; }

    // Linux XP2 RVA 0x222dce0
    void DiplomaticVisibilitySource::SetIsSpy(bool spy) { m_Spy = spy; }

    // Linux XP2 RVA 0x222dcf0
    void DiplomaticVisibilitySource::SetIsTrader(bool trader) { m_Trader = trader; }

    // Linux XP2 RVA 0x228ccf0
    void DiplomaticVisibilitySource::SetGreatPersonIndividualReference(const GreatPersonIndividual* greatPersonIndividualReference) { m_GreatPersonIndividualReference = greatPersonIndividualReference; }

    // Linux XP2 RVA 0x228cd20
    void DiplomaticVisibilitySource::SetPrereqTechReference(const Technology* prereqTechReference) { m_PrereqTechReference = prereqTechReference; }

    // Linux XP2 RVA 0x228cd50
    void DiplomaticVisibilitySource::SetTraitReference(const Trait* traitReference) { m_TraitReference = traitReference; }

    // Linux XP2 RVA 0x2ab76c0
    [[nodiscard]] const GreatPersonIndividual* DiplomaticVisibilitySource::GetGreatPersonIndividualReference() const { return m_GreatPersonIndividualReference; }

    // Linux XP2 RVA 0x29b34b0
    [[nodiscard]] const Technology* DiplomaticVisibilitySource::GetPrereqTechReference() const { return m_PrereqTechReference; }

    // Linux XP2 RVA 0x29b34c0
    [[nodiscard]] const Trait* DiplomaticVisibilitySource::GetTraitReference() const { return m_TraitReference; }

    // Linux XP2 RVA 0x231b9a0
    [[nodiscard]] const char* DiplomaticVisibilitySource::GetTypeName() const { return m_VisibilitySourceType.c_str(); }

    // Linux XP2 RVA 0x2ab76a0
    [[nodiscard]] bool DiplomaticVisibilitySource::IsAlly() const { return m_Ally; }

    // Linux XP2 RVA 0x2ab7690
    [[nodiscard]] bool DiplomaticVisibilitySource::IsDelegate() const { return m_Delegate; }

    // Linux XP2 RVA 0x29b34a0
    [[nodiscard]] bool DiplomaticVisibilitySource::IsSpy() const { return m_Spy; }

    // Linux XP2 RVA 0x2ab7680
    [[nodiscard]] bool DiplomaticVisibilitySource::IsTrader() const { return m_Trader; }

    // Linux XP2 RVA 0x21b6fa0
    [[nodiscard]] std::uint32_t DiplomaticVisibilitySource::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x2ab76b0
    [[nodiscard]] std::int32_t DiplomaticVisibilitySource::GetLevelRequired() const { return m_LevelRequired; }

    // Linux XP2 RVA 0x21b6f80
    [[nodiscard]] std::uint32_t DiplomaticVisibilitySource::GetTypeHash() const { return m_VisibilitySourceTypeHash; }

}
