#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20e3270
const char* WMD::GetTypeName() const {
    return m_WeaponType.c_str();
}

// Linux XP2 RVA 0x221f370
void WMD::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x221f390
void WMD::SetWeaponType(const char* weaponType) {
    m_WeaponType = weaponType ? weaponType : "";
    m_WeaponTypeHash = weaponType ? GameCore::Utilities::MakeHash(weaponType) : 0;
}

// Linux XP2 RVA 0x22778d0
WMD::WMD() = default;

// Linux XP2 RVA 0x2281da0
// Linux XP2 RVA 0x2281dd0
WMD::~WMD() = default;

// Linux XP2 RVA 0x231f440
void WMD::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x295c090
const char* WMD::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2277930
    void WMD::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x20e3280
    [[nodiscard]] std::uint32_t WMD::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x2319960
    void WMD::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2319e90
    [[nodiscard]] std::uint32_t WMD::GetTypeHash() const { return m_WeaponTypeHash; }

    // Linux XP2 RVA 0x28e0df0
    [[nodiscard]] bool WMD::IsAffectBuildings() const { return m_AffectBuildings; }

    // Linux XP2 RVA 0x2277940
    void WMD::SetIsAffectBuildings(bool affectBuildings) { m_AffectBuildings = affectBuildings; }

    // Linux XP2 RVA 0x28e0e00
    [[nodiscard]] bool WMD::IsAffectImprovements() const { return m_AffectImprovements; }

    // Linux XP2 RVA 0x2277950
    void WMD::SetIsAffectImprovements(bool affectImprovements) { m_AffectImprovements = affectImprovements; }

    // Linux XP2 RVA 0x28e0de0
    [[nodiscard]] bool WMD::IsAffectPopulation() const { return m_AffectPopulation; }

    // Linux XP2 RVA 0x2277960
    void WMD::SetIsAffectPopulation(bool affectPopulation) { m_AffectPopulation = affectPopulation; }

    // Linux XP2 RVA 0x2277970
    void WMD::SetIsAffectResources(bool affectResources) { m_AffectResources = affectResources; }

    // Linux XP2 RVA 0x28e0e10
    [[nodiscard]] bool WMD::IsAffectRoutes() const { return m_AffectRoutes; }

    // Linux XP2 RVA 0x2277980
    void WMD::SetIsAffectRoutes(bool affectRoutes) { m_AffectRoutes = affectRoutes; }

    // Linux XP2 RVA 0x28e0e20
    [[nodiscard]] bool WMD::IsAffectUnits() const { return m_AffectUnits; }

    // Linux XP2 RVA 0x2277990
    void WMD::SetIsAffectUnits(bool affectUnits) { m_AffectUnits = affectUnits; }

    // Linux XP2 RVA 0x20df540
    [[nodiscard]] std::int32_t WMD::GetBlastRadius() const { return m_BlastRadius; }

    // Linux XP2 RVA 0x22779a0
    void WMD::SetBlastRadius(std::int32_t blastRadius) { m_BlastRadius = blastRadius; }

    // Linux XP2 RVA 0x28e0e90
    [[nodiscard]] std::int32_t WMD::GetFalloutDuration() const { return m_FalloutDuration; }

    // Linux XP2 RVA 0x22779b0
    void WMD::SetFalloutDuration(std::int32_t falloutDuration) { m_FalloutDuration = falloutDuration; }

    // Linux XP2 RVA 0x281fc30
    [[nodiscard]] std::int32_t WMD::GetICBMStrikeRange() const { return m_ICBMStrikeRange; }

    // Linux XP2 RVA 0x22779c0
    void WMD::SetICBMStrikeRange(std::int32_t iCBMStrikeRange) { m_ICBMStrikeRange = iCBMStrikeRange; }

    // Linux XP2 RVA 0x2b9cdd0
    [[nodiscard]] std::int32_t WMD::GetMaintenance() const { return m_Maintenance; }

    // Linux XP2 RVA 0x22779d0
    void WMD::SetMaintenance(std::int32_t maintenance) { m_Maintenance = maintenance; }

}
