#include "Civ6/Src/GameCore/Shared/XP2/CityOperations/XP2_City_Operations_Build.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"

namespace GameCore { extern YieldTypes YIELD_PRODUCTION; }

namespace GameCore::City::Operations::XP2 {

// Linux XP2 RVA 0x2824300
void Build::Register() {
    GameCore::City::Operations::Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x28243c0
void Build::Start(GameCore::City::Instance * pkCity, const GameCore::City::Operations::Request & kOperation) {
    const auto * parameters = GameCore::City::Operations::Build::GetParameters(kOperation);
    if (!parameters) return;

    auto & queue = pkCity->EditBuildQueue();
    bool canStart = false;
    switch (kOperation.eDirective) {
    case 0:
        canStart = queue.CanTrain(parameters->GetUnitType(), false, nullptr,
            GameCore::MilitaryFormationTypes(0), false, false);
        break;
    case 1:
        canStart = queue.CanConstruct(parameters->GetBuildingType(), false,
            parameters->GetLocation(), nullptr, false, false, false, false, false);
        break;
    case 2:
        canStart = queue.CanZone(parameters->GetDistrictType(), false,
            parameters->GetLocation(), nullptr);
        break;
    case 3:
        canStart = queue.CanAdvance(parameters->GetProjectType(), false, nullptr, false);
        break;
    case 7:
    case 8:
    case 9:
        canStart = true;
        break;
    default:
        return;
    }
    if (canStart) {
        queue.Add(kOperation, kOperation.eInsertMode,
            kOperation.iQueueDestinationLocation, kOperation.iQueueSourceLocation);
    }
}

// Linux XP2 RVA 0x28244f0
bool Build::CanStart(const GameCore::City::Instance * pkCity,
    const GameCore::City::Operations::Operation & kRequest, bool bIsExclusionTest,
    GameCore::City::Operations::ResultsType * pkResults) const {
    const auto * parameters = GameCore::City::Operations::Build::GetParameters(kRequest);
    if (!parameters) return false;

    const auto & queue = pkCity->GetBuildQueue();
    bool canStart = false;
    switch (kRequest.eDirective) {
    case 0:
        canStart = queue.CanTrain(parameters->GetUnitType(), bIsExclusionTest, pkResults,
            parameters->GetMilitaryFormationType(), false, false);
        if (canStart && !bIsExclusionTest &&
            parameters->GetUnitType() != static_cast<GameCore::UnitTypes>(-1)) {
            if (const auto * unit = GameCore::Definitions::GetUnitDefinitions().At(
                    static_cast<uint>(parameters->GetUnitType()))) {
                if (GameCore::Definition::Utility::NameToFormationClassType(
                        unit->GetFormationClassHash()) != GameCore::FormationClassTypes::FORMATION_CLASS_CIVILIAN &&
                    GameCore::Context::Globals::GetPlayer(pkCity->GetOwner()).GetUnits().GetBannedProductionYield() ==
                        GameCore::YIELD_PRODUCTION) {
                    if (pkResults) {
                        Localization::String text("LOC_WORLD_CONGRESS_UNIT_ACCESS_BAN_PRODUCTION");
                        GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
                    }
                    canStart = false;
                }
            }
        }
        break;
    case 1:
        canStart = queue.CanConstruct(parameters->GetBuildingType(), bIsExclusionTest,
            parameters->GetLocation(), pkResults, false, false, false, false, false);
        break;
    case 2:
        canStart = queue.CanZone(parameters->GetDistrictType(), bIsExclusionTest,
            parameters->GetLocation(), pkResults);
        break;
    case 3:
        canStart = queue.CanAdvance(parameters->GetProjectType(), bIsExclusionTest, pkResults, false);
        break;
    case 7:
    case 8:
    case 9:
        canStart = true;
        break;
    default:
        return false;
    }
    return canStart;
}

// Linux XP2 RVA 0x2824330
GameCore::City::Operations::XP2::Build * Build::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_XP2_CITY_OPERATIONS("XP2_City_Operations_Build.cpp"),
        29, 51, 0) Build();
}

// Linux XP2 RVA 0x28243a0
Build::Build() {
    m_uiOperationTypeHash = 0x2c0f4a46u;
}

} // namespace GameCore::City::Operations::XP2
