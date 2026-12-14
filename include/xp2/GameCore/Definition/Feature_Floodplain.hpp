#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Feature_Floodplain : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f9350
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x2234af0
    Feature_Floodplain();
    // XP2 declaration 0x2234b30
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227bf00
    // XP2 declaration 0x227bf30
    virtual ~Feature_Floodplain();
    // XP2 declaration 0x22cb710
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231bf60
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231bf90
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_FeatureTypeHash;  // 0x18
    String::Basic m_FeatureType;  // 0x20
};

} // namespace xp2::GameCore::Definition
