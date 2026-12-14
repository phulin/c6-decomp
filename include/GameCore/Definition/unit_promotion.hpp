#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class UnitPromotion : public IProperties {
public:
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

public:
    // XP2 declaration 0x21d6360
    int32_t GetLevel() const;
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
    // XP2 declaration 0x2276280
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2276290
    void SetColumn(int32_t column);
    // XP2 declaration 0x22762a0
    void SetLevel(int32_t level);
    // XP2 declaration 0x22817f0
    // XP2 declaration 0x2281850
    void Destruct();
    // XP2 declaration 0x2314f10
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231f0c0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2324ef0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x23251d0
    void SetPrereqUnitPromotionCollection(GameCore::Definition::UnitPromotionPrereqReferenceCollection && prereqUnitPromotionCollection);
    // XP2 declaration 0x2325290
    void SetPromotionClassReference(const GameCore::Definition::UnitPromotionClass * promotionClassReference);
    // XP2 declaration 0x295bde0
    const char * GetName() const;
};
}
