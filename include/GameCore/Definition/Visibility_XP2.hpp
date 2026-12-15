#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <string>

namespace GameCore::Definition {

class Visibility_XP2 : public GameCore::Definition::IProperties {
public:
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    void SetIsEspionageViewAll(bool espionageViewAll);
    void SetIsEspionageViewCapital(bool espionageViewCapital);

    void SetVisibilityType(const char * visibilityType);
    Visibility_XP2();
    virtual ~Visibility_XP2();
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_VisibilityTypeHash;  // 0x18
    std::string m_VisibilityType;  // 0x20
    bool m_EspionageViewAll;  // 0x28
    bool m_EspionageViewCapital;  // 0x28
};

} // namespace GameCore::Definition
