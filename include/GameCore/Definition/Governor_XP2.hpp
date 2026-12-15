#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Governor_XP2 : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_GovernorTypeHash{};
    std::string m_GovernorType{};
    bool m_AssignToMajor{};

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetIsAssignToMajor(bool assignToMajor);

    [[nodiscard]] bool IsAssignToMajor() const;

    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetGovernorType(const char * governorType);
    Governor_XP2();
    ~Governor_XP2() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
