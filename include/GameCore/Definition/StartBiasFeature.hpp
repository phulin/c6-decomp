#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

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
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_CivilizationTypeHash;  // 0x18
    std::int32_t m_Tier;  // 0x1c
    std::string m_CivilizationType;  // 0x20
    std::string m_FeatureType;  // 0x28
    const Civilization* m_CivilizationReference;  // 0x30
    const Feature* m_FeatureReference;  // 0x38
};

} // namespace GameCore::Definition
