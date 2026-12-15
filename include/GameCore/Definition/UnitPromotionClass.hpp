#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class UnitPromotionClass : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_PromotionClassTypeHash{};
    std::string m_PromotionClassType{};
    std::string m_Name{};
    UnitPromotionReferenceCollection m_PromotionCollection{};
    UnitReferenceCollection m_UnitCollection{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetPromotionCollection(UnitPromotionReferenceCollection&& promotionCollection);
    void SetUnitCollection(UnitReferenceCollection&& unitCollection);

    [[nodiscard]] const char* GetPromotionClassType() const;
    [[nodiscard]] const char* GetTypeName() const;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::uint32_t GetPromotionClassTypeHash() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetName(const char * name);
    void SetPromotionClassType(const char * promotionClassType);
    UnitPromotionClass();
    ~UnitPromotionClass() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetName() const;
};
}
