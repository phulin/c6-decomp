#pragma once
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_InitializationParameters.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianAttackForce.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_UnitCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationTrait.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Cities.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Era_Shared.h"
#include "Reconstruction/inc/GameCore/Rules/Units/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapConditionSet.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_DisperseClan.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_RaidClan.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Goody_Hut.h"
#include "Reconstruction/inc/GameCore/Reporting/ConfigurationEvent/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_ConfigurationEvent.h"
#include "Reconstruction/inc/GameCore/Rules/Players/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
inline int GameCore::Barbarian::ClansManager::GetConversionPointThreshold() const {
    return m_iConversionPointThreshold;
}
namespace GameCore::Barbarian {
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline bool ClansManager::IsActive() {
    const auto& capabilities = Game::Capabilities::Manager::Get();
    return capabilities.HasCapability(0x6e293fccu) != false;
}
}

inline int GameCore::Barbarian::ClansManager::GetBribeClanGoldCost(
    int iTribeIndex, GameCore::PlayerTypes ePlayer) const {
#ifdef _MSC_VER
    const auto* pkTribe = GameCore::Barbarian::Manager::Get().GetTribe(iTribeIndex);
#else
    auto* pkTribe = GameCore::Barbarian::Manager::Edit().GetTribe(iTribeIndex);
#endif
    if (!pkTribe) return 0;
    const auto* pkTribeInfo = GameCore::Definitions::GetBarbarianTribeDefinitions().At(
        static_cast<uint>(pkTribe->GetTribeType()));
    if (!pkTribeInfo) return 0;
    GameCore::FixedPoint xCost(int(pkTribeInfo->GetProperty(0x683b9cc9u)));
    const int iCostPerCity = GameCore::Context::Globals::GetParameters()
        ->BARBARIAN_CLANS_BRIBE_COST_PER_CITY();
    if (iCostPerCity > 0) {
        const int iCityCost = iCostPerCity * int(GameCore::Context::Globals::GetPlayer(ePlayer)
            .GetCities().GetCount());
        xCost += GameCore::FixedPoint(iCityCost);
    }
    return GameCore::Rules::Economic::Get().AdjustForGameSpeed(xCost).AsInt();
}
inline int GameCore::Barbarian::ClansManager::GetInciteClanGoldCost(
    int iTribeIndex, GameCore::PlayerTypes eByPlayer, GameCore::PlayerTypes eAgainstPlayer) const {
#ifdef _MSC_VER
    const auto* pkTribe = GameCore::Barbarian::Manager::Get().GetTribe(iTribeIndex);
#else
    auto* pkTribe = GameCore::Barbarian::Manager::Edit().GetTribe(iTribeIndex);
#endif
    if (!pkTribe) return 0;
    const auto* pkTribeInfo = GameCore::Definitions::GetBarbarianTribeDefinitions().At(
        static_cast<uint>(pkTribe->GetTribeType()));
    if (!pkTribeInfo) return 0;
    int iCost = int(pkTribeInfo->GetProperty(0xfd3b10bdu));
    iCost += GetBribeClanGoldCost(iTribeIndex, eAgainstPlayer);
    return GameCore::Rules::Economic::Get().AdjustForGameSpeed(iCost);
}
