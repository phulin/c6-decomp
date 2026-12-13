#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Unit_XP2 : public IProperties {
public:
    std::optional<std::string> m_ResourceMaintenanceType{};
    bool m_TourismBombPossible{};
    bool m_MajorCivOnly{};
    bool m_CanFormMilitaryFormation{};
    bool m_CanEarnExperience{};
    const Resource* m_ResourceReference{};

    // Linux XP2 RVA 0x2bab2a0
    [[nodiscard]] const char* GetResourceMaintenanceType() const { return m_ResourceMaintenanceType ? m_ResourceMaintenanceType->c_str() : nullptr; }
    // Linux XP2 RVA 0x21c11b0
    [[nodiscard]] const Resource* GetResourceReference() const { return m_ResourceReference; }
    // Linux XP2 RVA 0x2c19260
    [[nodiscard]] bool IsCanEarnExperience() const { return m_CanEarnExperience; }
    // Linux XP2 RVA 0x285fab0
    [[nodiscard]] bool IsCanFormMilitaryFormation() const { return m_CanFormMilitaryFormation; }
    // Linux XP2 RVA 0x2832740
    [[nodiscard]] bool IsMajorCivOnly() const { return m_MajorCivOnly; }
    // Linux XP2 RVA 0x21d64c0
    [[nodiscard]] bool IsTourismBombPossible() const { return m_TourismBombPossible; }

    std::uint32_t m_UnitTypeHash{};
    std::uint32_t m_ResourceMaintenanceTypeHash{};
    std::int32_t m_ResourceCost{};
    std::int32_t m_ResourceMaintenanceAmount{};
    std::int32_t m_TourismBomb{};

    // Linux XP2 RVA 0x21d6890
    [[nodiscard]] std::int32_t GetResourceCost() const { return m_ResourceCost; }
    // Linux XP2 RVA 0x21c11c0
    [[nodiscard]] std::int32_t GetResourceMaintenanceAmount() const { return m_ResourceMaintenanceAmount; }
    // Linux XP2 RVA 0x2bab2d0
    [[nodiscard]] std::uint32_t GetResourceMaintenanceTypeHash() const { return m_ResourceMaintenanceTypeHash; }
    // Linux XP2 RVA 0x21d64b0
    [[nodiscard]] std::int32_t GetTourismBomb() const { return m_TourismBomb; }
    // Linux XP2 RVA 0x21c15e0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_UnitTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::Unit_XP2
    // XP2 declaration 0x2277420
    Unit_XP2();
    // XP2 declaration 0x2281be0
    // XP2 declaration 0x2281c10
    virtual ~Unit_XP2();  // virtual slot 0
    // No separate body
    Unit_XP2(const GameCore::Definition::Unit_XP2 &);
    // No separate body
    Unit_XP2(GameCore::Definition::Unit_XP2 &&);
    // No separate body
    GameCore::Definition::Unit_XP2 & operator=(const GameCore::Definition::Unit_XP2 &);
    // No separate body
    GameCore::Definition::Unit_XP2 & operator=(GameCore::Definition::Unit_XP2 &&);
    // XP2 declaration 0x23257e0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2277480
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2311540
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231ee40
    const char * GetTypeName() const;
    // XP2 declaration 0x26da270
    bool IsCanCauseDisasters() const;
    // XP2 declaration 0x2277490
    void SetIsCanCauseDisasters(bool canCauseDisasters);
    // XP2 declaration 0x22774a0
    void SetIsCanEarnExperience(bool canEarnExperience);
    // XP2 declaration 0x22774b0
    void SetIsCanFormMilitaryFormation(bool canFormMilitaryFormation);
    // No separate body
    bool IsCanSacrificeUnits() const;
    // XP2 declaration 0x22774c0
    void SetIsCanSacrificeUnits(bool canSacrificeUnits);
    // XP2 declaration 0x22774d0
    void SetIsMajorCivOnly(bool majorCivOnly);
    // XP2 declaration 0x22774e0
    void SetResourceCost(int32 resourceCost);
    // XP2 declaration 0x22774f0
    void SetResourceMaintenanceAmount(int32 resourceMaintenanceAmount);
    // XP2 declaration 0x221e960
    void SetResourceMaintenanceType(const char * resourceMaintenanceType);
    // XP2 declaration 0x2277500
    void SetTourismBomb(int32 tourismBomb);
    // XP2 declaration 0x2277510
    void SetIsTourismBombPossible(bool tourismBombPossible);
    // No separate body
    const char * GetUnitType() const;
    // No separate body
    uint32 GetUnitTypeHash() const;
    // XP2 declaration 0x221e9e0
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x2325800
    void SetResourceReference(const GameCore::Definition::Resource * resourceReference);
    // XP2 declaration 0x231ee10
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_UnitType;  // offset 0x30
    bool m_CanCauseDisasters : 1;  // offset 0x48
    bool m_CanSacrificeUnits : 1;  // offset 0x48
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Unit_XP2CollectionBuilder
namespace GameCore::Definition {
class Unit_XP2CollectionBuilder {
public:
    // XP2 declaration 0x221ea20
    static GameCore::Definition::Unit_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221ebf0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221ec00
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Unit_XP2ResourceReferencePropertyBuilder
namespace GameCore::Definition {
class Unit_XP2ResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Unit_XP2ResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23257d0
    static const char * GetPropertySql();
    // XP2 declaration 0x23257f0
    static void AssignProperty(GameCore::Definition::Unit_XP2 * unit_XP2, const GameCore::Definition::Resource * resourceReference);
};
}
#endif // XP2 scaffold
