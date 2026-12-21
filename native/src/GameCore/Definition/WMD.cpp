#include "String/BasicT.inl"
#include "GameCore/Definition/WMD.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x20df540
int32 GameCore::Definition::WMD::GetBlastRadius() const {
    return m_BlastRadius;
}

// Linux XP2 RVA 0x20e3280
uint32 GameCore::Definition::WMD::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2277930
void GameCore::Definition::WMD::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2277940
void GameCore::Definition::WMD::SetIsAffectBuildings(bool affectBuildings) {
    this->m_AffectBuildings = affectBuildings;
}

// Linux XP2 RVA 0x2277950
void GameCore::Definition::WMD::SetIsAffectImprovements(bool affectImprovements) {
    this->m_AffectImprovements = affectImprovements;
}

// Linux XP2 RVA 0x2277960
void GameCore::Definition::WMD::SetIsAffectPopulation(bool affectPopulation) {
    this->m_AffectPopulation = affectPopulation;
}

// Linux XP2 RVA 0x2277970
void GameCore::Definition::WMD::SetIsAffectResources(bool affectResources) {
    this->m_AffectResources = affectResources;
}

// Linux XP2 RVA 0x2277980
void GameCore::Definition::WMD::SetIsAffectRoutes(bool affectRoutes) {
    this->m_AffectRoutes = affectRoutes;
}

// Linux XP2 RVA 0x2277990
void GameCore::Definition::WMD::SetIsAffectUnits(bool affectUnits) {
    this->m_AffectUnits = affectUnits;
}

// Linux XP2 RVA 0x22779a0
void GameCore::Definition::WMD::SetBlastRadius(int32 blastRadius) {
    this->m_BlastRadius = blastRadius;
}

// Linux XP2 RVA 0x22779b0
void GameCore::Definition::WMD::SetFalloutDuration(int32 falloutDuration) {
    this->m_FalloutDuration = falloutDuration;
}

// Linux XP2 RVA 0x22779c0
void GameCore::Definition::WMD::SetICBMStrikeRange(int32 iCBMStrikeRange) {
    this->m_ICBMStrikeRange = iCBMStrikeRange;
}

// Linux XP2 RVA 0x22779d0
void GameCore::Definition::WMD::SetMaintenance(int32 maintenance) {
    this->m_Maintenance = maintenance;
}

// Linux XP2 RVA 0x2319960
void GameCore::Definition::WMD::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2319e90
uint32 GameCore::Definition::WMD::GetTypeHash() const {
    return m_WeaponTypeHash;
}

// Linux XP2 RVA 0x281fc30
int32 GameCore::Definition::WMD::GetICBMStrikeRange() const {
    return m_ICBMStrikeRange;
}

// Linux XP2 RVA 0x28e0de0
bool GameCore::Definition::WMD::IsAffectPopulation() const {
    return m_AffectPopulation;
}

// Linux XP2 RVA 0x28e0df0
bool GameCore::Definition::WMD::IsAffectBuildings() const {
    return m_AffectBuildings;
}

// Linux XP2 RVA 0x28e0e00
bool GameCore::Definition::WMD::IsAffectImprovements() const {
    return m_AffectImprovements;
}

// Linux XP2 RVA 0x28e0e10
bool GameCore::Definition::WMD::IsAffectRoutes() const {
    return m_AffectRoutes;
}

// Linux XP2 RVA 0x28e0e20
bool GameCore::Definition::WMD::IsAffectUnits() const {
    return m_AffectUnits;
}

// Linux XP2 RVA 0x28e0e90
int32 GameCore::Definition::WMD::GetFalloutDuration() const {
    return m_FalloutDuration;
}

// Linux XP2 RVA 0x2b9cdd0
int32 GameCore::Definition::WMD::GetMaintenance() const {
    return m_Maintenance;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x20e3270
const char * WMD::GetTypeName() const {
    return m_WeaponType.c_str();
}

// Linux XP2 RVA 0x221f370
void WMD::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x221f390
void WMD::SetWeaponType(const char * weaponType) {
    if (weaponType) {
        m_WeaponType = weaponType;
        m_WeaponTypeHash = GameCore::Utilities::MakeHash(weaponType);
    } else {
        m_WeaponType.Empty();
        m_WeaponTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231f440
void WMD::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x295c090
const char * WMD::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x22778d0
WMD::WMD() = default;

// Linux XP2 RVA 0x2281da0
// Linux XP2 RVA 0x2281dd0
WMD::~WMD() = default;

} // namespace GameCore::Definition
