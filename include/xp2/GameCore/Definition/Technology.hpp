#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Technology : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21d6230
    const GameCore::Definition::Unit * GetEmbarkUnitReference() const;
    // XP2 declaration 0x21d6270
    const GameCore::Definition::UnitReferenceCollection & GetUnitCollection() const;
    // XP2 declaration 0x21d6280
    const GameCore::Definition::Improvement_TourismReferenceCollection & GetImprovementTourismCollection() const;
    // XP2 declaration 0x21d62a0
    const GameCore::Definition::BuildingReferenceCollection & GetBuildingCollectionReference() const;
    // XP2 declaration 0x21d62b0
    const GameCore::Definition::DistrictReferenceCollection & GetDistrictCollectionReference() const;
    // XP2 declaration 0x21d62c0
    const GameCore::Definition::ProjectReferenceCollection & GetProjectCollection() const;
    // XP2 declaration 0x21d62d0
    const GameCore::Definition::ImprovementReferenceCollection & GetImprovementCollection() const;
    // XP2 declaration 0x21d6300
    const GameCore::Definition::PolicyReferenceCollection & GetPolicyCollection() const;
    // XP2 declaration 0x21e39f0
    const char * GetName() const;
    // XP2 declaration 0x2280a80
    // XP2 declaration 0x2280b60
    virtual ~Technology();
    // XP2 declaration 0x231e860
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2321ef0
    void SetBoostCollectionReference(GameCore::Definition::BoostReferenceCollection && boostCollectionReference);
    // XP2 declaration 0x2321f20
    void SetBuildingCollectionReference(GameCore::Definition::BuildingReferenceCollection && buildingCollectionReference);
    // XP2 declaration 0x2321f50
    void SetDistrictCollectionReference(GameCore::Definition::DistrictReferenceCollection && districtCollectionReference);
    // XP2 declaration 0x2321f80
    void SetEmbarkUnitReference(const GameCore::Definition::Unit * embarkUnitReference);
    // XP2 declaration 0x2322240
    void SetImprovementCollection(GameCore::Definition::ImprovementReferenceCollection && improvementCollection);
    // XP2 declaration 0x2322300
    void SetImprovementTourismCollection(GameCore::Definition::Improvement_TourismReferenceCollection && improvementTourismCollection);
    // XP2 declaration 0x2322330
    void SetMandatoryObsoleteTechCollection(GameCore::Definition::UnitReferenceCollection && mandatoryObsoleteTechCollection);
    // XP2 declaration 0x2322360
    void SetObsoleteTechCollection(GameCore::Definition::UnitReferenceCollection && obsoleteTechCollection);
    // XP2 declaration 0x2322390
    void SetPolicyCollection(GameCore::Definition::PolicyReferenceCollection && policyCollection);
    // XP2 declaration 0x2322680
    void SetPrereqTechCollection(GameCore::Definition::TechnologyPrereqReferenceCollection && prereqTechCollection);
    // XP2 declaration 0x2322740
    void SetProjectCollection(GameCore::Definition::ProjectReferenceCollection && projectCollection);
    // XP2 declaration 0x2322770
    void SetUnitCollection(GameCore::Definition::UnitReferenceCollection && unitCollection);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_TechnologyTypeHash;  // 0x18
    int32_t m_Cost;  // 0x1c
    xp2::Type<"GameCore::Optional<int>"> m_UITreeRow;  // 0x20
    String::Basic m_EraType;  // 0x28
    String::Basic m_Name;  // 0x30
    String::Basic m_TechnologyType;  // 0x38
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_AdvisorType;  // 0x40
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Description;  // 0x50
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_EmbarkUnitType;  // 0x60
    bool m_BarbarianFree;  // 0x70
    bool m_Critical;  // 0x70
    bool m_EmbarkAll;  // 0x70
    bool m_Repeatable;  // 0x70
    GameCore::Definition::BoostReferenceCollection m_BoostCollectionReference;  // 0x78
    GameCore::Definition::BuildingReferenceCollection m_BuildingCollectionReference;  // 0x90
    GameCore::Definition::DistrictReferenceCollection m_DistrictCollectionReference;  // 0xa8
    const GameCore::Definition::Unit * m_EmbarkUnitReference;  // 0xc0
    const GameCore::Definition::Era * m_EraReference;  // 0xc8
    GameCore::Definition::ImprovementReferenceCollection m_ImprovementCollection;  // 0xd0
    GameCore::Definition::Improvement_TourismReferenceCollection m_ImprovementTourismCollection;  // 0xe8
    GameCore::Definition::UnitReferenceCollection m_MandatoryObsoleteTechCollection;  // 0x100
    GameCore::Definition::UnitReferenceCollection m_ObsoleteTechCollection;  // 0x118
    GameCore::Definition::PolicyReferenceCollection m_PolicyCollection;  // 0x130
    GameCore::Definition::TechnologyPrereqReferenceCollection m_PrereqTechCollection;  // 0x148
    GameCore::Definition::ProjectReferenceCollection m_ProjectCollection;  // 0x160
    GameCore::Definition::UnitReferenceCollection m_UnitCollection;  // 0x178
};

} // namespace xp2::GameCore::Definition
