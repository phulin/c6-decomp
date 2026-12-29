#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.parts/ResourcePower.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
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
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Resource_ConsumptionResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Resource_ConsumptionResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23204b0
    static const char * GetPropertySql();
    // XP2 declaration 0x23204d0
    static void AssignProperty(GameCore::Definition::Resource_Consumption * resource_Consumption, const GameCore::Definition::Resource * resourceReference);
};

inline const char * Resource_ConsumptionResourceReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resources as T1 "
           "inner join Resource_Consumption as T2 on T2.ResourceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Resource_ConsumptionResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource_Consumption * resource_Consumption, const GameCore::Definition::Resource * resourceReference) {
    resource_Consumption->SetResourceReference(resourceReference);
}

class Resource_ConsumptionTechnologyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Resource_ConsumptionTechnologyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23204f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2320500
    static void AssignProperty(GameCore::Definition::Resource_Consumption * resource_Consumption, const GameCore::Definition::Technology * technologyReference);
};

inline const char * Resource_ConsumptionTechnologyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Resource_Consumption as T2 on T2.ObsoleteTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Resource_ConsumptionTechnologyReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource_Consumption * row, const GameCore::Definition::Technology * value) {
    row->SetTechnologyReference(value);
}

// Linux XP2 RVA 0x231de60
const char * Resource_Consumption::GetTypeName() const {
    return m_ResourceType.c_str();
}

// Linux XP2 RVA 0x2215a80
void Resource_Consumption::SetObsoleteTech(const char * obsoleteTech) {
    if (obsoleteTech) m_ObsoleteTech = ::String::Basic(obsoleteTech);
    else m_ObsoleteTech.Clear();
}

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

// Linux XP2 RVA 0x22119b0
void ResolveReferences_Resource_ConsumptionResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Resource_ConsumptionCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    Resource_ConsumptionResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22119c0
void ResolveReferences_Resource_ConsumptionTechnologyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Resource_ConsumptionCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    Resource_ConsumptionTechnologyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.parts/Resource_Consumption.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2215ae0
void Resource_Consumption::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
        m_ResourceTypeHash = GameCore::Utilities::MakeHash(resourceType);
    } else {
        m_ResourceType.Empty();
        m_ResourceTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2215c90
const char * Resource_ConsumptionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Resource_Consumption";
}

// Linux XP2 RVA 0x2215ca0
const char * Resource_ConsumptionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Accumulate, BaseExtractionRate, CO2perkWh, ImprovedExtractionRate, ObsoleteTech, "
           "PowerProvided, ResourceType, StockpileCap FROM Resource_Consumption ORDER BY rowid";
}

} // namespace GameCore::Definition
