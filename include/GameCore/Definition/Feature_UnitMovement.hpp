#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class Feature_UnitMovement : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f9570
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x2234dc0
    Feature_UnitMovement();
    // XP2 declaration 0x2234e00
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2234e10
    void SetIsAllowDestination(bool allowDestination);
    // XP2 declaration 0x2234e20
    void SetIsAllowPassthrough(bool allowPassthrough);
    // XP2 declaration 0x227bfa0
    // XP2 declaration 0x227bfd0
    virtual ~Feature_UnitMovement();
    // XP2 declaration 0x22932a0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22cc240
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22cc770
    uint32_t GetTypeHash() const;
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
