#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkHash.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWork.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_YieldChange.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class GreatWorkBuildingCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GreatWorkBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building> > {
public:
    // XP2 declaration 0x2296420
    static const char * GetPropertySql();
    // XP2 declaration 0x2296450
    static void AssignProperty(GameCore::Definition::GreatWork * greatWork, GameCore::Definition::BuildingReferenceCollection && buildingCollection);
};

inline const char * GreatWorkBuildingCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Building_GreatWorks as T2 on T2.BuildingType = T1.BuildingType "
           "inner join GreatWorkSlotTypes as T3 on T3.GreatWorkSlotType = T2.GreatWorkSlotType "
           "inner join GreatWork_ValidSubTypes as T4 on T4.GreatWorkSlotType = T3.GreatWorkSlotType "
           "inner join GreatWorkObjectTypes as T5 on T5.GreatWorkObjectType = T4.GreatWorkObjectType "
           "inner join GreatWorks as T6 on T6.GreatWorkObjectType = T5.GreatWorkObjectType "
           "where T6.rowid = ? ORDER BY T1.rowid ASC";
}

inline void GreatWorkBuildingCollectionPropertyBuilder::AssignProperty(GreatWork * greatWork, BuildingReferenceCollection && buildingCollection) {
    greatWork->SetBuildingCollection(std::move(buildingCollection));
}

class GreatWorkEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatWorkEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2296470
    static const char * GetPropertySql();
    // XP2 declaration 0x2296480
    static void AssignProperty(GameCore::Definition::GreatWork * greatWork, const GameCore::Definition::Era * eraReference);
};

inline const char * GreatWorkEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join GreatWorks as T2 on T2.EraType = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void GreatWorkEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatWork * row, const GameCore::Definition::Era * value) {
    row->SetEraReference(value);
}

class GreatWorkGreatPersonReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatWorkGreatPersonReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22964a0
    static const char * GetPropertySql();
    // XP2 declaration 0x22964b0
    static void AssignProperty(GameCore::Definition::GreatWork * greatWork, const GameCore::Definition::GreatPersonIndividual * greatPersonReference);
};

inline const char * GreatWorkGreatPersonReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GreatPersonIndividuals as T1 "
           "inner join GreatWorks as T2 on T2.GreatPersonIndividualType = T1.GreatPersonIndividualType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void GreatWorkGreatPersonReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatWork * row, const GameCore::Definition::GreatPersonIndividual * value) {
    row->SetGreatPersonReference(value);
}

class GreatWorkGreatWorkObjectReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatWorkGreatWorkObjectReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22964d0
    static const char * GetPropertySql();
    // XP2 declaration 0x22964e0
    static void AssignProperty(GameCore::Definition::GreatWork * greatWork, const GameCore::Definition::GreatWorkObjectType * greatWorkObjectReference);
};

inline const char * GreatWorkGreatWorkObjectReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GreatWorkObjectTypes as T1 "
           "inner join GreatWorks as T2 on T2.GreatWorkObjectType = T1.GreatWorkObjectType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void GreatWorkGreatWorkObjectReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatWork * row, const GameCore::Definition::GreatWorkObjectType * value) {
    row->SetGreatWorkObjectReference(value);
}

class GreatWorkYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GreatWorkYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork_YieldChange> > {
public:
    // XP2 declaration 0x2296500
    static const char * GetPropertySql();
    // XP2 declaration 0x2296590
    static void AssignProperty(GameCore::Definition::GreatWork * greatWork, GameCore::Definition::GreatWork_YieldChangeReferenceCollection && yieldChanges);
};

inline const char * GreatWorkYieldChangesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GreatWork_YieldChanges as T1 "
           "inner join GreatWorks as T2 on T2.GreatWorkType = T1.GreatWorkType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void GreatWorkYieldChangesPropertyBuilder::AssignProperty(GreatWork * greatWork, GreatWork_YieldChangeReferenceCollection && yieldChanges) {
    greatWork->SetYieldChanges(std::move(yieldChanges));
}

// Linux XP2 RVA 0x21fd440
void GreatWork::SetAudio(const char * audio) {
    if (audio) m_Audio = audio;
    else m_Audio.Clear();
}

// Linux XP2 RVA 0x21fd4a0
void GreatWork::SetEraType(const char * eraType) {
    if (eraType) m_EraType = eraType;
    else m_EraType.Clear();
}

// Linux XP2 RVA 0x21fd500
void GreatWork::SetGreatPersonIndividualType(const char * greatPersonIndividualType) {
    if (greatPersonIndividualType) m_GreatPersonIndividualType = greatPersonIndividualType;
    else m_GreatPersonIndividualType.Clear();
}

// Linux XP2 RVA 0x21fd5e0
void GreatWork::SetImage(const char * image) {
    if (image) m_Image = image;
    else m_Image.Clear();
}

// Linux XP2 RVA 0x21fd660
void GreatWork::SetQuote(const char * quote) {
    if (quote) m_Quote = quote;
    else m_Quote.Clear();
}

// Linux XP2 RVA 0x2869c90
const char * GreatWork::GetGreatPersonIndividualType() const { return m_GreatPersonIndividualType.IsValid() ? m_GreatPersonIndividualType.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x21fd6c0
GameCore::Definition::GreatWork * GreatWorkCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2238860
    auto* row = new GreatWork();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAudio(nullptr);
    } else {
        row->SetAudio(query->GetText(1));
    }
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetEraType(nullptr);
    } else {
        row->SetEraType(query->GetText(2));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetGreatPersonIndividualType(nullptr);
    } else {
        row->SetGreatPersonIndividualType(query->GetText(3));
    }
    row->SetGreatWorkObjectType(query->GetText(4));
    row->SetGreatWorkType(query->GetText(5));
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetImage(nullptr);
    } else {
        row->SetImage(query->GetText(6));
    }
    row->SetName(query->GetText(7));
    if (query->ColumnType(8) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetQuote(nullptr);
    } else {
        row->SetQuote(query->GetText(8));
    }
    row->SetTourism(query->GetInt(9));
    return row;
}

// Linux XP2 RVA 0x21fd910
void ResolveReferences_GreatWorkBuildingCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatWorkCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    GreatWorkBuildingCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fd920
void ResolveReferences_GreatWorkEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatWorkCollection & rows, const GameCore::Definition::EraCollection & targets) {
    GreatWorkEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fd930
void ResolveReferences_GreatWorkGreatPersonReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatWorkCollection & rows, const GameCore::Definition::GreatPersonIndividualCollection & targets) {
    GreatWorkGreatPersonReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fd940
void ResolveReferences_GreatWorkGreatWorkObjectReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatWorkCollection & rows, const GameCore::Definition::GreatWorkObjectTypeCollection & targets) {
    GreatWorkGreatWorkObjectReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fd950
void ResolveReferences_GreatWorkYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatWorkCollection & rows, const GameCore::Definition::GreatWork_YieldChangeCollection & targets) {
    GreatWorkYieldChangesPropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWork.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fd560
void GreatWork::SetGreatWorkObjectType(const char * greatWorkObjectType) {
    if (greatWorkObjectType) {
        m_GreatWorkObjectType = greatWorkObjectType;
        m_GreatWorkObjectTypeHash = GameCore::Utilities::MakeHash(greatWorkObjectType);
    } else {
        m_GreatWorkObjectType.Empty();
        m_GreatWorkObjectTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fd5a0
void GreatWork::SetGreatWorkType(const char * greatWorkType) {
    if (greatWorkType) {
        m_GreatWorkType = greatWorkType;
        m_GreatWorkTypeHash = GameCore::Utilities::MakeHash(greatWorkType);
    } else {
        m_GreatWorkType.Empty();
        m_GreatWorkTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fd640
void GreatWork::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x21fd8f0
const char * GreatWorkCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GreatWorks";
}

// Linux XP2 RVA 0x21fd900
const char * GreatWorkCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Audio, EraType, GreatPersonIndividualType, GreatWorkObjectType, GreatWorkType, Image, "
           "Name, Quote, Tourism FROM GreatWorks ORDER BY rowid";
}

} // namespace GameCore::Definition
