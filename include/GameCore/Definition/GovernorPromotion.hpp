#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class GovernorPromotion : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_GovernorPromotionTypeHash{};
    std::int32_t m_Column{};
    std::int32_t m_Level{};
    std::string m_Description{};
    std::string m_GovernorPromotionType{};
    std::string m_Name{};
    bool m_BaseAbility{};
    DefinitionReferenceCollection<Governor> m_GovernorCollection{};
    DefinitionReferenceCollection<GovernorPromotion> m_PrereqGovernorPromotions{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetIsBaseAbility(bool baseAbility);
    void SetColumn(std::int32_t column);
    [[nodiscard]] std::uint32_t GetGovernorPromotionTypeHash() const;
    [[nodiscard]] std::int32_t GetLevel() const;
    void SetLevel(std::int32_t level);
    void SetGovernorCollection(GovernorReferenceCollection&& governorCollection);
    void SetPrereqGovernorPromotions(GovernorPromotionReferenceCollection&& prereqGovernorPromotions);

    [[nodiscard]] const DefinitionReferenceCollection<Governor>& GetGovernorCollection() const;
    [[nodiscard]] const DefinitionReferenceCollection<GovernorPromotion>& GetPrereqGovernorPromotions() const;
    [[nodiscard]] const char* GetTypeName() const;
    [[nodiscard]] bool IsBaseAbility() const;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    const char * GetGovernorPromotionType() const;
    void SetDescription(const char * description);
    void SetGovernorPromotionType(const char * governorPromotionType);
    void SetName(const char * name);
    GovernorPromotion();
    ~GovernorPromotion() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetName() const;
};
}
