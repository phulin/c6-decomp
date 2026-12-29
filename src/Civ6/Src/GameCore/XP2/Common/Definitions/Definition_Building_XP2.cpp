#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Appeal.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Building_XP2BuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_XP2BuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287b40
    static const char * GetPropertySql();
    // XP2 declaration 0x2287b80
    static void AssignProperty(GameCore::Definition::Building_XP2 * building_XP2, const GameCore::Definition::Building * buildingReference);
};

inline const char * Building_XP2BuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Buildings_XP2 as T2 on T2.BuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Building_XP2BuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_XP2 * row, const GameCore::Definition::Building * value) {
    row->SetBuildingReference(value);
}

class Building_XP2ResourceTypeConvertedToPowerReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_XP2ResourceTypeConvertedToPowerReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287ba0
    static const char * GetPropertySql();
    // XP2 declaration 0x2287bb0
    static void AssignProperty(GameCore::Definition::Building_XP2 * building_XP2, const GameCore::Definition::Resource * resourceTypeConvertedToPowerReference);
};

inline const char * Building_XP2ResourceTypeConvertedToPowerReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resources as T1 "
           "inner join Buildings_XP2 as T2 on T2.ResourceTypeConvertedToPower = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Building_XP2ResourceTypeConvertedToPowerReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_XP2 * row, const GameCore::Definition::Resource * value) {
    row->SetResourceTypeConvertedToPowerReference(value);
}

// Linux XP2 RVA 0x231b0b0
const char * Building_XP2::GetTypeName() const {
    return m_BuildingType.c_str();
}

// Linux XP2 RVA 0x21ee3b0
void Building_XP2::SetResourceTypeConvertedToPower(const char * resourceTypeConvertedToPower) {
    if (resourceTypeConvertedToPower) m_ResourceTypeConvertedToPower = ::String::Basic(resourceTypeConvertedToPower);
    else m_ResourceTypeConvertedToPower.Clear();
}

// Linux XP2 RVA 0x21ee410
GameCore::Definition::Building_XP2 * Building_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2227980
    auto* row = new Building_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsBlocksCoastalFlooding(query->GetBool(1));
    row->SetIsBridge(query->GetBool(2));
    row->SetBuildingType(query->GetText(3));
    row->SetIsCanalWonder(query->GetBool(4));
    row->SetCostMultiplierPerSeaLevel(query->GetInt(5));
    row->SetCostMultiplierPerTile(query->GetInt(6));
    row->SetEntertainmentBonusWithPower(query->GetInt(7));
    row->SetIsNuclearReactor(query->GetBool(8));
    row->SetIsPillage(query->GetBool(9));
    row->SetIsPreventsDrought(query->GetBool(10));
    row->SetIsPreventsFloods(query->GetBool(11));
    row->SetRequiredPower(query->GetInt(12));
    if (query->ColumnType(13) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetResourceTypeConvertedToPower(nullptr);
    } else {
        row->SetResourceTypeConvertedToPower(query->GetText(13));
    }
    return row;
}

// Linux XP2 RVA 0x21ee630
void ResolveReferences_Building_XP2BuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_XP2Collection & rows, const GameCore::Definition::BuildingCollection & targets) {
    Building_XP2BuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ee640
void ResolveReferences_Building_XP2ResourceTypeConvertedToPowerReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_XP2Collection & rows, const GameCore::Definition::ResourceCollection & targets) {
    Building_XP2ResourceTypeConvertedToPowerReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ee370
void Building_XP2::SetBuildingType(const char * buildingType) {
    if (buildingType) {
        m_BuildingType = buildingType;
        m_BuildingTypeHash = GameCore::Utilities::MakeHash(buildingType);
    } else {
        m_BuildingType.Empty();
        m_BuildingTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21ee610
const char * Building_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Buildings_XP2";
}

// Linux XP2 RVA 0x21ee620
const char * Building_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BlocksCoastalFlooding, Bridge, BuildingType, CanalWonder, CostMultiplierPerSeaLevel, "
           "CostMultiplierPerTile, EntertainmentBonusWithPower, NuclearReactor, Pillage, PreventsDrought, "
           "PreventsFloods, RequiredPower, ResourceTypeConvertedToPower FROM Buildings_XP2 ORDER BY rowid";
}

} // namespace GameCore::Definition
