#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/AutoVariable/ToString_CommonTypes.h"
#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "WIP/ASL.Shared/Public/Emu/MSVC/ASL.MSVCXhash2012.h"
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_map"
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_set"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_BitField.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"
#include <algorithm>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Resource_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include <cstring>

namespace Serialization {

// Linux XP2 RVA 0x1fc9580
OStream& operator<<(OStream& stream, const GameCore::AI::BoostManager& value) {
    const int version = 1;
    stream << version;
    stream << value.m_player->GetID();
    stream << value.m_allowedActiveBoosts;
    stream << value.m_managedBoosts.size();
    for (const auto& boost : value.m_managedBoosts) {
        stream << boost.BehaviorTreeControlId;
        stream << boost.BoostUniquenessHash;
    }
    return stream;
}

// Linux XP2 RVA 0x1fc9630
IStream& operator>>(IStream& stream, GameCore::AI::BoostManager& value) {
    int version;
    stream >> version;
    GameCore::PlayerTypes player;
    stream >> player;
    value.m_player = &GameCore::Player::Manager::GetInstance().GetPlayer(player);
    stream >> value.m_allowedActiveBoosts;
    unsigned int count;
    stream >> count;
    value.m_managedBoosts.reserve(count);
    for (unsigned int i = 0; i < count; ++i) {
        value.m_managedBoosts.push_back();
        stream >> value.m_managedBoosts.back().BehaviorTreeControlId;
        stream >> value.m_managedBoosts.back().BoostUniquenessHash;
    }
    value.Initialize(value.m_player, value.m_allowedActiveBoosts);
    return stream;
}

} // namespace Serialization

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_GOLDENAGE_POINT;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x1fc98a0
BoostManager::BoostManager()
    : m_allowedActiveBoosts(0) {}

// Linux XP2 RVA 0x1fc9940
void BoostManager::Uninitialize() {
    m_managedBoosts.clear();
    m_supportFunctions.clear();
    m_allowedActiveBoosts = 0;
    m_player = nullptr;
}

// Linux XP2 RVA 0x1fc9970
void BoostManager::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    auto& handler = Context::Globals::GetGame()->GetGlobalAi().GetTechBoostHandler();
    handler.ExecuteAgendaQuery(m_supportFunctions, agenda, m_player->GetHandicap());
}

// Linux XP2 RVA 0x1fc9700
void BoostManager::Initialize(GameCore::Player::Instance * player, uint allowedActiveBoosts) {
    m_player = player;
    m_allowedActiveBoosts = allowedActiveBoosts;
    m_managedBoosts.reserve(allowedActiveBoosts);
    if (!GlobalAi::HasAiPersonality(m_player)) return;

    const GameCore::LeaderTypes leader = GlobalAi::GetLeaderType(m_player);
    if (leader != static_cast<GameCore::LeaderTypes>(-1)) {
        const GameCore::Definition::Leader * leaderDef =
            Definitions::GetLeaderDefinitions().At(static_cast<unsigned>(leader));
        const char * leaderName = leaderDef->GetLeaderType();
        auto & boostHandler = Context::Globals::GetGame()->GetGlobalAi().GetTechBoostHandler();
        boostHandler.ExecuteLeaderQuery(m_supportFunctions, leaderName,
                                        m_player->GetCivilizationType(), m_player->GetHandicap());
    }
    Context::Globals::GetGame()->GetGlobalAi().GetBoostSupport().SetUpFunctions(m_supportFunctions);
}

// Linux XP2 RVA 0x1fc99c0
void BoostManager::ManageBoosts(
    const ::Types::Vector<GameCore::CivicTypes, ::Types::LinearAlloc::Default<1, 0>> & desiredCivics,
    const char * systemName) {
    ::Types::Vector<const GameCore::Definition::Boost *, ::Types::LinearAlloc::Default<1, 0>> desiredTriggers;
    desiredTriggers.reserve(static_cast<unsigned>(desiredCivics.size() * 2u));
    for (const GameCore::CivicTypes & civic : desiredCivics) {
        const GameCore::Definition::Boost * boost = GetBoostPtr(civic);
        if (boost) desiredTriggers.push_back(boost);
    }

    const GameCore::Game::Eras & gameEras = GameCore::Game::Eras::Get();
    GameCore::FixedPoint timeValue = ValueManager::NormalizePseudoYields(
        GameCore::FixedPoint{gameEras.GetPlayerEraScorePerCivicBoost(m_player->GetID())},
        GameCore::PSEUDOYIELD_GOLDENAGE_POINT, m_player, static_cast<GameCore::PlayerTypes>(-1));
    GameCore::FixedPoint discountedValue = ValueManager::DiscountTimedIncomeStream(
        timeValue, m_player->GetGrandStrategicAI().GetPlayerDiscount(), 0,
        Context::Globals::GetGame()->GetGlobalAi().GetHorizon(ValueHorizon::STANDARD));

    ManageBoosts(
        desiredTriggers,
        // Linux XP2 RVA 0x1fcb2f0
        // Linux XP2 RVA 0x1fcb310
        // Linux XP2 RVA 0x1fcb340
        [this, discountedValue](int id) {
            return discountedValue +
                   (m_player->GetCultureAI().CivicValue(static_cast<GameCore::CivicTypes>(id)) *
                    GameCore::FixedPoint{0.25f});
        },
                 // Linux XP2 RVA 0x1fcb4a0
                 [systemName](int id) {
                     String::Basic name;
                     const char * prefix = systemName;
                     const char * type =
                         Definitions::GetCivicDefinitions().At(static_cast<unsigned>(id))->GetCivicType();
                     name.Format("%s %s", prefix, type);
                     return name;
                 });
}

// Linux XP2 RVA 0x1fca2b0
void BoostManager::ManageBoosts(
    const ::Types::Vector<GameCore::TechTypes, ::Types::LinearAlloc::Default<1, 0>> & desiredTechs,
    const char * systemName) {
    ::Types::Vector<const GameCore::Definition::Boost *, ::Types::LinearAlloc::Default<1, 0>> desiredTriggers;
    desiredTriggers.reserve(static_cast<unsigned>(desiredTechs.size() * 2u));
    for (const GameCore::TechTypes & tech : desiredTechs) {
        const GameCore::Definition::Boost * boost = GetBoostPtr(tech);
        if (boost) desiredTriggers.push_back(boost);
    }

    const GameCore::Game::Eras & gameEras = GameCore::Game::Eras::Get();
    GameCore::FixedPoint timeValue = ValueManager::NormalizePseudoYields(
        GameCore::FixedPoint{gameEras.GetPlayerEraScorePerTechBoost(m_player->GetID())},
        GameCore::PSEUDOYIELD_GOLDENAGE_POINT, m_player, static_cast<GameCore::PlayerTypes>(-1));
    GameCore::FixedPoint discountedValue = ValueManager::DiscountTimedIncomeStream(
        timeValue, m_player->GetGrandStrategicAI().GetPlayerDiscount(), 0,
        Context::Globals::GetGame()->GetGlobalAi().GetHorizon(ValueHorizon::STANDARD));

    ManageBoosts(
        desiredTriggers,
        // Linux XP2 RVA 0x1fcb600
        // Linux XP2 RVA 0x1fcb620
        // Linux XP2 RVA 0x1fcb650
        [this, discountedValue](int id) {
            return discountedValue +
                   (m_player->GetResearchAI().TechValue(static_cast<GameCore::TechTypes>(id)) *
                    GameCore::FixedPoint{0.25f});
        },
                 // Linux XP2 RVA 0x1fcb7b0
                 [systemName](int id) {
                     String::Basic name;
                     const char * prefix = systemName;
                     const char * type =
                         Definitions::GetTechnologyDefinitions().At(static_cast<unsigned>(id))->GetTechnologyType();
                     name.Format("%s %s", prefix, type);
                     return name;
                 });
}

// Linux XP2 RVA 0x1fc9be0
void BoostManager::ManageBoosts(
    const ::Types::Vector<const GameCore::Definition::Boost *, ::Types::LinearAlloc::Default<1, 0>> & desiredBoosts,
    BoostPresentValue valueFcn, TreeSystemName nameFcn) {
    if (!m_player || m_player->IsHuman()) return;

    for (GameCore::AI::BoostManager::BoostManagement & ongoingSupport : m_managedBoosts) {
        if (!m_player->GetAiControlManager().Find(ongoingSupport.BehaviorTreeControlId))
            ongoingSupport.BehaviorTreeControlId = 0xffffffff;
    }
    auto eraseIt = std::remove_if(
        m_managedBoosts.begin(), m_managedBoosts.end(),
        // Linux XP2 RVA 0x1fcb820
        [](const GameCore::AI::BoostManager::BoostManagement & ongoingSupport) {
            return ongoingSupport.BehaviorTreeControlId == 0xffffffff;
        });
    m_managedBoosts.erase(eraseIt, m_managedBoosts.end());
    if (m_managedBoosts.size() >= m_allowedActiveBoosts) return;

    for (const GameCore::Definition::Boost * const & desiredBoost : desiredBoosts) {
        const int boostId = desiredBoost->GetBoostReference()->GetBoostValue();
        const GameCore::AI::BoostSupport & supportInfo = m_supportFunctions[boostId];
        if (supportInfo.BehaviorTreeName.IsEmpty() && supportInfo.OperationNameHash == 0xffffffff) continue;
        if (supportInfo.BoostTestFunction && supportInfo.BoostTestFunction(*desiredBoost, *m_player)) continue;

        bool hasUniquenessAlready = false;
        if (supportInfo.UniquenessHash != 0xffffffff) {
            for (GameCore::AI::BoostManager::BoostManagement & ongoingSupport : m_managedBoosts) {
                if (ongoingSupport.BoostUniquenessHash == static_cast<int>(supportInfo.UniquenessHash)) {
                    hasUniquenessAlready = true;
                    break;
                }
            }
        }
        if (hasUniquenessAlready) continue;

        GameCore::AI::GameModifierAnalysis analysis;
        analysis.TimeHorizon = 50;
        analysis.Building = m_player->GetCities().GetBuildBuilding(
            desiredBoost->GetBuildingReference()
                ? static_cast<GameCore::BuildingTypes>(static_cast<int>(
                      desiredBoost->GetBuildingReference()->GetCollectionIndex()))
                : static_cast<GameCore::BuildingTypes>(-1));
        analysis.Unit1 = m_player->GetUnits().GetBuildUnit(
            desiredBoost->GetUnit1Reference()
                ? static_cast<GameCore::UnitTypes>(static_cast<int>(desiredBoost->GetUnit1Reference()->GetCollectionIndex()))
                : static_cast<GameCore::UnitTypes>(-1));
        analysis.Unit2 = m_player->GetUnits().GetBuildUnit(
            desiredBoost->GetUnit2Reference()
                ? static_cast<GameCore::UnitTypes>(static_cast<int>(desiredBoost->GetUnit2Reference()->GetCollectionIndex()))
                : static_cast<GameCore::UnitTypes>(-1));
        analysis.District = m_player->GetDistricts().GetBuildDistrict(
            desiredBoost->GetDistrictReference()
                ? static_cast<GameCore::DistrictTypes>(static_cast<int>(
                      desiredBoost->GetDistrictReference()->GetCollectionIndex()))
                : static_cast<GameCore::DistrictTypes>(-1));
        analysis.Improvement = desiredBoost->GetImprovementReference()
                                   ? static_cast<GameCore::ImprovementTypes>(static_cast<int>(
                                         desiredBoost->GetImprovementReference()->GetCollectionIndex()))
                                   : static_cast<GameCore::ImprovementTypes>(-1);
        analysis.Technology = desiredBoost->GetBoostingTechReference()
                                  ? static_cast<GameCore::TechTypes>(static_cast<int>(
                                        desiredBoost->GetBoostingTechReference()->GetCollectionIndex()))
                                  : static_cast<GameCore::TechTypes>(-1);

        int desiredIndex;
        if (desiredBoost->GetTechnologyReference()) {
            desiredIndex = static_cast<int>(desiredBoost->GetTechnologyReference()->GetCollectionIndex());
            analysis.ExpectedBonusValue = valueFcn(desiredIndex).AsInt() >> 1;
        } else if (desiredBoost->GetCivicReference()) {
            desiredIndex = static_cast<int>(desiredBoost->GetCivicReference()->GetCollectionIndex());
            analysis.ExpectedBonusValue = valueFcn(desiredIndex).AsInt() >> 1;
        } else {
            desiredIndex = -1;
        }

        if (!supportInfo.BehaviorTreeName.IsEmpty()) {
            GameCore::AI::BehaviorTree::Manager & manager = m_player->GetBehaviorTreeManager();
            GameCore::AI::BehaviorTree::BehaviorTree * tree = manager.CreateOneUseBehaviorTree(
                supportInfo.BehaviorTreeName.c_str(), desiredIndex >= 0 ? nameFcn(desiredIndex).c_str() : "UNKNOWN");
            if (tree) {
                tree->AddToAiControl(*m_player, static_cast<GameCore::AI::Control::ControlPriority>(2));
                if (desiredBoost->GetBoostReference()->GetBoostValue() == 12)
                    analysis.BestImprovement = true;
                tree->AssignTrigger(analysis);
                m_managedBoosts.push_back();
                m_managedBoosts.back().BehaviorTreeControlId = tree->GetControlId();
                m_managedBoosts.back().BoostUniquenessHash = supportInfo.UniquenessHash;
            }
        } else if (supportInfo.OperationNameHash != 0xffffffff) {
            GameCore::AI::Operation::Operation * op = m_player->GetMilitaryAI().StartMilitaryOperation(
                supportInfo.OperationNameHash, GameCore::PlotCoord{}, true);
            if (op) {
                m_managedBoosts.push_back();
                m_managedBoosts.back().BehaviorTreeControlId = op->GetTreeControlId();
                m_managedBoosts.back().BoostUniquenessHash = supportInfo.UniquenessHash;
                const uint treeId = op->GetTreeManagerId();
                GameCore::AI::BehaviorTree::BehaviorTree * behaviorTree =
                    m_player->GetBehaviorTreeManager().FindById(treeId);
                if (behaviorTree) behaviorTree->AssignTrigger(analysis);
            }
        }
        if (m_managedBoosts.size() >= m_allowedActiveBoosts) break;
    }
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x1fc97d0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::BoostManager & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x1fc98e0
void BoostSupportFunctions::SetUpFunctions(::Types::Vector<GameCore::AI::BoostSupport, ::Types::LinearAlloc::Default<1, 0> > & boosts) {
    for (auto& boost : boosts)
        if (boost.TestFunctionHash) boost.BoostTestFunction = m_techBoostFunctions[boost.TestFunctionHash];
}

// Linux XP2 RVA 0x1fca5f0
void BoostSupportFunctions::Initialize() {
    // Linux XP2 RVA 0x1fcb920
    m_techBoostFunctions[static_cast<const unsigned int&>(Utilities::MakeHash("HasAnyUnit"))] =
        [this](const Definition::Boost& boost, const Player::Instance& player) {
            return HasAnyUnit(boost, player);
        };
    // Linux XP2 RVA 0x1fcba20
    m_techBoostFunctions[static_cast<const unsigned int&>(Utilities::MakeHash("HasUnit"))] =
        [this](const Definition::Boost& boost, const Player::Instance& player) {
            return HasUnit(boost, player);
        };
    // Linux XP2 RVA 0x1fcbb20
    m_techBoostFunctions[static_cast<const unsigned int&>(Utilities::MakeHash("HasScout"))] =
        [this](const Definition::Boost& boost, const Player::Instance& player) {
            return HasScout(boost, player);
        };
    // Linux XP2 RVA 0x1fcbc20
    m_techBoostFunctions[static_cast<const unsigned int&>(Utilities::MakeHash("HasTradeRoute"))] =
        [this](const Definition::Boost& boost, const Player::Instance& player) {
            return HasTradeRoute(boost, player);
        };
    // Linux XP2 RVA 0x1fcbd20
    m_techBoostFunctions[static_cast<const unsigned int&>(Utilities::MakeHash("CannotDeployUnit"))] =
        [this](const Definition::Boost& boost, const Player::Instance& player) {
            return CannotDeployUnit(boost, player);
        };
    // Linux XP2 RVA 0x1fcbe20
    m_techBoostFunctions[static_cast<const unsigned int&>(Utilities::MakeHash("NoCampKnowledge"))] =
        [this](const Definition::Boost& boost, const Player::Instance& player) {
            return NoCampKnowledge(boost, player);
        };
    // Linux XP2 RVA 0x1fcbf20
    m_techBoostFunctions[static_cast<const unsigned int&>(Utilities::MakeHash("NoResourceToImprove"))] =
        [this](const Definition::Boost& boost, const Player::Instance& player) {
            return NoResourceToImprove(boost, player);
        };
    // Linux XP2 RVA 0x1fcc020
    m_techBoostFunctions[static_cast<const unsigned int&>(Utilities::MakeHash("NoSpecificResource"))] =
        [this](const Definition::Boost& boost, const Player::Instance& player) {
            return NoSpecificResource(boost, player);
        };
    // Linux XP2 RVA 0x1fcc120
    m_techBoostFunctions[static_cast<const unsigned int&>(Utilities::MakeHash("NoTechFor"))] =
        [this](const Definition::Boost& boost, const Player::Instance& player) {
            return NoTechFor(boost, player);
        };
}

// Linux XP2 RVA 0x1fca9f0
void BoostSupportFunctions::Uninitialize() {
    m_techBoostFunctions.clear();
}

// Linux XP2 RVA 0x1fcb120
bool BoostSupportFunctions::NoSpecificResource(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    const GameCore::ResourceTypes resourceNeeded = static_cast<GameCore::ResourceTypes>(
        boost.GetResourceReference()->GetCollectionIndex());
    const GameCore::ImprovementTypes improvementNeeded = static_cast<GameCore::ImprovementTypes>(
        boost.GetImprovementReference()->GetCollectionIndex());
    const GameCore::Player::Cities & cities = player.GetCities();
    for (auto it = cities.Begin(); it != cities.End(); ++it) {
        const GameCore::AI::CityBuild & cityAi = it->GetCityBuildAI();
        const GameCore::Map::Plot::Instance * buildPlot =
            cityAi.GetBestLocationFor(improvementNeeded, resourceNeeded, false);
        if (buildPlot) return false;
    }
    return true;
}

// Linux XP2 RVA 0x1fcaee0
bool BoostSupportFunctions::CannotDeployUnit(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    const GameCore::UnitTypes unitNeeded = static_cast<GameCore::UnitTypes>(
        boost.GetUnit1Reference()->GetCollectionIndex());
    const GameCore::Definition::UnitReference & unitDef =
        GameCore::Definitions::GetUnitDefinitions().At(static_cast<uint32_t>(unitNeeded));
    if (std::strcmp(unitDef->GetDomain(), "DOMAIN_AIR") != 0) return true;
    for (auto city = player.GetCities().Begin(); city != player.GetCities().End(); ++city)
        if (!city->GetPlot()->IsCoastalLand(-1)) return false;
        return true;
}

// Linux XP2 RVA 0x1fcb000
bool BoostSupportFunctions::NoResourceToImprove(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    const GameCore::ImprovementTypes improvementNeeded = static_cast<GameCore::ImprovementTypes>(
        boost.GetImprovementReference()->GetCollectionIndex());
    const GameCore::Player::Cities & cities = player.GetCities();
    for (auto it = cities.Begin(); it != cities.End(); ++it) {
        const GameCore::AI::CityBuild & cityAi = it->GetCityBuildAI();
        const GameCore::Map::Plot::Instance * buildPlot = cityAi.GetBestLocationFor(
            improvementNeeded, static_cast<GameCore::ResourceTypes>(-1), boost.IsRequiresResource());
        if (buildPlot) {
            if (!boost.IsRequiresResource()) return false;
            if (player.GetResources().IsResourceVisible(buildPlot->GetResourceType())) return false;
        }
    }
    return true;
}

// Linux XP2 RVA 0x1fcaa00
bool BoostSupportFunctions::HasScout(const GameCore::Definition::Boost &, const GameCore::Player::Instance & player) {
    if (!player.GetCities().GetCount()) return true;
    const uint scoutTypeHash = 0x6f961899;
    const GameCore::UnitTypes scoutType = GameCore::Types::GetIndex(static_cast<GameCore::UnitTypes>(scoutTypeHash));
    if (scoutType == GameCore::UnitTypes(-1)) return false;
    if (player.GetUnits().GetNumUnitsOfType(scoutType) > 0) return true;
    for (auto city = player.GetCities().Begin(); city != player.GetCities().End(); ++city) {
        if (city->GetBuildQueue().GetCurrentProductionUnit() == scoutType) return true;
        if (city->GetBuildQueue().HasProductionProgress(scoutType)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x1fcab60
bool BoostSupportFunctions::HasAnyUnit(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    if (!player.GetCities().GetCount()) return true;
    const GameCore::UnitTypes unitNeeded = static_cast<GameCore::UnitTypes>(
        boost.GetUnit1Reference()->GetCollectionIndex());
    const int numNeeded = 1;
    int numOwned = player.GetUnits().GetNumUnitsOfType(unitNeeded);
    bool hasCityThatCanBuildUnit = false;
    for (auto city = player.GetCities().Begin(); city != player.GetCities().End(); ++city) {
        if (city->GetBuildQueue().GetCurrentProductionUnit() == unitNeeded ||
            city->GetBuildQueue().HasProductionProgress(unitNeeded)) {
            ++numOwned;
            hasCityThatCanBuildUnit = true;
        } else if (!hasCityThatCanBuildUnit && city->GetBuildQueue().CanTrain(
                       unitNeeded, false, nullptr, GameCore::MilitaryFormationTypes(0), false, false)) {
            hasCityThatCanBuildUnit = true;
        }
    }
    if (!hasCityThatCanBuildUnit) return true;
    return numOwned >= numNeeded;
}

// Linux XP2 RVA 0x1fcace0
bool BoostSupportFunctions::HasUnit(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    if (!player.GetCities().GetCount()) return true;
    const GameCore::UnitTypes unitNeeded = static_cast<GameCore::UnitTypes>(
        boost.GetUnit1Reference()->GetCollectionIndex());
    int numNeeded;
    if (boost.GetNumItems() < 1) numNeeded = 1;
    else numNeeded = boost.GetNumItems();
    int numOwned = player.GetUnits().GetNumUnitsOfType(unitNeeded);
    bool hasCityThatCanBuildUnit = false;
    for (auto city = player.GetCities().Begin(); city != player.GetCities().End(); ++city) {
        if (city->GetBuildQueue().GetCurrentProductionUnit() == unitNeeded ||
            city->GetBuildQueue().HasProductionProgress(unitNeeded)) {
            ++numOwned;
            hasCityThatCanBuildUnit = true;
        } else if (!hasCityThatCanBuildUnit && city->GetBuildQueue().CanTrain(
                       unitNeeded, false, nullptr, GameCore::MilitaryFormationTypes(0), false, false)) {
            hasCityThatCanBuildUnit = true;
        }
    }
    if (!hasCityThatCanBuildUnit) return true;
    return numOwned >= numNeeded;
}

BoostSupportFunctions::BoostSupportFunctions() = default;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x1fc9820
AutoVariableString BoostManager::toString() const {
    AutoVariableString text;
    text << m_managedBoosts.size();
    text += " of ";
    text << m_allowedActiveBoosts;
    text += " trees managed";
    return text;
}

// Linux XP2 RVA 0x1fcab20
bool BoostSupportFunctions::HasTradeRoute(const GameCore::Definition::Boost &, const GameCore::Player::Instance & player) {
    return player.GetTrade().CountOutgoingRoutes() < player.GetTrade().GetOutgoingRouteCapacity();
}

// Linux XP2 RVA 0x1fcae90
bool BoostSupportFunctions::NoTechFor(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    if (!boost.GetBuildingReference()) return true;
    const auto building = static_cast<BuildingTypes>(boost.GetBuildingReference()->GetCollectionIndex());
    return !player.GetTechs().HasTechFor(building);
}

// Linux XP2 RVA 0x1fcafe0
bool BoostSupportFunctions::NoCampKnowledge(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    return !player.GetTargets().GetKnowledgeBase().NumKnownCamps();
}

} // namespace GameCore::AI

namespace GameCore::AI {

const GameCore::Definition::Boost * BoostManager::GetBoostPtr(GameCore::CivicTypes civic) {
    const auto & civicBoosts =
        Definitions::GetCivicDefinitions().At(static_cast<unsigned>(civic))->GetBoostCollectionRef();
    return civicBoosts.GetCount() != 0 ? civicBoosts.At(0) : nullptr;
}

const GameCore::Definition::Boost * BoostManager::GetBoostPtr(GameCore::TechTypes tech) {
    const auto & techBoosts =
        Definitions::GetTechnologyDefinitions().At(static_cast<unsigned>(tech))->GetBoostCollectionReference();
    return techBoosts.GetCount() != 0 ? techBoosts.At(0) : nullptr;
}

} // namespace GameCore::AI
