#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Improvement_Tourism : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21d5e70
    int32_t GetScalingFactor() const;
    // XP2 declaration 0x21d6290
    const GameCore::Definition::Improvement * GetImprovementReference() const;
    // XP2 declaration 0x2200270
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x22002b0
    void SetPrereqCivic(const char * prereqCivic);
    // XP2 declaration 0x2200310
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x2200370
    void SetTourismSource(const char * tourismSource);
    // XP2 declaration 0x223c0c0
    Improvement_Tourism();
    // XP2 declaration 0x223c150
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x223c160
    void SetScalingFactor(int32_t scalingFactor);
    // XP2 declaration 0x227d770
    // XP2 declaration 0x227d7b0
    virtual ~Improvement_Tourism();
    // XP2 declaration 0x2288860
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2298bd0
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    // XP2 declaration 0x2298c00
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x2298c30
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x22df1e0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231caf0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231cb20
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_ImprovementTypeHash;  // 0x18
    uint32_t m_TourismSourceHash;  // 0x1c
    int32_t m_ScalingFactor;  // 0x20
    String::Basic m_ImprovementType;  // 0x28
    String::Basic m_TourismSource;  // 0x30
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PrereqCivic;  // 0x38
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PrereqTech;  // 0x48
    const GameCore::Definition::Improvement * m_ImprovementReference;  // 0x58
    const GameCore::Definition::Civic * m_PrereqCivicReference;  // 0x60
    const GameCore::Definition::Technology * m_PrereqTechReference;  // 0x68
};

} // namespace xp2::GameCore::Definition
