#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class Visibility_XP2 : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x221f0f0
    void SetVisibilityType(const char * visibilityType);
    // XP2 declaration 0x22777d0
    Visibility_XP2();
    // XP2 declaration 0x2277810
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2277820
    void SetIsEspionageViewAll(bool espionageViewAll);
    // XP2 declaration 0x2277830
    void SetIsEspionageViewCapital(bool espionageViewCapital);
    // XP2 declaration 0x2281d00
    // XP2 declaration 0x2281d30
    virtual ~Visibility_XP2();
    // XP2 declaration 0x23180e0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x2318610
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231f320
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231f350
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
