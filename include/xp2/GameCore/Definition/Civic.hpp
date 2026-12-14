#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Civic : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x20363d0
    const GameCore::Definition::GovernmentReferenceCollection & GetGovernmentCollection() const;
    // XP2 declaration 0x2036490
    const GameCore::Definition::PolicyReferenceCollection & GetPolicyCollection() const;
    // XP2 declaration 0x21d55d0
    const GameCore::Definition::UnitReferenceCollection & GetUnitCollection() const;
    // XP2 declaration 0x21d5620
    const GameCore::Definition::BuildingReferenceCollection & GetBuildingCollectionReference() const;
    // XP2 declaration 0x21d5630
    const GameCore::Definition::DistrictReferenceCollection & GetDistrictCollectionReference() const;
    // XP2 declaration 0x21e3a50
    const char * GetName() const;
    // XP2 declaration 0x22799e0
    // XP2 declaration 0x2279ac0
    virtual ~Civic();
    // XP2 declaration 0x22880e0
    void SetBuildingCollectionReference(GameCore::Definition::BuildingReferenceCollection && buildingCollectionReference);
    // XP2 declaration 0x2288370
    void SetDistrictCollectionReference(GameCore::Definition::DistrictReferenceCollection && districtCollectionReference);
    // XP2 declaration 0x2288720
    void SetGovernmentCollection(GameCore::Definition::GovernmentReferenceCollection && governmentCollection);
    // XP2 declaration 0x2288aa0
    void SetImprovementTourismCollection(GameCore::Definition::Improvement_TourismReferenceCollection && improvementTourismCollection);
    // XP2 declaration 0x2288b60
    void SetMandatoryObsoleteCivicCollection(GameCore::Definition::UnitReferenceCollection && mandatoryObsoleteCivicCollection);
    // XP2 declaration 0x2288b90
    void SetObsoleteCivicCollection(GameCore::Definition::UnitReferenceCollection && obsoleteCivicCollection);
    // XP2 declaration 0x2288e20
    void SetPolicyCollection(GameCore::Definition::PolicyReferenceCollection && policyCollection);
    // XP2 declaration 0x2289520
    void SetStartingCivicCollection(GameCore::Definition::StartingCivicReferenceCollection && startingCivicCollection);
    // XP2 declaration 0x22895e0
    void SetUnitCollection(GameCore::Definition::UnitReferenceCollection && unitCollection);
    // XP2 declaration 0x231b270
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_CivicTypeHash;  // 0x18
    int32_t m_Cost;  // 0x1c
    xp2::Type<"GameCore::Optional<int>"> m_UITreeRow;  // 0x20
    String::Basic m_CivicType;  // 0x28
    String::Basic m_EraType;  // 0x30
    String::Basic m_Name;  // 0x38
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_AdvisorType;  // 0x40
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Description;  // 0x50
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_EmbarkUnitType;  // 0x60
    bool m_BarbarianFree;  // 0x70
    bool m_EmbarkAll;  // 0x70
    bool m_Repeatable;  // 0x70
    GameCore::Definition::BoostReferenceCollection m_BoostCollectionRef;  // 0x78
    GameCore::Definition::BuildingReferenceCollection m_BuildingCollectionReference;  // 0x90
    GameCore::Definition::DistrictReferenceCollection m_DistrictCollectionReference;  // 0xa8
    const GameCore::Definition::Era * m_EraReference;  // 0xc0
    GameCore::Definition::GovernmentReferenceCollection m_GovernmentCollection;  // 0xc8
    GameCore::Definition::Improvement_TourismReferenceCollection m_ImprovementTourismCollection;  // 0xe0
    GameCore::Definition::UnitReferenceCollection m_MandatoryObsoleteCivicCollection;  // 0xf8
    GameCore::Definition::UnitReferenceCollection m_ObsoleteCivicCollection;  // 0x110
    GameCore::Definition::PolicyReferenceCollection m_PolicyCollection;  // 0x128
    GameCore::Definition::CivicPrereqReferenceCollection m_PrereqCivicCollection;  // 0x140
    GameCore::Definition::StartingCivicReferenceCollection m_StartingCivicCollection;  // 0x158
    GameCore::Definition::UnitReferenceCollection m_UnitCollection;  // 0x170
};

} // namespace xp2::GameCore::Definition
