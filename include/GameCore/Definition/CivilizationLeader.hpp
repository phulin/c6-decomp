#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <string>

namespace GameCore::Definition {

class CivilizationLeader : public GameCore::Definition::IProperties {
public:
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);

    void SetCapitalName(const char * capitalName);
    void SetCivilizationType(const char * civilizationType);
    void SetLeaderType(const char * leaderType);
    CivilizationLeader();
    virtual ~CivilizationLeader();
    void ResolveProperties(Database::IDatabaseQuery1 * db);

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::string m_CapitalName;  // 0x18
    std::string m_CivilizationType;  // 0x20
    std::string m_LeaderType;  // 0x28
};

} // namespace GameCore::Definition
