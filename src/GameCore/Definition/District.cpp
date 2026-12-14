#include "GameCore/Definition/District.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21127d0
int32_t District::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x21f4860
void District::SetAdvisorType(const char* advisorType) {
    if (advisorType) m_AdvisorType = advisorType;
    else m_AdvisorType.reset();
}

// Linux XP2 RVA 0x21f48d0
void District::SetCostProgressionModel(const char* costProgressionModel) {
    m_CostProgressionModel = costProgressionModel ? costProgressionModel : "";
    m_CostProgressionModelHash = costProgressionModel ? GameCore::Utilities::MakeHash(costProgressionModel) : 0;
}

// Linux XP2 RVA 0x21f4910
void District::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x21f4980
void District::SetDistrictType(const char* districtType) {
    m_DistrictType = districtType ? districtType : "";
    m_DistrictTypeHash = districtType ? GameCore::Utilities::MakeHash(districtType) : 0;
}

// Linux XP2 RVA 0x21f49c0
void District::SetMilitaryDomain(const char* militaryDomain) {
    m_MilitaryDomain = militaryDomain ? militaryDomain : "";
    m_MilitaryDomainHash = militaryDomain ? GameCore::Utilities::MakeHash(militaryDomain) : 0;
}

// Linux XP2 RVA 0x21f4a00
void District::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x21f4a20
void District::SetPlunderType(const char* plunderType) {
    m_PlunderType = plunderType ? plunderType : "";
    m_PlunderTypeHash = plunderType ? GameCore::Utilities::MakeHash(plunderType) : 0;
}

// Linux XP2 RVA 0x21f4a60
void District::SetPrereqCivic(const char* prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.reset();
}

// Linux XP2 RVA 0x21f4ad0
void District::SetPrereqTech(const char* prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.reset();
}

// Linux XP2 RVA 0x21f4b40
void District::SetTraitType(const char* traitType) {
    if (traitType) m_TraitType = traitType;
    else m_TraitType.reset();
}

// Linux XP2 RVA 0x222e470
District::District() = default;

// Linux XP2 RVA 0x222e6c0
void District::SetDatabaseRowId(int32_t rowId) {
    m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x227ad20
// Linux XP2 RVA 0x227ae70
District::~District() = default;

// Linux XP2 RVA 0x228d850
void District::SetAdjacencyYieldChanges(District_AdjacencyReferenceCollection&& values) {
    m_AdjacencyYieldChanges = std::move(values);
}

// Linux XP2 RVA 0x231ba30
void District::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x284bfb0
const char* District::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x2a81250
const char* District::GetPrereqCivic() const {
    return m_PrereqCivic ? m_PrereqCivic->c_str() : nullptr;
}

} // namespace GameCore::Definition
