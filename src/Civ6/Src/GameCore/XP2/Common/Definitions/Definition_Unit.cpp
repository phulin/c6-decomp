#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPromotionClassReference.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitUpgrade.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BonusMinorStartingUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCapture.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MajorStartingUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class UnitAiInfoCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitAiInfoCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo> > {
public:
    // XP2 declaration 0x2323860
    static const char * GetPropertySql();
    // XP2 declaration 0x23238f0
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitAiInfoReferenceCollection && aiInfoCollection);
};

inline const char * UnitAiInfoCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitAiInfos as T1 "
           "inner join Units as T2 on T2.UnitType = T1.UnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void UnitAiInfoCollectionPropertyBuilder::AssignProperty(Unit * unit, UnitAiInfoReferenceCollection && aiInfoCollection) {
    unit->SetAiInfoCollection(std::move(aiInfoCollection));
}

class UnitBaseUnitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitBaseUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade> > {
public:
    // XP2 declaration 0x2323be0
    static const char * GetPropertySql();
    // XP2 declaration 0x2323c70
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitUpgradeReferenceCollection && baseUnitCollection);
};

inline const char * UnitBaseUnitCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitUpgrades as T1 "
           "inner join Units as T2 on T2.UnitType = T1.UpgradeUnit "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void UnitBaseUnitCollectionPropertyBuilder::AssignProperty(Unit * unit, UnitUpgradeReferenceCollection && baseUnitCollection) {
    unit->SetBaseUnitCollection(std::move(baseUnitCollection));
}

class UnitBonusMinorStartingUnitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitBonusMinorStartingUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit> > {
public:
    // XP2 declaration 0x2323f60
    static const char * GetPropertySql();
    // XP2 declaration 0x2323f70
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::BonusMinorStartingUnitReferenceCollection && bonusMinorStartingUnitCollection);
};

inline const char * UnitBonusMinorStartingUnitCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BonusMinorStartingUnits as T1 "
           "inner join Units as T2 on T2.UnitType = T1.Unit "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void UnitBonusMinorStartingUnitCollectionPropertyBuilder::AssignProperty(Unit * unit, BonusMinorStartingUnitReferenceCollection && bonusMinorStartingUnitCollection) {
    unit->SetBonusMinorStartingUnitCollection(std::move(bonusMinorStartingUnitCollection));
}

class UnitCaptureCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitCaptureCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitCapture> > {
public:
    // XP2 declaration 0x2323f90
    static const char * GetPropertySql();
    // XP2 declaration 0x2324020
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitCaptureReferenceCollection && captureCollection);
};

inline const char * UnitCaptureCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitCaptures as T1 "
           "inner join Units as T2 on T2.UnitType = T1.CapturedUnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void UnitCaptureCollectionPropertyBuilder::AssignProperty(Unit * unit, UnitCaptureReferenceCollection && captureCollection) {
    unit->SetCaptureCollection(std::move(captureCollection));
}

class UnitMajorStartingUnitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitMajorStartingUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit> > {
public:
    // XP2 declaration 0x2324310
    static const char * GetPropertySql();
    // XP2 declaration 0x2324320
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::MajorStartingUnitReferenceCollection && majorStartingUnitCollection);
};

inline const char * UnitMajorStartingUnitCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from MajorStartingUnits as T1 "
           "inner join Units as T2 on T2.UnitType = T1.Unit "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void UnitMajorStartingUnitCollectionPropertyBuilder::AssignProperty(Unit * unit, MajorStartingUnitReferenceCollection && majorStartingUnitCollection) {
    unit->SetMajorStartingUnitCollection(std::move(majorStartingUnitCollection));
}

class UnitMandatoryObsoleteCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitMandatoryObsoleteCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324340
    static const char * GetPropertySql();
    // XP2 declaration 0x2324350
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Civic * mandatoryObsoleteCivicReference);
};

inline const char * UnitMandatoryObsoleteCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join Units as T2 on T2.MandatoryObsoleteCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void UnitMandatoryObsoleteCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * row, const GameCore::Definition::Civic * value) {
    row->SetMandatoryObsoleteCivicReference(value);
}

class UnitMandatoryObsoleteTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitMandatoryObsoleteTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324370
    static const char * GetPropertySql();
    // XP2 declaration 0x2324380
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Technology * mandatoryObsoleteTechReference);
};

inline const char * UnitMandatoryObsoleteTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Units as T2 on T2.MandatoryObsoleteTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void UnitMandatoryObsoleteTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * row, const GameCore::Definition::Technology * value) {
    row->SetMandatoryObsoleteTechReference(value);
}

class UnitObsoleteCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitObsoleteCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23243a0
    static const char * GetPropertySql();
    // XP2 declaration 0x23243b0
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Civic * obsoleteCivicReference);
};

inline const char * UnitObsoleteCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join Units as T2 on T2.ObsoleteCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void UnitObsoleteCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * row, const GameCore::Definition::Civic * value) {
    row->SetObsoleteCivicReference(value);
}

class UnitObsoleteTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitObsoleteTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23243d0
    static const char * GetPropertySql();
    // XP2 declaration 0x23243e0
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Technology * obsoleteTechReference);
};

inline const char * UnitObsoleteTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Units as T2 on T2.ObsoleteTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void UnitObsoleteTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * row, const GameCore::Definition::Technology * value) {
    row->SetObsoleteTechReference(value);
}

class UnitPrereqBuildingCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitPrereqBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building> > {
public:
    // XP2 declaration 0x2324400
    static const char * GetPropertySql();
    // XP2 declaration 0x2324410
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::BuildingReferenceCollection && prereqBuildingCollection);
};

inline const char * UnitPrereqBuildingCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Unit_BuildingPrereqs as T2 on T2.PrereqBuilding = T1.BuildingType "
           "inner join Units as T3 on T3.UnitType = T2.Unit "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void UnitPrereqBuildingCollectionPropertyBuilder::AssignProperty(Unit * unit, BuildingReferenceCollection && prereqBuildingCollection) {
    unit->SetPrereqBuildingCollection(std::move(prereqBuildingCollection));
}

class UnitPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324430
    static const char * GetPropertySql();
    // XP2 declaration 0x2324440
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Civic * prereqCivicReference);
};

inline const char * UnitPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join Units as T2 on T2.PrereqCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void UnitPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * row, const GameCore::Definition::Civic * value) {
    row->SetPrereqCivicReference(value);
}

class UnitPrereqDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPrereqDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324460
    static const char * GetPropertySql();
    // XP2 declaration 0x2324470
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::District * prereqDistrictReference);
};

inline const char * UnitPrereqDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join Units as T2 on T2.PrereqDistrict = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void UnitPrereqDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * row, const GameCore::Definition::District * value) {
    row->SetPrereqDistrictReference(value);
}

class UnitPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324490
    static const char * GetPropertySql();
    // XP2 declaration 0x23244a0
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Technology * prereqTechReference);
};

inline const char * UnitPrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Units as T2 on T2.PrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void UnitPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * row, const GameCore::Definition::Technology * value) {
    row->SetPrereqTechReference(value);
}

class UnitPromotionClassReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPromotionClassReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23244c0
    static const char * GetPropertySql();
    // XP2 declaration 0x23244d0
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::UnitPromotionClass * promotionClassReference);
};

inline const char * UnitPromotionClassReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitPromotionClasses as T1 "
           "inner join Units as T2 on T2.PromotionClass = T1.PromotionClassType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void UnitPromotionClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * row, const GameCore::Definition::UnitPromotionClass * value) {
    row->SetPromotionClassReference(value);
}

class UnitPseudoYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPseudoYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23244f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2324500
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::PseudoYield * pseudoYieldReference);
};

inline const char * UnitPseudoYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from PseudoYields as T1 "
           "inner join Units as T2 on T2.PseudoYieldType = T1.PseudoYieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void UnitPseudoYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * row, const GameCore::Definition::PseudoYield * value) {
    row->SetPseudoYieldReference(value);
}

class UnitReplacedByCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitReplacedByCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace> > {
public:
    // XP2 declaration 0x2324520
    static const char * GetPropertySql();
    // XP2 declaration 0x23245b0
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitReplaceReferenceCollection && replacedByCollection);
};

inline const char * UnitReplacedByCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitReplaces as T1 "
           "inner join Units as T2 on T2.UnitType = T1.ReplacesUnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void UnitReplacedByCollectionPropertyBuilder::AssignProperty(Unit * unit, UnitReplaceReferenceCollection && replacedByCollection) {
    unit->SetReplacedByCollection(std::move(replacedByCollection));
}

class UnitReplacesCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitReplacesCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace> > {
public:
    // XP2 declaration 0x23248a0
    static const char * GetPropertySql();
    // XP2 declaration 0x23248b0
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitReplaceReferenceCollection && replacesCollection);
};

inline const char * UnitReplacesCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitReplaces as T1 "
           "inner join Units as T2 on T2.UnitType = T1.CivUniqueUnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void UnitReplacesCollectionPropertyBuilder::AssignProperty(Unit * unit, UnitReplaceReferenceCollection && replacesCollection) {
    unit->SetReplacesCollection(std::move(replacesCollection));
}

class UnitStrategicResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitStrategicResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23248d0
    static const char * GetPropertySql();
    // XP2 declaration 0x23248e0
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Resource * strategicResourceReference);
};

inline const char * UnitStrategicResourceReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resources as T1 "
           "inner join Units as T2 on T2.StrategicResource = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void UnitStrategicResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * row, const GameCore::Definition::Resource * value) {
    row->SetStrategicResourceReference(value);
}

class UnitTraitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitTraitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324900
    static const char * GetPropertySql();
    // XP2 declaration 0x2324910
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Trait * traitReference);
};

inline const char * UnitTraitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Traits as T1 "
           "inner join Units as T2 on T2.TraitType = T1.TraitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void UnitTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * row, const GameCore::Definition::Trait * value) {
    row->SetTraitReference(value);
}

class UnitUpgradeUnitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitUpgradeUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade> > {
public:
    // XP2 declaration 0x2324930
    static const char * GetPropertySql();
    // XP2 declaration 0x2324940
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitUpgradeReferenceCollection && upgradeUnitCollection);
};

inline const char * UnitUpgradeUnitCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitUpgrades as T1 "
           "inner join Units as T2 on T2.UnitType = T1.Unit "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void UnitUpgradeUnitCollectionPropertyBuilder::AssignProperty(Unit * unit, UnitUpgradeReferenceCollection && upgradeUnitCollection) {
    unit->SetUpgradeUnitCollection(std::move(upgradeUnitCollection));
}

class UnitYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324960
    static const char * GetPropertySql();
    // XP2 declaration 0x2324970
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Yield * yieldReference);
};

inline const char * UnitYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Units as T2 on T2.PurchaseYield = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void UnitYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * row, const GameCore::Definition::Yield * value) {
    row->SetYieldReference(value);
}

// Linux XP2 RVA 0x221af40
void Unit::SetAdvisorType(const char * advisorType) {
    if (advisorType) m_AdvisorType = advisorType;
    else m_AdvisorType.Clear();
}

// Linux XP2 RVA 0x221aff0
void Unit::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x221b060
void Unit::SetDomain(const char * domain) {
    if (domain) {
        m_Domain = domain;
        m_DomainHash = GameCore::Utilities::MakeHash(domain);
    } else {
        m_Domain.Empty();
        m_DomainHash = 0;
    }
}

// Linux XP2 RVA 0x221b0a0
void Unit::SetFlavor(const char * flavor) {
    if (flavor) m_Flavor = flavor;
    else m_Flavor.Clear();
}

// Linux XP2 RVA 0x221b110
void Unit::SetFormationClass(const char * formationClass) {
    if (formationClass) {
        m_FormationClass = formationClass;
        m_FormationClassHash = GameCore::Utilities::MakeHash(formationClass);
    } else {
        m_FormationClass.Empty();
        m_FormationClassHash = 0;
    }
}

// Linux XP2 RVA 0x221b150
void Unit::SetLeaderType(const char * leaderType) {
    if (leaderType) m_LeaderType = leaderType;
    else m_LeaderType.Clear();
}

// Linux XP2 RVA 0x221b1c0
void Unit::SetMandatoryObsoleteCivic(const char * mandatoryObsoleteCivic) {
    if (mandatoryObsoleteCivic) m_MandatoryObsoleteCivic = mandatoryObsoleteCivic;
    else m_MandatoryObsoleteCivic.Clear();
}

// Linux XP2 RVA 0x221b230
void Unit::SetMandatoryObsoleteTech(const char * mandatoryObsoleteTech) {
    if (mandatoryObsoleteTech) m_MandatoryObsoleteTech = mandatoryObsoleteTech;
    else m_MandatoryObsoleteTech.Clear();
}

// Linux XP2 RVA 0x221b2c0
void Unit::SetObsoleteCivic(const char * obsoleteCivic) {
    if (obsoleteCivic) m_ObsoleteCivic = obsoleteCivic;
    else m_ObsoleteCivic.Clear();
}

// Linux XP2 RVA 0x221b330
void Unit::SetObsoleteTech(const char * obsoleteTech) {
    if (obsoleteTech) m_ObsoleteTech = obsoleteTech;
    else m_ObsoleteTech.Clear();
}

// Linux XP2 RVA 0x221b3a0
void Unit::SetPrereqCivic(const char * prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.Clear();
}

// Linux XP2 RVA 0x221b410
void Unit::SetPrereqDistrict(const char * prereqDistrict) {
    if (prereqDistrict) m_PrereqDistrict = prereqDistrict;
    else m_PrereqDistrict.Clear();
}

// Linux XP2 RVA 0x221b480
void Unit::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x221b4f0
void Unit::SetPromotionClass(const char * promotionClass) {
    if (promotionClass) {
        m_PromotionClass = promotionClass;
        m_PromotionClassHash = GameCore::Utilities::MakeHash(promotionClass);
    } else {
        m_PromotionClass.Clear();
        m_PromotionClassHash = 0;
    }
}

// Linux XP2 RVA 0x221b570
void Unit::SetPseudoYieldType(const char * pseudoYieldType) {
    if (pseudoYieldType) m_PseudoYieldType = pseudoYieldType;
    else m_PseudoYieldType.Clear();
}

// Linux XP2 RVA 0x221b5e0
void Unit::SetPurchaseYield(const char * purchaseYield) {
    if (purchaseYield) {
        m_PurchaseYield = purchaseYield;
        m_PurchaseYieldHash = GameCore::Utilities::MakeHash(purchaseYield);
    } else {
        m_PurchaseYield.Clear();
        m_PurchaseYieldHash = 0;
    }
}

// Linux XP2 RVA 0x221b660
void Unit::SetStrategicResource(const char * strategicResource) {
    if (strategicResource) m_StrategicResource = strategicResource;
    else m_StrategicResource.Clear();
}

// Linux XP2 RVA 0x221b6d0
void Unit::SetTraitType(const char * traitType) {
    if (traitType) m_TraitType = traitType;
    else m_TraitType.Clear();
}

// Linux XP2 RVA 0x221b740
void Unit::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
        m_UnitTypeHash = GameCore::Utilities::MakeHash(unitType);
    } else {
        m_UnitType.Empty();
        m_UnitTypeHash = 0;
    }
}

// Linux XP2 RVA 0x29c75d0
const char * Unit::GetTraitType() const {
    return m_TraitType.IsValid() ? m_TraitType.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x22811d0
// Linux XP2 RVA 0x2281360

// Linux XP2 RVA 0x221b780
Unit * UnitCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2273330
    auto* row = new Unit();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAdvisorType(nullptr);
    } else {
        row->SetAdvisorType(query->GetText(1));
    }
    row->SetAirSlots(query->GetInt(2));
    row->SetIsAllowBarbarians(query->GetBool(3));
    row->SetAntiAirCombat(query->GetInt(4));
    row->SetBaseMoves(query->GetInt(5));
    row->SetBaseSightRange(query->GetInt(6));
    row->SetBombard(query->GetInt(7));
    row->SetBuildCharges(query->GetInt(8));
    row->SetIsCanCapture(query->GetBool(9));
    row->SetIsCanEarnExperience(query->GetBool(10));
    row->SetIsCanRetreatWhenCaptured(query->GetBool(11));
    row->SetIsCanTargetAir(query->GetBool(12));
    row->SetIsCanTrain(query->GetBool(13));
    row->SetCombat(query->GetInt(14));
    row->SetCost(query->GetInt(15));
    row->SetCostProgressionModel(query->GetText(16));
    row->SetCostProgressionParam1(query->GetInt(17));
    if (query->ColumnType(18) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(18));
    }
    row->SetDisasterCharges(query->GetInt(19));
    row->SetDomain(query->GetText(20));
    row->SetIsEnabledByReligion(query->GetBool(21));
    row->SetIsEvangelizeBelief(query->GetBool(22));
    row->SetIsExtractsArtifacts(query->GetBool(23));
    if (query->ColumnType(24) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetFlavor(nullptr);
    } else {
        row->SetFlavor(query->GetText(24));
    }
    row->SetFormationClass(query->GetText(25));
    row->SetIsFoundCity(query->GetBool(26));
    row->SetIsFoundReligion(query->GetBool(27));
    row->SetIsIgnoreMoves(query->GetBool(28));
    row->SetIsImmediatelyName(query->GetBool(29));
    row->SetInitialLevel(query->GetInt(30));
    row->SetIsLaunchInquisition(query->GetBool(31));
    if (query->ColumnType(32) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetLeaderType(nullptr);
    } else {
        row->SetLeaderType(query->GetText(32));
    }
    row->SetMaintenance(query->GetInt(33));
    row->SetIsMakeTradeRoute(query->GetBool(34));
    if (query->ColumnType(35) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMandatoryObsoleteCivic(nullptr);
    } else {
        row->SetMandatoryObsoleteCivic(query->GetText(35));
    }
    if (query->ColumnType(36) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMandatoryObsoleteTech(nullptr);
    } else {
        row->SetMandatoryObsoleteTech(query->GetText(36));
    }
    row->SetIsMustPurchase(query->GetBool(37));
    row->SetName(query->GetText(38));
    row->SetNumRandomChoices(query->GetInt(39));
    if (query->ColumnType(40) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetObsoleteCivic(nullptr);
    } else {
        row->SetObsoleteCivic(query->GetText(40));
    }
    if (query->ColumnType(41) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetObsoleteTech(nullptr);
    } else {
        row->SetObsoleteTech(query->GetText(41));
    }
    row->SetParkCharges(query->GetInt(42));
    if (query->ColumnType(43) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPopulationCost(Optional<int>(nullptr));
    } else {
        row->SetPopulationCost(Optional<int>(query->GetInt(43)));
    }
    if (query->ColumnType(44) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqCivic(nullptr);
    } else {
        row->SetPrereqCivic(query->GetText(44));
    }
    if (query->ColumnType(45) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqDistrict(nullptr);
    } else {
        row->SetPrereqDistrict(query->GetText(45));
    }
    if (query->ColumnType(46) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqPopulation(Optional<int>(nullptr));
    } else {
        row->SetPrereqPopulation(Optional<int>(query->GetInt(46)));
    }
    if (query->ColumnType(47) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqTech(nullptr);
    } else {
        row->SetPrereqTech(query->GetText(47));
    }
    if (query->ColumnType(48) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPromotionClass(nullptr);
    } else {
        row->SetPromotionClass(query->GetText(48));
    }
    if (query->ColumnType(49) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPseudoYieldType(nullptr);
    } else {
        row->SetPseudoYieldType(query->GetText(49));
    }
    if (query->ColumnType(50) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPurchaseYield(nullptr);
    } else {
        row->SetPurchaseYield(query->GetText(50));
    }
    row->SetRange(query->GetInt(51));
    row->SetRangedCombat(query->GetInt(52));
    row->SetReligionEvictPercent(query->GetInt(53));
    row->SetReligiousHealCharges(query->GetInt(54));
    row->SetReligiousStrength(query->GetInt(55));
    row->SetIsRequiresInquisition(query->GetBool(56));
    row->SetSpreadCharges(query->GetInt(57));
    row->SetIsSpy(query->GetBool(58));
    row->SetIsStackable(query->GetBool(59));
    if (query->ColumnType(60) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetStrategicResource(nullptr);
    } else {
        row->SetStrategicResource(query->GetText(60));
    }
    row->SetIsTeamVisibility(query->GetBool(61));
    row->SetIsTrackReligion(query->GetBool(62));
    if (query->ColumnType(63) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTraitType(nullptr);
    } else {
        row->SetTraitType(query->GetText(63));
    }
    row->SetUnitType(query->GetText(64));
    row->SetIsUseMaxMeleeTrainedStrength(query->GetBool(65));
    row->SetIsWMDCapable(query->GetBool(66));
    row->SetIsZoneOfControl(query->GetBool(67));
    return row;
}

// Linux XP2 RVA 0x2211e30
void ResolveReferences_UnitAiInfoCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::UnitAiInfoCollection & targets) {
    UnitAiInfoCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211e40
void ResolveReferences_UnitBaseUnitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::UnitUpgradeCollection & targets) {
    UnitBaseUnitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211e50
void ResolveReferences_UnitBonusMinorStartingUnitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::BonusMinorStartingUnitCollection & targets) {
    UnitBonusMinorStartingUnitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211e60
void ResolveReferences_UnitCaptureCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::UnitCaptureCollection & targets) {
    UnitCaptureCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211e70
void ResolveReferences_UnitMajorStartingUnitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::MajorStartingUnitCollection & targets) {
    UnitMajorStartingUnitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211e80
void ResolveReferences_UnitMandatoryObsoleteCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    UnitMandatoryObsoleteCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211e90
void ResolveReferences_UnitMandatoryObsoleteTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    UnitMandatoryObsoleteTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211ea0
void ResolveReferences_UnitObsoleteCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    UnitObsoleteCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211eb0
void ResolveReferences_UnitObsoleteTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    UnitObsoleteTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211ec0
void ResolveReferences_UnitPrereqBuildingCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    UnitPrereqBuildingCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211ed0
void ResolveReferences_UnitPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    UnitPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211ee0
void ResolveReferences_UnitPrereqDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    UnitPrereqDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211ef0
void ResolveReferences_UnitPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    UnitPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211f00
void ResolveReferences_UnitPromotionClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::UnitPromotionClassCollection & targets) {
    UnitPromotionClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211f10
void ResolveReferences_UnitPseudoYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::PseudoYieldCollection & targets) {
    UnitPseudoYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211f20
void ResolveReferences_UnitReplacedByCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::UnitReplaceCollection & targets) {
    UnitReplacedByCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211f30
void ResolveReferences_UnitReplacesCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::UnitReplaceCollection & targets) {
    UnitReplacesCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211f40
void ResolveReferences_UnitStrategicResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    UnitStrategicResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211f50
void ResolveReferences_UnitTraitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::TraitCollection & targets) {
    UnitTraitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211f60
void ResolveReferences_UnitUpgradeUnitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::UnitUpgradeCollection & targets) {
    UnitUpgradeUnitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211f70
void ResolveReferences_UnitYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    UnitYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221afb0
void Unit::SetCostProgressionModel(const char * costProgressionModel) {
    if (costProgressionModel) {
        m_CostProgressionModel = costProgressionModel;
        m_CostProgressionModelHash = GameCore::Utilities::MakeHash(costProgressionModel);
    } else {
        m_CostProgressionModel.Empty();
        m_CostProgressionModelHash = 0;
    }
}

// Linux XP2 RVA 0x221b2a0
void Unit::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x221c180
const char * UnitCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Units";
}

// Linux XP2 RVA 0x221c190
const char * UnitCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AdvisorType, AirSlots, AllowBarbarians, AntiAirCombat, BaseMoves, BaseSightRange, "
           "Bombard, BuildCharges, CanCapture, CanEarnExperience, CanRetreatWhenCaptured, CanTargetAir, "
           "CanTrain, Combat, Cost, CostProgressionModel, CostProgressionParam1, Description, DisasterCharges, "
           "Domain, EnabledByReligion, EvangelizeBelief, ExtractsArtifacts, Flavor, FormationClass, FoundCity, "
           "FoundReligion, IgnoreMoves, ImmediatelyName, InitialLevel, LaunchInquisition, LeaderType, "
           "Maintenance, MakeTradeRoute, MandatoryObsoleteCivic, MandatoryObsoleteTech, MustPurchase, Name, "
           "NumRandomChoices, ObsoleteCivic, ObsoleteTech, ParkCharges, PopulationCost, PrereqCivic, "
           "PrereqDistrict, PrereqPopulation, PrereqTech, PromotionClass, PseudoYieldType, PurchaseYield, Range,"
           " RangedCombat, ReligionEvictPercent, ReligiousHealCharges, ReligiousStrength, RequiresInquisition, "
           "SpreadCharges, Spy, Stackable, StrategicResource, TeamVisibility, TrackReligion, TraitType, "
           "UnitType, UseMaxMeleeTrainedStrength, WMDCapable, ZoneOfControl FROM Units ORDER BY rowid";
}

} // namespace GameCore::Definition
