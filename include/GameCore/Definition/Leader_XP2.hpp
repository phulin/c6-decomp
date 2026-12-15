#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Leader_XP2 : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_LeaderTypeHash{};
    std::string m_LeaderType{};
    std::optional<std::string> m_MinorCivBonusType{};
    bool m_OceanStart{};

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetIsOceanStart(bool oceanStart);

    [[nodiscard]] const char* GetMinorCivBonusType() const;

    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetLeaderType(const char * leaderType);
    void SetMinorCivBonusType(const char * minorCivBonusType);
    Leader_XP2();
    ~Leader_XP2() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
