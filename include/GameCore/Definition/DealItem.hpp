#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class DealItem : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_DealItemTypeHash{};
    std::string m_DealItemType{};
    std::string m_Description{};
    std::string m_Name{};
    bool m_AllowDurationTrade{};

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetIsAllowDurationTrade(bool allowDurationTrade);

    [[nodiscard]] bool IsAllowDurationTrade() const;

    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetDealItemType(const char * dealItemType);
    void SetDescription(const char * description);
    void SetName(const char * name);
    DealItem();
    ~DealItem() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
    const char * GetName() const;
};
}
