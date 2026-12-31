#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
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
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c1c180
IInstance::IInstance()
    : m_syncArchive(*this, "Unit", AutoVariable::GetSyncManager()),
      m_kDefinitionRef(nullptr),
      m_id("m_id", m_syncArchive, uint(-1), false),
      m_eTypeIndex("m_eTypeIndex", m_syncArchive),
      m_eAIType("m_eAIType", m_syncArchive),
      m_kLocation("m_kLocation", m_syncArchive),
      m_eFacingDirection("m_eFacingDirection", m_syncArchive),
      m_eOwner("m_eOwner", m_syncArchive),
      m_eOriginalOwner("m_eOriginalOwner", m_syncArchive),
      m_kAttributes("m_kAttributes", m_syncArchive),
      m_kProperties("m_kProperties", m_syncArchive),
      m_bProcessedTurn("m_bProcessedTurn", m_syncArchive) {}

// Linux XP2 RVA 0x2c1c740
bool IInstance::IsHuman() const {
    return Player::Manager::GetInstance().GetPlayer(m_eOwner.get()).IsHuman();
}

// Linux XP2 RVA 0x2c1c820
const Map::Plot::Instance* IInstance::GetPlot() const {
    return Map::GetInstance().GetPlot(m_kLocation.get().x, m_kLocation.get().y);
}

// Linux XP2 RVA 0x2c1c850
void IInstance::InitializePostLoad() {
    InitializeDefinition(m_eTypeIndex.get());
}

// Linux XP2 RVA 0x2c1c640
bool IInstance::Initialize(UnitTypes eUnitType) {
    m_kLocation.edit().SetInvalid();
    m_eFacingDirection.edit() = DirectionTypes::NO_DIRECTION;
    m_eAIType.edit() = UnitAITypes::NO_UNIT_AI;
    m_bProcessedTurn.edit() = false;
    m_kProperties.edit().Clear(nullptr);
    m_kAttributes.edit().Clear(nullptr);
    InitializeDefinition(eUnitType);
    return m_kDefinitionRef != nullptr;
}

// Linux XP2 RVA 0x2c1c790
uint IInstance::GetLocationLayer() const {
    const auto kLocation = GetLocation();
    if (kLocation.IsValid()) {
        if (IsKindOf(0)) {
            const auto & kMapUnits = Map::GetInstance().GetUnits();
            return kMapUnits.GetUnitLayerID(GetComponentID(), kLocation.x, kLocation.y);
        } else {
            const auto & kMapUnits = Cache::Map::GetInstance().GetUnits();
            return kMapUnits.GetUnitLayerID(GetComponentID(), kLocation.x, kLocation.y);
        }
    }
    return ~0u;
}

} // namespace GameCore::Unit

#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Serialization_STL.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesArray.h"
#include "CivTech/Libs/AutoVariable/ToString_CommonTypes.h"
#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"

namespace GameCore::Unit {
IInstance::~IInstance() = default;
}

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c1c6e0
void IInstance::InitializeDefinition(UnitTypes eUnitType) {
    const auto& definitions = Definitions::GetUnitDefinitions();
    const auto definition = definitions.Find(static_cast<uint>(eUnitType));
    if (definition) {
        m_kDefinitionRef = definition;
        m_eTypeIndex.edit() = static_cast<UnitTypes>(definition->GetCollectionIndex());
    } else {
        m_kDefinitionRef = nullptr;
        m_eTypeIndex.edit() = UnitTypes::NO_UNIT;
    }
}

// Linux XP2 RVA 0x2c1c760
bool IInstance::IsAI() const {
    return !Player::Manager::GetInstance().GetPlayer(m_eOwner.get()).IsHuman();
}

} // namespace GameCore::Unit

template const GameCore::PlayerTypes& FAutoVariable<GameCore::PlayerTypes, GameCore::Unit::IInstance>::get() const;
