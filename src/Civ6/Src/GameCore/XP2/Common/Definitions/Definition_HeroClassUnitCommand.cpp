#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClassUnitCommand.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClassUnitCommand.parts/HeroClassUnitCommand.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.parts/UnitCommand.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class HeroClassUnitCommandHeroClassReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::HeroClassUnitCommandHeroClassReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2296b80
    static const char * GetPropertySql();
    // XP2 declaration 0x2296bc0
    static void AssignProperty(GameCore::Definition::HeroClassUnitCommand * heroClassUnitCommand, const GameCore::Definition::HeroClass * heroClassReference);
};

inline const char * HeroClassUnitCommandHeroClassReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from HeroClasses as T1 "
           "inner join HeroClassUnitCommands as T2 on T2.HeroClassType = T1.HeroClassType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void HeroClassUnitCommandHeroClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::HeroClassUnitCommand * row, const GameCore::Definition::HeroClass * value) {
    row->SetHeroClassReference(value);
}

class HeroClassUnitCommandUnitCommandReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::HeroClassUnitCommandUnitCommandReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2296be0
    static const char * GetPropertySql();
    // XP2 declaration 0x2296c40
    static void AssignProperty(GameCore::Definition::HeroClassUnitCommand * heroClassUnitCommand, const GameCore::Definition::UnitCommand * unitCommandReference);
};

inline const char * HeroClassUnitCommandUnitCommandReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitCommands as T1 "
           "inner join HeroClassUnitCommands as T2 on T2.UnitCommandType = T1.CommandType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void HeroClassUnitCommandUnitCommandReferencePropertyBuilder::AssignProperty(GameCore::Definition::HeroClassUnitCommand * row, const GameCore::Definition::UnitCommand * value) {
    row->SetUnitCommandReference(value);
}

// Linux XP2 RVA 0x21fef10
HeroClassUnitCommand * HeroClassUnitCommandCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2239e10
    auto* row = new HeroClassUnitCommand();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetHeroClassType(query->GetText(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetIsPassive(Optional<bool>(nullptr));
    } else {
        row->SetIsPassive(Optional<bool>(query->GetBool(2)));
    }
    row->SetUnitCommandType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x21ff040
void ResolveReferences_HeroClassUnitCommandHeroClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::HeroClassUnitCommandCollection & rows, const GameCore::Definition::HeroClassCollection & targets) {
    HeroClassUnitCommandHeroClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ff050
void ResolveReferences_HeroClassUnitCommandUnitCommandReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::HeroClassUnitCommandCollection & rows, const GameCore::Definition::UnitCommandCollection & targets) {
    HeroClassUnitCommandUnitCommandReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fee90
void HeroClassUnitCommand::SetHeroClassType(const char * heroClassType) {
    if (heroClassType) {
        m_HeroClassType = heroClassType;
        m_HeroClassTypeHash = GameCore::Utilities::MakeHash(heroClassType);
    } else {
        m_HeroClassType.Empty();
        m_HeroClassTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21feed0
void HeroClassUnitCommand::SetUnitCommandType(const char * unitCommandType) {
    if (unitCommandType) {
        m_UnitCommandType = unitCommandType;
        m_UnitCommandTypeHash = GameCore::Utilities::MakeHash(unitCommandType);
    } else {
        m_UnitCommandType.Empty();
        m_UnitCommandTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21ff020
const char * HeroClassUnitCommandCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from HeroClassUnitCommands";
}

// Linux XP2 RVA 0x21ff030
const char * HeroClassUnitCommandCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, HeroClassType, Passive, UnitCommandType FROM HeroClassUnitCommands ORDER BY rowid";
}

} // namespace GameCore::Definition
