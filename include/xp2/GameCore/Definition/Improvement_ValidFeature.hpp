#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Improvement_ValidFeature : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22008d0
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x22008f0
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x2200910
    void SetPrereqCivic(const char * prereqCivic);
    // XP2 declaration 0x2200970
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x223cae0
    Improvement_ValidFeature();
    // XP2 declaration 0x223cb70
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227d8c0
    // XP2 declaration 0x227d900
    virtual ~Improvement_ValidFeature();
    // XP2 declaration 0x2298dc0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2298de0
    void SetFeatureReference(const GameCore::Definition::Feature * featureReference);
    // XP2 declaration 0x2298e10
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x2298e40
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x22e02f0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231cb60
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_FeatureType;  // 0x18
    String::Basic m_ImprovementType;  // 0x20
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PrereqCivic;  // 0x28
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PrereqTech;  // 0x38
    const GameCore::Definition::Feature * m_FeatureReference;  // 0x48
    const GameCore::Definition::Civic * m_PrereqCivicReference;  // 0x50
    const GameCore::Definition::Technology * m_PrereqTechReference;  // 0x58
};

} // namespace xp2::GameCore::Definition
