#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BeliefClass.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.parts/Belief.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BeliefClass.parts/BeliefClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.parts/BeliefCollectionBuilder.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class BeliefBeliefClassTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BeliefBeliefClassTypeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284050
    static const char * GetPropertySql();
    // XP2 declaration 0x22840e0
    static void AssignProperty(GameCore::Definition::Belief * belief, const GameCore::Definition::BeliefClass * beliefClassTypeReference);
};

inline const char * BeliefBeliefClassTypeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BeliefClasses as T1 "
           "inner join Beliefs as T2 on T2.BeliefClassType = T1.BeliefClassType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void BeliefBeliefClassTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::Belief * row, const GameCore::Definition::BeliefClass * value) {
    row->SetBeliefClassTypeReference(value);
}

// Linux XP2 RVA 0x21eb0a0
GameCore::Definition::Belief * BeliefCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2222f20
    auto* row = new Belief();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBeliefClassType(query->GetText(1));
    row->SetBeliefType(query->GetText(2));
    row->SetDescription(query->GetText(3));
    row->SetName(query->GetText(4));
    return row;
}

// Linux XP2 RVA 0x21eb1a0
void ResolveReferences_BeliefBeliefClassTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BeliefCollection & rows, const GameCore::Definition::BeliefClassCollection & targets) {
    BeliefBeliefClassTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition
