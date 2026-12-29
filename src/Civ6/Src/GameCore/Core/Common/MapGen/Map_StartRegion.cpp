#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Map_Generator.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"

// Linux XP2 RVA 0x2d03e40
unsigned int GameCore::Map::StartRegion::Instance::GetFertility() const {
    return m_uiFertility;
}

namespace GameCore::Map {

// Linux XP2 RVA 0x2d03e10
void StartRegion::Instance::ChangePlotCount(int iChange) {
    if (iChange) m_iNumPlots += iChange;
}

// Linux XP2 RVA 0x2d03e30
void StartRegion::Instance::SetContinentType(const GameCore::ContinentTypes eContinent) {
    m_eContinentType = eContinent;
}

// Linux XP2 RVA 0x2d03e60
void StartRegion::Instance::SetBoundaries(const GameCore::Map::Area::Boundaries & newBoundaries) {
    m_Boundaries = newBoundaries;
}

} // namespace GameCore::Map

namespace GameCore::Map::StartRegion {

// Linux XP2 RVA 0x2d03db0
Instance::Instance()
    : m_iID(-1), m_iLandmassID(-1), m_iNumPlots(0), m_eContinentType(static_cast<ContinentTypes>(-1)),
      m_uiFertility(0), m_iNumDivisions(0), m_bUsed(false), m_bChoppedNorth(false),
      m_bChoppedSouth(false), m_bChoppedEast(false), m_bChoppedWest(false) {}

Instance::~Instance() = default;

} // namespace GameCore::Map::StartRegion

namespace GameCore::Map {

GameCore::ContinentTypes StartRegion::Instance::GetContinentType() const {
    return m_eContinentType;
}

} // namespace GameCore::Map

void GameCore::Map::StartRegion::Instance::SetFertility(unsigned int uiFertility) {
    this->m_uiFertility = uiFertility;
}

namespace GameCore::Map::StartRegion {

// Linux XP2 RVA 0x2d03df0
void Instance::Initialize(int iID, bool bWater) {
    m_iID = iID;
    m_iLandmassID = iID;
    m_iNumPlots = 0;
    m_eContinentType = static_cast<ContinentTypes>(-1);
    m_uiFertility = m_iNumDivisions = 0;
    m_bUsed = m_bChoppedNorth = m_bChoppedSouth = m_bChoppedEast = m_bChoppedWest = false;
}

} // namespace GameCore::Map::StartRegion
