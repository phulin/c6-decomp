#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TraitModifier.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class TraitModifierCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TraitModifierCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TraitModifier> > {
public:
    // XP2 declaration 0x2323300
    static const char * GetPropertySql();
    // XP2 declaration 0x2323390
    static void AssignProperty(GameCore::Definition::Trait * trait, GameCore::Definition::TraitModifierReferenceCollection && modifierCollection);
};

inline const char * TraitModifierCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from TraitModifiers as T1 "
           "inner join Traits as T2 on T2.TraitType = T1.TraitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void TraitModifierCollectionPropertyBuilder::AssignProperty(Trait * trait, TraitModifierReferenceCollection && modifierCollection) {
    trait->SetModifierCollection(std::move(modifierCollection));
}

// Linux XP2 RVA 0x221a140
void Trait::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x221a1a0
void Trait::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Clear();
}

// Linux XP2 RVA 0x231ea90
const char * Trait::GetTypeName() const {
    return m_TraitType.c_str();
}

// Linux XP2 RVA 0x2915680
const TraitModifierReferenceCollection & Trait::GetModifierCollection() const {
    return m_ModifierCollection;
}

// Linux XP2 RVA 0x221a240
GameCore::Definition::Trait * TraitCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2272960
    auto* row = new Trait();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(1));
    }
    row->SetIsInternalOnly(query->GetBool(2));
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetName(nullptr);
    } else {
        row->SetName(query->GetText(3));
    }
    row->SetTraitType(query->GetText(4));
    return row;
}

// Linux XP2 RVA 0x2211de0
void ResolveReferences_TraitModifierCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::TraitCollection & rows, const GameCore::Definition::TraitModifierCollection & targets) {
    TraitModifierCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.parts/Trait.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221a200
void Trait::SetTraitType(const char * traitType) {
    if (traitType) {
        m_TraitType = traitType;
        m_TraitTypeHash = GameCore::Utilities::MakeHash(traitType);
    } else {
        m_TraitType.Empty();
        m_TraitTypeHash = 0;
    }
}

// Linux XP2 RVA 0x221a360
const char * TraitCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Traits";
}

// Linux XP2 RVA 0x221a370
const char * TraitCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, InternalOnly, Name, TraitType FROM Traits ORDER BY rowid";
}

} // namespace GameCore::Definition
