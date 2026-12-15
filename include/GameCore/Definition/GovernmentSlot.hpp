#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class GovernmentSlot : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_GovernmentSlotTypeHash{};
    std::string m_GovernmentSlotType{};
    std::string m_Name{};
    bool m_AllowsAnyPolicy{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetIsAllowsAnyPolicy(bool allowsAnyPolicy);

    [[nodiscard]] const char* GetTypeName() const;
    [[nodiscard]] bool IsAllowsAnyPolicy() const;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetGovernmentSlotType(const char * governmentSlotType);
    void SetName(const char * name);
    GovernmentSlot();
    ~GovernmentSlot() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetName() const;
};
}
