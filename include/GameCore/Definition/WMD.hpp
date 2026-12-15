#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <string>

namespace GameCore::Definition {

class WMD : public GameCore::Definition::IProperties {
public:
    void SetDatabaseRowId(std::int32_t rowId);
    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    [[nodiscard]] bool IsAffectBuildings() const;
    void SetIsAffectBuildings(bool affectBuildings);
    [[nodiscard]] bool IsAffectImprovements() const;
    void SetIsAffectImprovements(bool affectImprovements);
    [[nodiscard]] bool IsAffectPopulation() const;
    void SetIsAffectPopulation(bool affectPopulation);
    void SetIsAffectResources(bool affectResources);
    [[nodiscard]] bool IsAffectRoutes() const;
    void SetIsAffectRoutes(bool affectRoutes);
    [[nodiscard]] bool IsAffectUnits() const;
    void SetIsAffectUnits(bool affectUnits);
    [[nodiscard]] std::int32_t GetBlastRadius() const;
    void SetBlastRadius(std::int32_t blastRadius);
    [[nodiscard]] std::int32_t GetFalloutDuration() const;
    void SetFalloutDuration(std::int32_t falloutDuration);
    [[nodiscard]] std::int32_t GetICBMStrikeRange() const;
    void SetICBMStrikeRange(std::int32_t iCBMStrikeRange);
    [[nodiscard]] std::int32_t GetMaintenance() const;
    void SetMaintenance(std::int32_t maintenance);

    const char * GetTypeName() const;
    void SetName(const char * name);
    void SetWeaponType(const char * weaponType);
    WMD();
    virtual ~WMD();
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetName() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_WeaponTypeHash;  // 0x18
    std::int32_t m_BlastRadius;  // 0x1c
    std::int32_t m_FalloutDuration;  // 0x20
    std::int32_t m_ICBMStrikeRange;  // 0x24
    std::int32_t m_Maintenance;  // 0x28
    std::string m_Name;  // 0x30
    std::string m_WeaponType;  // 0x38
    bool m_AffectBuildings;  // 0x40
    bool m_AffectImprovements;  // 0x40
    bool m_AffectPopulation;  // 0x40
    bool m_AffectResources;  // 0x40
    bool m_AffectRoutes;  // 0x40
    bool m_AffectUnits;  // 0x40
};

} // namespace GameCore::Definition
