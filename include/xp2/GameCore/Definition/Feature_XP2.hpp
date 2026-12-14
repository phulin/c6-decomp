#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Feature_XP2 : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f9690
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x2234e30
    Feature_XP2();
    // XP2 declaration 0x2234e70
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2234e80
    void SetIsEruptable(bool eruptable);
    // XP2 declaration 0x2234e90
    void SetIsValidDistrictPlacement(bool validDistrictPlacement);
    // XP2 declaration 0x2234ea0
    void SetIsValidForReplacement(bool validForReplacement);
    // XP2 declaration 0x2234eb0
    void SetIsValidWonderPlacement(bool validWonderPlacement);
    // XP2 declaration 0x2234ec0
    void SetIsVolcano(bool volcano);
    // XP2 declaration 0x227bff0
    // XP2 declaration 0x227c020
    virtual ~Feature_XP2();
    // XP2 declaration 0x22cca70
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c030
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231c060
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_FeatureTypeHash;  // 0x18
    String::Basic m_FeatureType;  // 0x20
    bool m_Eruptable;  // 0x28
    bool m_ValidDistrictPlacement;  // 0x28
    bool m_ValidForReplacement;  // 0x28
    bool m_ValidWonderPlacement;  // 0x28
    bool m_Volcano;  // 0x28
};

} // namespace xp2::GameCore::Definition
