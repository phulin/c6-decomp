#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class MinorCivBonus : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_MinorCivBonusTypeHash{};
    std::string m_MinorCivBonusType{};
    std::string m_Name{};

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);

    [[nodiscard]] const char* GetMinorCivBonusType() const;
    [[nodiscard]] const char* GetTypeName() const;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::uint32_t GetMinorCivBonusTypeHash() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetMinorCivBonusType(const char * minorCivBonusType);
    void SetName(const char * name);
    MinorCivBonus();
    ~MinorCivBonus() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetName() const;
};
}
