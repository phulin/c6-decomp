#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class StartBiasFeature : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2217c00
    void SetCivilizationType(const char * civilizationType);
    // XP2 declaration 0x2217c40
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x226e510
    StartBiasFeature();
    // XP2 declaration 0x226e570
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x226e580
    void SetTier(int32_t tier);
    // XP2 declaration 0x2280450
    // XP2 declaration 0x2280480
    virtual ~StartBiasFeature();
    // XP2 declaration 0x228a220
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x23054a0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231e450
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x2320f90
    void SetCivilizationReference(const GameCore::Definition::Civilization * civilizationReference);
    // XP2 declaration 0x2320fc0
    void SetFeatureReference(const GameCore::Definition::Feature * featureReference);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_CivilizationTypeHash;  // 0x18
    int32_t m_Tier;  // 0x1c
    String::Basic m_CivilizationType;  // 0x20
    String::Basic m_FeatureType;  // 0x28
    const GameCore::Definition::Civilization * m_CivilizationReference;  // 0x30
    const GameCore::Definition::Feature * m_FeatureReference;  // 0x38
};

} // namespace xp2::GameCore::Definition
