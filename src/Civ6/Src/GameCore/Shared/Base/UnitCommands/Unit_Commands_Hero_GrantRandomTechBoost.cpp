#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_GrantRandomTechBoost.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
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
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d86e20
bool HeroGrantRandomTechBoost::CanStart(const GameCore::Unit::Instance* pkUnit, const Command& kRequest,
                                        bool bIsExclusionTest, ResultsType* pkResults) {
    if (!HeroBaseHandler::CanStart(pkUnit, kRequest, bIsExclusionTest, pkResults)) return false;

    GameCore::PlotCoord location(pkUnit->GetLocation());
    if (!location.IsValid()) return false;

    eastl::vector<Localization::String> errors;
    const auto* map = GameCore::Context::Globals::GetMap();
    if (!map) return false;

    bool bValidTarget = false;
    for (int direction = 0; direction < 6; ++direction) {
        const auto* const plot = map->GetAdjacentPlot(location, static_cast<GameCore::DirectionTypes>(direction));
        if (!plot) continue;

        const auto result = AnalyzePlotTarget(pkUnit, *plot);
        if (result == HeroBaseHandler::VALID_CITY || result == HeroBaseHandler::VALID_IMPROVEMENT) {
            bValidTarget = true;
            break;
        } else if (result == HeroBaseHandler::INVALID_CITY_COMMAND_USED) {
            auto owningCity = plot->GetCityAttributes().GetOwningCity();
            const auto* const city = City::CManager::GetCity(owningCity);
            Localization::String error("LOC_UNITCOMMAND_FAILURE_HERO_USED_CITY");
            error << city->GetName();
            errors.push_back(error);
        } else if (result == HeroBaseHandler::INVALID_IMPROVEMENT_COMMAND_USED) {
            const auto* const improvement = Definitions::GetImprovementDefinitions().At(
                static_cast<unsigned int>(plot->GetImprovementType()));
            if (improvement) {
                Localization::String error("LOC_UNITCOMMAND_FAILURE_HERO_USED_FEATURE");
                error << improvement->GetName();
                errors.push_back(error);
            }
        }
    }

    if (!bValidTarget && pkResults) {
        if (errors.size() > 0) {
            for (Localization::String text : errors) {
                Reporting::AddString(*pkResults, 0x87150719u, text);
            }
        } else {
            Localization::String error("LOC_UNITCOMMAND_FAILURE_HERO_NO_TARGETS");
            Reporting::AddString(*pkResults, 0x87150719u, error);
        }
    }

    return bValidTarget || bIsExclusionTest;
}

void HeroGrantRandomTechBoost::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    if (!pkUnit) return;
    GameCore::PlotCoord location(pkUnit->GetLocation());
    if (!location.IsValid()) return;

    const auto* map = GameCore::Context::Globals::GetMap();
    if (!map) return;

    unsigned int count = 0;
    for (int direction = 0; direction < 6; ++direction) {
        const auto* plot = map->GetAdjacentPlot(location, static_cast<GameCore::DirectionTypes>(direction));
        if (!plot) continue;

        const auto result = AnalyzePlotTarget(pkUnit, *plot);
        if (result == HeroBaseHandler::VALID_CITY) {
            auto owningCity = plot->GetCityAttributes().GetOwningCity();
            auto* city = City::CManager::EditCity(owningCity);
            city->EditDynamicProperties().SetVariant(UNITCOMMAND_USED_FLAG_HERO_GRANT_RANDOM_TECH, true);
            ++count;
        } else if (result == HeroBaseHandler::VALID_IMPROVEMENT) {
            auto* editPlot = GameCore::Context::Globals::EditMap()->EditPlot(plot->GetIndex());
            if (editPlot) {
                editPlot->EditDynamicProperties().SetVariant(UNITCOMMAND_USED_FLAG_HERO_GRANT_RANDOM_TECH, true);
                ++count;
            }
        }
    }

    auto& player = GameCore::Context::Globals::EditPlayer(pkUnit->GetOwner());
    const auto era = player.GetEra();
    const auto nextEra = GameCore::Rules::Era::Get().GetNextEra(era);
    auto& techs = player.EditTechs();
    techs.GrantRandomBoostsByEra(count, era, nextEra);
    HeroBaseHandler::Start(pkUnit, kCommand);
}

// Linux XP2 RVA 0x2d86ce0
void HeroGrantRandomTechBoost::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d86d60
HeroGrantRandomTechBoost* HeroGrantRandomTechBoost::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_COMMANDS("Unit_Commands_Hero_GrantRandomTechBoost.cpp"),
        36, 51, 0) HeroGrantRandomTechBoost();
}

// Linux XP2 RVA 0x2d86dd0
HeroGrantRandomTechBoost::HeroGrantRandomTechBoost() {
    m_uiCommandTypeHash = Types::RANDOM_TECH_BOOST;
    Initialize();
}

// Linux XP2 RVA 0x2d870e0
HeroBaseHandler::TargetResult HeroGrantRandomTechBoost::AnalyzePlotTarget(
    const GameCore::Unit::Instance* pkUnit, const GameCore::Map::Plot::Instance& kPlot) {
    if (kPlot.IsCity()) {
        const auto plotOwner = kPlot.GetOwner();
        if (plotOwner != pkUnit->GetOwner()) {
            const auto owningCity = kPlot.GetCityAttributes().GetOwningCity();
            const auto* city = City::CManager::GetCity(owningCity);
            const auto& used = city->GetDynamicProperties().GetVariant(UNITCOMMAND_USED_FLAG_HERO_GRANT_RANDOM_TECH);
            return used ? HeroBaseHandler::INVALID_CITY_COMMAND_USED : HeroBaseHandler::VALID_CITY;
        }
    }

    const auto improvementType = kPlot.GetImprovementType();
    if (improvementType == static_cast<GameCore::ImprovementTypes>(-1)) return HeroBaseHandler::NO_TARGET;
    const auto campHash = Utilities::MakeHash("IMPROVEMENT_BARBARIAN_CAMP");
    const auto campType = GameCore::Types::GetIndexT<GameCore::ImprovementTypes>(
        GameCore::HashID(static_cast<int>(campHash)));
    if (improvementType != campType) return HeroBaseHandler::NO_TARGET;

    const auto& used = kPlot.GetDynamicProperties().GetVariant(UNITCOMMAND_USED_FLAG_HERO_GRANT_RANDOM_TECH);
    return used ? HeroBaseHandler::INVALID_IMPROVEMENT_COMMAND_USED : HeroBaseHandler::VALID_IMPROVEMENT;
}

// Linux XP2 RVA 0x2d873b0
Request HeroGrantRandomTechBoost::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::RANDOM_TECH_BOOST);
    return request;
}

} // namespace GameCore::Unit::Commands
