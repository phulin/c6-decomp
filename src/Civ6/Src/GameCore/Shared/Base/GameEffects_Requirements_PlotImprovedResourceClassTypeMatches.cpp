#include "Civ6/Src/GameCore/Shared/Base/GameEffects_Requirements_PlotImprovedResourceClassTypeMatches.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotAdjacentTerrainTypeMatches.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotAnyAdjacentResource.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotImprovementTagMatches.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotNearCapital.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotWonderEra.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementLibrary.h"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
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
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Requirement.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.h"
#include <cstring>

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2641530
void PlotImprovedResourceClassTypeMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2641a90
// Linux XP2 RVA 0x2641bc0
PlotImprovedResourceClassTypeMatches::~PlotImprovedResourceClassTypeMatches() {
    m_ResourceHarvestedHandle.Unsubscribe();
    m_TileResourceVisibilityChangedEventHandle.Unsubscribe();
    m_ImprovementConstructedEventHandle.Unsubscribe();
    m_ImprovementDestroyedEventHandle.Unsubscribe();
    m_ImprovementPillagedEventHandle.Unsubscribe();
    m_ImprovementRepairedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2641520
const char* PlotImprovedResourceClassTypeMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_IMPROVED_RESOURCE_CLASS_TYPE_MATCHES";
}

// Linux XP2 RVA 0x2641540
bool PlotImprovedResourceClassTypeMatches::PlotRequirement_OnInitialize(
    const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_ResourceClassType = args.GetStringValue("ResourceClassType", "");

    std::weak_ptr<PlotImprovedResourceClassTypeMatches> weak =
        std::static_pointer_cast<PlotImprovedResourceClassTypeMatches>(shared_from_this());
    auto onResourceHarvested = [weak](const GameCore::Map::Plot::Instance* plot,
                                      GameCore::ResourceTypes) {
        if (const auto self = weak.lock()) self->OnResourceChangedConst(plot);
    };
    auto& signals = parameters.GameEffects.GetSignals();
    m_ResourceHarvestedHandle = signals.OnResourceHarvested.Subscribe(onResourceHarvested);

    auto onTileResourceVisibilityChanged =
        [this](GameCore::Player::Instance* const& player, const GameCore::ResourceTypes& resource) {
            OnTileResourceVisiblityChanged(player, resource);
        };
    m_TileResourceVisibilityChangedEventHandle =
        signals.OnTileResourceVisibilityChanged.Subscribe(onTileResourceVisibilityChanged);

    auto onImprovementConstructed =
        [this](const GameCore::Map::Plot::Instance* plot,
               const GameCore::ImprovementInitializationParameters& parameters) {
            OnImprovementConstructedOrDestroyed(plot, parameters.m_eType);
        };
    m_ImprovementConstructedEventHandle =
        signals.OnImprovementConstructed.Subscribe(onImprovementConstructed);

    auto onImprovementDestroyed =
        [this](const GameCore::Map::Plot::Instance* plot, GameCore::PlayerTypes,
               GameCore::ImprovementTypes improvement, bool) {
            OnImprovementConstructedOrDestroyed(plot, improvement);
        };
    m_ImprovementDestroyedEventHandle = signals.OnImprovementDestroyed.Subscribe(onImprovementDestroyed);

    auto onImprovementChanged =
        // Linux XP2 RVA 0x2642360
        [this](GameCore::Map::Plot::Instance* plot, GameCore::ImprovementTypes improvement) {
            OnImprovementConstructedOrDestroyed(plot, improvement);
        };
    m_ImprovementPillagedEventHandle = signals.OnImprovementPillaged.Subscribe(onImprovementChanged);
    m_ImprovementRepairedEventHandle = signals.OnImprovementRepaired.Subscribe(onImprovementChanged);
    return true;
}

// Linux XP2 RVA 0x2641be0
GameEffects::RequirementState PlotImprovedResourceClassTypeMatches::TestPlot(
    const GameCore::Map::Plot::Instance* plot) {
    auto state = GameEffects::RequirementState::NotMet;
    if (!plot) return state;

    if (plot->GetOwner() == GameCore::PlayerTypes::NO_PLAYER) return state;

    const auto& player = GameCore::Context::Globals::GetPlayer(plot->GetOwner());
    const auto& resources = player.GetResources();
    const auto resourceType = plot->GetResourceType();
    const auto visibleResourceType = resources.GetVisibleResource(resourceType);
    const auto* visibleResource = GameCore::Definitions::GetResourceDefinitions().Find(
        static_cast<uint32_t>(visibleResourceType));
    if (!visibleResource) return state;

    if (std::strcmp(visibleResource->GetResourceClassType(), m_ResourceClassType.c_str()) != 0)
        return state;

    if (plot->GetImprovementType() == GameCore::ImprovementTypes::NO_IMPROVEMENT) return state;
    if (plot->IsImprovementPillaged()) return state;

    const auto& definitions = GameCore::Definitions::GetImprovementDefinitions();
    const auto improvementType = plot->GetImprovementType();
    const auto* improvement = definitions.Find(static_cast<uint32_t>(improvementType));
    const auto& validResources = improvement->GetValidResources();
    const auto* resource = GameCore::Definitions::GetResourceDefinitions().Find(
        static_cast<uint32_t>(visibleResourceType));
    for (const auto* validResource : validResources) {
        if (!validResource) continue;
        const auto* referencedResource = validResource->GetResourceReference();
        if (referencedResource &&
            referencedResource->GetResourceTypeHash() == resource->GetResourceTypeHash()) {
            state = GameEffects::RequirementState::Met;
        }
    }
    return state;
}

// Linux XP2 RVA 0x2641d50
void PlotImprovedResourceClassTypeMatches::OnResourceChangedConst(const GameCore::Map::Plot::Instance * plot) {
    const auto* view = GetSubject()->QueryInterface<IPlotInterface>();
    if (view && view->GetPlotIndex() == plot->GetIndex()) SetState(true);
}

// Linux XP2 RVA 0x2641da0
void PlotImprovedResourceClassTypeMatches::OnImprovementConstructedOrDestroyed(
    const GameCore::Map::Plot::Instance * plot,
    GameCore::ImprovementTypes) {
    const auto* view = GetSubject()->QueryInterface<IPlotInterface>();
    if (view && view->GetPlotIndex() == plot->GetIndex()) SetState(true);
}

// Linux XP2 RVA 0x2641df0
void PlotImprovedResourceClassTypeMatches::OnTileResourceVisiblityChanged(
    const GameEffects::PlayerReference& player,
    const GameCore::ResourceTypes&) {
    const auto* playerInterface = GetContext()->QueryInterface<GameEffects::IPlayerInterface>();
    if (playerInterface && playerInterface->GetPlayer()->GetID() == player->GetID()) SetState(true);
}

} // namespace GameEffects::Requirements

// XP2 emits this registration in the standalone requirement translation unit.
// The TypeInfo getters are external here, unlike in the GameEffects unity unit.
template class GameEffects::AutoRegister<GameEffects::IRequirementFactory,
    GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches>>;
