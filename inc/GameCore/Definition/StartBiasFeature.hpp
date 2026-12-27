#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Civilization; }
namespace GameCore::Definition { class Feature; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class StartBiasFeature final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_CivilizationTypeHash;
    int32 m_Tier;
    ::String::Basic m_CivilizationType;
    ::String::Basic m_FeatureType;
    const GameCore::Definition::Civilization * m_CivilizationReference;
    const GameCore::Definition::Feature * m_FeatureReference;
public:
    // XP2 declaration 0x226e510
    StartBiasFeature() = default;
    // XP2 declaration 0x2280450
    // XP2 declaration 0x2280480
    virtual ~StartBiasFeature();
    StartBiasFeature(const GameCore::Definition::StartBiasFeature &);
    StartBiasFeature(GameCore::Definition::StartBiasFeature &&);
    GameCore::Definition::StartBiasFeature & operator=(const GameCore::Definition::StartBiasFeature &);
    GameCore::Definition::StartBiasFeature & operator=(GameCore::Definition::StartBiasFeature &&);
    // XP2 declaration 0x228a220
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x226e570
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x23054a0
    void SetCollectionIndex(uint32 index);
    const char * GetCivilizationType() const;
    uint32 GetCivilizationTypeHash() const;
    // XP2 declaration 0x2217c00
    void SetCivilizationType(const char * civilizationType);
    const char * GetFeatureType() const;
    // XP2 declaration 0x2217c40
    void SetFeatureType(const char * featureType);
    int32 GetTier() const;
    // XP2 declaration 0x226e580
    void SetTier(int32 tier);
    const GameCore::Definition::Civilization * GetCivilizationReference() const;
    // XP2 declaration 0x2320f90
    void SetCivilizationReference(const GameCore::Definition::Civilization * civilizationReference);
    const GameCore::Definition::Feature * GetFeatureReference() const;
    // XP2 declaration 0x2320fc0
    void SetFeatureReference(const GameCore::Definition::Feature * featureReference);
    // XP2 declaration 0x231e450
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
