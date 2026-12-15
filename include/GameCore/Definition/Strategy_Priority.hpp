#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <string>

namespace GameCore::Definition {

class Strategy_Priority : public GameCore::Definition::IProperties {
public:
    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);

    const char * GetListType() const;
    void SetListType(const char * listType);
    void SetStrategyType(const char * strategyType);
    Strategy_Priority();
    virtual ~Strategy_Priority();
    void ResolveProperties(Database::IDatabaseQuery1 * db);

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::string m_ListType;  // 0x18
    std::string m_StrategyType;  // 0x20
};

} // namespace GameCore::Definition
