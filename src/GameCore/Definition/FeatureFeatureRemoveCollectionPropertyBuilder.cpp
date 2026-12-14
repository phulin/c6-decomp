#include "GameCore/Definition/FeatureFeatureRemoveCollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2292dc0
const char* FeatureFeatureRemoveCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Feature_Removes as T1 "
           "inner join Features as T2 on T2.FeatureType = T1.FeatureType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// XP2 pending 0x2292e50
void FeatureFeatureRemoveCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::Feature_RemoveReferenceCollection && featureRemoveCollection) {
    /* XP2 assembly
    0x2292e50: jmp    1e3d880 <GameCore::Definition::Feature::SetFeatureRemoveCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_Remove>&&)@plt>
    */
    xp2::unimplemented(0x2292e50);
}

} // namespace GameCore::Definition
