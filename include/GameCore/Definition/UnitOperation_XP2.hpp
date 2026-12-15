#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class UnitOperation_XP2 : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_OperationTypeHash{};
    std::int32_t m_CO2Production{};
    std::string m_OperationType{};
    bool m_IsDisabled{};

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    [[nodiscard]] std::int32_t GetCO2Production() const;
    void SetCO2Production(std::int32_t cO2Production);
    void SetIsIsDisabled(bool isDisabled);

    [[nodiscard]] bool IsIsDisabled() const;

    [[nodiscard]] std::uint32_t GetOperationTypeHash() const;

    void SetOperationType(const char * operationType);
    UnitOperation_XP2();
    ~UnitOperation_XP2() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
