#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResolutionEffect.parts/ResolutionEffect.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/ResolutionEffect.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResolutionEffect.h"
#include "au/GameCore/Definition/ResolutionEffectCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2215060
GameCore::Definition::ResolutionEffect * ResolutionEffectCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226b470
    auto* row = new ResolutionEffect();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetModifierId(query->GetText(1));
    row->SetResolutionEffectId(query->GetInt(2));
    row->SetResolutionType(query->GetText(3));
    row->SetWhichEffect(query->GetInt(4));
    return row;
}

} // namespace GameCore::Definition
