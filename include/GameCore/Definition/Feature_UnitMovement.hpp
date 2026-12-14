#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class Feature_UnitMovement : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x22932a0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2234e00
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22cc240
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22cc770
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_FeatureTypeHash; }
    // Linux XP2 RVA 0x2234e10
    void SetIsAllowDestination(bool allowDestination) { m_AllowDestination = allowDestination; }
    // Linux XP2 RVA 0x2234e20
    void SetIsAllowPassthrough(bool allowPassthrough) { m_AllowPassthrough = allowPassthrough; }

    // XP2 declaration 0x21f9570
    void SetFeatureType(const char * featureType);
    Feature_UnitMovement();
    virtual ~Feature_UnitMovement();
    // XP2 declaration 0x231bfd0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231c000
    const char * GetTypeName() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_FeatureTypeHash;  // 0x18
    std::string m_FeatureType;  // 0x20
    bool m_AllowDestination;  // 0x28
    bool m_AllowPassthrough;  // 0x28
};

} // namespace GameCore::Definition
