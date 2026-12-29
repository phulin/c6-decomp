#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DeforestationEffect.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/DeforestationEffect.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f1f60
void DeforestationEffect::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Clear();
}

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/DeforestationEffectCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f1fc0
GameCore::Definition::DeforestationEffect * DeforestationEffectCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222b6a0
    auto* row = new DeforestationEffect();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCO2PercentModifier(query->GetInt(1));
    row->SetDeforestationEffectType(query->GetText(2));
    row->SetMaxAverageDeforestation(query->GetFloat(3));
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetName(nullptr);
    } else {
        row->SetName(query->GetText(4));
    }
    return row;
}

} // namespace GameCore::Definition
