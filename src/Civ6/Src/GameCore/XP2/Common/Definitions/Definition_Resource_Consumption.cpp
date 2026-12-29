#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.parts/ResourcePower.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "au/GameCore/Definition/Resource_Consumption.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231de60
const char * Resource_Consumption::GetTypeName() const {
    return m_ResourceType.c_str();
}

// Linux XP2 RVA 0x2215a80
void Resource_Consumption::SetObsoleteTech(const char * obsoleteTech) {
    if (obsoleteTech) m_ObsoleteTech = ::String::Basic(obsoleteTech);
    else m_ObsoleteTech.Clear();
}

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/Resource_ConsumptionCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2215b20
GameCore::Definition::Resource_Consumption * Resource_ConsumptionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226c610
    auto* row = new Resource_Consumption();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAccumulate(query->GetBool(1));
    row->SetBaseExtractionRate(query->GetInt(2));
    row->SetCO2perkWh(query->GetInt(3));
    row->SetImprovedExtractionRate(query->GetInt(4));
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetObsoleteTech(nullptr);
    } else {
        row->SetObsoleteTech(query->GetText(5));
    }
    row->SetPowerProvided(query->GetInt(6));
    row->SetResourceType(query->GetText(7));
    row->SetStockpileCap(query->GetInt(8));
    return row;
}

} // namespace GameCore::Definition
