#include "GameCore/Definition/adjacency_yield_change.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e7550
void Adjacency_YieldChange::SetAdjacentDistrict(const char* adjacentDistrict) {
    if (adjacentDistrict) m_AdjacentDistrict = adjacentDistrict;
    else m_AdjacentDistrict.reset();
}

// Linux XP2 RVA 0x21e75b0
void Adjacency_YieldChange::SetAdjacentFeature(const char* adjacentFeature) {
    if (adjacentFeature) m_AdjacentFeature = adjacentFeature;
    else m_AdjacentFeature.reset();
}

// Linux XP2 RVA 0x21e7610
void Adjacency_YieldChange::SetAdjacentImprovement(const char* adjacentImprovement) {
    if (adjacentImprovement) m_AdjacentImprovement = adjacentImprovement;
    else m_AdjacentImprovement.reset();
}

// Linux XP2 RVA 0x21e7670
void Adjacency_YieldChange::SetAdjacentResourceClass(const char* adjacentResourceClass) {
    m_AdjacentResourceClass = adjacentResourceClass ? adjacentResourceClass : "";
}

// Linux XP2 RVA 0x21e7690
void Adjacency_YieldChange::SetAdjacentTerrain(const char* adjacentTerrain) {
    if (adjacentTerrain) m_AdjacentTerrain = adjacentTerrain;
    else m_AdjacentTerrain.reset();
}

// Linux XP2 RVA 0x21e76f0
void Adjacency_YieldChange::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x21e7710
void Adjacency_YieldChange::SetID(const char* iD) {
    m_ID = iD ? iD : "";
}

// Linux XP2 RVA 0x21e7730
void Adjacency_YieldChange::SetObsoleteCivic(const char* obsoleteCivic) {
    if (obsoleteCivic) m_ObsoleteCivic = obsoleteCivic;
    else m_ObsoleteCivic.reset();
}

// Linux XP2 RVA 0x21e7790
void Adjacency_YieldChange::SetObsoleteTech(const char* obsoleteTech) {
    if (obsoleteTech) m_ObsoleteTech = obsoleteTech;
    else m_ObsoleteTech.reset();
}

// Linux XP2 RVA 0x21e7800
void Adjacency_YieldChange::SetPrereqCivic(const char* prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.reset();
}

// Linux XP2 RVA 0x21e7870
void Adjacency_YieldChange::SetPrereqTech(const char* prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.reset();
}

// Linux XP2 RVA 0x21e78e0
void Adjacency_YieldChange::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
}

// Linux XP2 RVA 0x221f9f0
Adjacency_YieldChange::Adjacency_YieldChange() = default;

// Linux XP2 RVA 0x221fba0
void Adjacency_YieldChange::SetDatabaseRowId(int32_t rowId) {
    m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2278030
// Linux XP2 RVA 0x22780d0
Adjacency_YieldChange::~Adjacency_YieldChange() = default;

// Linux XP2 RVA 0x2281f40
int32_t Adjacency_YieldChange::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x2281f60
void Adjacency_YieldChange::SetDistrictReference(const GameCore::Definition::District * districtReference) {
    m_DistrictReference = districtReference;
}

// Linux XP2 RVA 0x231a970
void Adjacency_YieldChange::ResolveProperties(Database::IDatabaseQuery1*) {}

// Linux XP2 RVA 0x2a41420
const char* Adjacency_YieldChange::GetDescription() const {
    return m_Description.c_str();
}

} // namespace GameCore::Definition
