#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class UnitPromotion : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_UnitPromotionTypeHash{};
    std::uint32_t m_PromotionClassHash{};
    std::int32_t m_Column{};
    std::int32_t m_Level{};
    std::string m_UnitPromotionType{};
    std::optional<std::string> m_PromotionClass{};
    std::optional<std::string> m_Specialization{};
    std::string m_Description{};
    std::string m_Name{};
    DefinitionReferenceCollection<UnitPromotionPrereq> m_PrereqUnitPromotionCollection{};
    const UnitPromotionClass* m_PromotionClassReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetColumn(std::int32_t column);
    [[nodiscard]] std::int32_t GetLevel() const;
    void SetLevel(std::int32_t level);
    void SetPrereqUnitPromotionCollection(UnitPromotionPrereqReferenceCollection&& prereqUnitPromotionCollection);
    void SetPromotionClassReference(const UnitPromotionClass* promotionClassReference);

    [[nodiscard]] const DefinitionReferenceCollection<UnitPromotionPrereq>& GetPrereqUnitPromotionCollection() const;
    [[nodiscard]] const char* GetPromotionClass() const;
    [[nodiscard]] const char* GetTypeName() const;
    [[nodiscard]] const char* GetUnitPromotionType() const;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::uint32_t GetPromotionClassHash() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetDescription(const char * description);
    void SetName(const char * name);
    void SetPromotionClass(const char * promotionClass);
    void SetSpecialization(const char * specialization);
    void SetUnitPromotionType(const char * unitPromotionType);
    UnitPromotion();
    ~UnitPromotion() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetName() const;
};
}
