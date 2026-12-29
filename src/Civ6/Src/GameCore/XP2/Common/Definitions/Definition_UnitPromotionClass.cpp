#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClass.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/UnitPromotionClass.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "au/GameCore/Definition/UnitPromotionClassCollectionBuilder.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
#include "au/GameCore/Definition/UnitPromotionClassPromotionCollectionPropertyBuilder.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "au/GameCore/Definition/UnitPromotionClassUnitCollectionPropertyBuilder.cpp.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class UnitPromotionClassPromotionCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitPromotionClassPromotionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotion> > {
public:
    // XP2 declaration 0x23252a0
    static const char * GetPropertySql();
    // XP2 declaration 0x2325330
    static void AssignProperty(GameCore::Definition::UnitPromotionClass * unitPromotionClass, GameCore::Definition::UnitPromotionReferenceCollection && promotionCollection);
};

inline const char * UnitPromotionClassPromotionCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitPromotions as T1 "
           "inner join UnitPromotionClasses as T2 on T2.PromotionClassType = T1.PromotionClass "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void UnitPromotionClassPromotionCollectionPropertyBuilder::AssignProperty(UnitPromotionClass * unitPromotionClass, UnitPromotionReferenceCollection && promotionCollection) {
    unitPromotionClass->SetPromotionCollection(std::move(promotionCollection));
}

class UnitPromotionClassUnitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitPromotionClassUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> > {
public:
    // XP2 declaration 0x2325610
    static const char * GetPropertySql();
    // XP2 declaration 0x2325620
    static void AssignProperty(GameCore::Definition::UnitPromotionClass * unitPromotionClass, GameCore::Definition::UnitReferenceCollection && unitCollection);
};

inline const char * UnitPromotionClassUnitCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join UnitPromotionClasses as T2 on T2.PromotionClassType = T1.PromotionClass "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void UnitPromotionClassUnitCollectionPropertyBuilder::AssignProperty(UnitPromotionClass * unitPromotionClass, UnitReferenceCollection && unitCollection) {
    unitPromotionClass->SetUnitCollection(std::move(unitCollection));
}

// Linux XP2 RVA 0x221dca0
GameCore::Definition::UnitPromotionClass * UnitPromotionClassCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22764e0
    auto* row = new UnitPromotionClass();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetName(query->GetText(1));
    row->SetPromotionClassType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2212050
void ResolveReferences_UnitPromotionClassPromotionCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitPromotionClassCollection & rows, const GameCore::Definition::UnitPromotionCollection & targets) {
    UnitPromotionClassPromotionCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2212060
void ResolveReferences_UnitPromotionClassUnitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitPromotionClassCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    UnitPromotionClassUnitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition
