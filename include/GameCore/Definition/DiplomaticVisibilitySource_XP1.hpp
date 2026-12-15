#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class DiplomaticVisibilitySource_XP1 : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_VisibilitySourceTypeHash{};
    std::string m_VisibilitySourceType{};
    std::optional<std::string> m_TradePostTrait{};
    const Trait* m_TradePostTraitReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetTradePostTraitReference(const Trait* tradePostTraitReference);

    [[nodiscard]] const Trait* GetTradePostTraitReference() const;

    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetTradePostTrait(const char * tradePostTrait);
    void SetVisibilitySourceType(const char * visibilitySourceType);
    DiplomaticVisibilitySource_XP1();
    ~DiplomaticVisibilitySource_XP1() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
