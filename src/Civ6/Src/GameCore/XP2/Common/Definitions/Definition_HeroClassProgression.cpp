#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClassProgression.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClassProgression.parts/HeroClassProgression.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class HeroClassProgressionHeroClassReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::HeroClassProgressionHeroClassReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2296ad0
    static const char * GetPropertySql();
    // XP2 declaration 0x2296b60
    static void AssignProperty(GameCore::Definition::HeroClassProgression * heroClassProgression, const GameCore::Definition::HeroClass * heroClassReference);
};

inline const char * HeroClassProgressionHeroClassReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from HeroClasses as T1 "
           "inner join HeroClassProgressions as T2 on T2.HeroClassType = T1.HeroClassType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void HeroClassProgressionHeroClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::HeroClassProgression * row, const GameCore::Definition::HeroClass * value) {
    row->SetHeroClassReference(value);
}

// Linux XP2 RVA 0x21fec90
HeroClassProgression * HeroClassProgressionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2239c50
    auto* row = new HeroClassProgression();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAbilityCharges(nullptr);
    } else {
        row->SetAbilityCharges(query->GetInt(1));
    }
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetCombatStrength(nullptr);
    } else {
        row->SetCombatStrength(query->GetInt(2));
    }
    row->SetEraType(query->GetText(3));
    row->SetHeroClassType(query->GetText(4));
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetRangedCombatStrength(nullptr);
    } else {
        row->SetRangedCombatStrength(query->GetInt(5));
    }
    return row;
}

// Linux XP2 RVA 0x21fee80
void ResolveReferences_HeroClassProgressionHeroClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::HeroClassProgressionCollection & rows, const GameCore::Definition::HeroClassCollection & targets) {
    HeroClassProgressionHeroClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fec10
void HeroClassProgression::SetEraType(const char * eraType) {
    if (eraType) {
        m_EraType = eraType;
        m_EraTypeHash = GameCore::Utilities::MakeHash(eraType);
    } else {
        m_EraType.Empty();
        m_EraTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fec50
void HeroClassProgression::SetHeroClassType(const char * heroClassType) {
    if (heroClassType) {
        m_HeroClassType = heroClassType;
        m_HeroClassTypeHash = GameCore::Utilities::MakeHash(heroClassType);
    } else {
        m_HeroClassType.Empty();
        m_HeroClassTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fee60
const char * HeroClassProgressionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from HeroClassProgressions";
}

// Linux XP2 RVA 0x21fee70
const char * HeroClassProgressionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AbilityCharges, CombatStrength, EraType, HeroClassType, RangedCombatStrength FROM "
           "HeroClassProgressions ORDER BY rowid";
}

} // namespace GameCore::Definition
