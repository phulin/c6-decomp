#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class UnitPromotion : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::int32_t m_Column{};
    std::int32_t m_Level{};
    const UnitPromotionClass* m_PromotionClassReference{};

    // Linux XP2 RVA 0x2324ef0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2276280
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x2314f10
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2276290
    void SetColumn(std::int32_t column) { m_Column = column; }
    // Linux XP2 RVA 0x21d6360
    [[nodiscard]] std::int32_t GetLevel() const { return m_Level; }
    // Linux XP2 RVA 0x22762a0
    void SetLevel(std::int32_t level) { m_Level = level; }
    // Linux XP2 RVA 0x23251d0
    void SetPrereqUnitPromotionCollection(UnitPromotionPrereqReferenceCollection&& prereqUnitPromotionCollection) { m_PrereqUnitPromotionCollection = std::move(prereqUnitPromotionCollection); }
    // Linux XP2 RVA 0x2325290
    void SetPromotionClassReference(const UnitPromotionClass* promotionClassReference) { m_PromotionClassReference = promotionClassReference; }

    std::string m_UnitPromotionType{};
    std::optional<std::string> m_PromotionClass{};
    DefinitionReferenceCollection<UnitPromotionPrereq> m_PrereqUnitPromotionCollection{};

    // Linux XP2 RVA 0x2c190b0
    [[nodiscard]] const DefinitionReferenceCollection<UnitPromotionPrereq>& GetPrereqUnitPromotionCollection() const { return m_PrereqUnitPromotionCollection; }
    // Linux XP2 RVA 0x2baa490
    [[nodiscard]] const char* GetPromotionClass() const { return m_PromotionClass ? m_PromotionClass->c_str() : nullptr; }
    // Linux XP2 RVA 0x231f0f0
    [[nodiscard]] const char* GetTypeName() const { return m_UnitPromotionType.c_str(); }
    // Linux XP2 RVA 0x20b44d0
    [[nodiscard]] const char* GetUnitPromotionType() const { return m_UnitPromotionType.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_UnitPromotionTypeHash{};
    std::uint32_t m_PromotionClassHash{};

    // Linux XP2 RVA 0x20b44c0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2bab250
    [[nodiscard]] std::uint32_t GetPromotionClassHash() const { return m_PromotionClassHash; }
    // Linux XP2 RVA 0x2315440
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_UnitPromotionTypeHash; }

    // XP2 declaration 0x221d940
    void SetDescription(const char * description);
    // XP2 declaration 0x221d960
    void SetName(const char * name);
    // XP2 declaration 0x221d980
    void SetPromotionClass(const char * promotionClass);
    // XP2 declaration 0x221da00
    void SetSpecialization(const char * specialization);
    // XP2 declaration 0x221da60
    void SetUnitPromotionType(const char * unitPromotionType);
    // XP2 declaration 0x22761c0
    static void Construct();
    // XP2 declaration 0x22817f0
    // XP2 declaration 0x2281850
    void Destruct();
    // XP2 declaration 0x231f0c0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x295bde0
    const char * GetName() const;
};
}
