#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceID.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Cache/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "au/GameCore/Unit/IInstance.cpp.h"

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
    const auto location = GetLocation();
    if (!location.IsValid()) return ~0u;
    const Map::IInstance& map = IsKindOf(0) ? static_cast<const Map::IInstance&>(Map::GetInstance())
                                           : static_cast<const Map::IInstance&>(Cache::Map::GetInstance());
    return map.GetUnits().GetUnitLayerID(GetComponentID(), location.x, location.y);
}

} // namespace GameCore::Unit

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Unit {
IInstance::~IInstance() = default;
}
