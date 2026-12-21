#include "GameCore/City/Resources.hpp"
#include "GameCore/IndexList.inl"
#include "GameCore/ParentPtr.inl"

// Linux XP2 RVA 0x28c6da0
const GameCore::City::Instance & GameCore::City::Resources::GetCity() const {
    return *m_pCity;
}

#include "Types/Vector.inl"
#include "AutoVariableString.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Functions.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/NameManager.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameCore/Rules/Placement/ExpelOptions.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/FoundCity.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/Validation.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x28c6740
Resources::~Resources() = default;

// Linux XP2 RVA 0x2be5980
const int Resources::GetHarvestBonusModifier() const {
    return m_HarvestBonusModifier;
}

// Linux XP2 RVA 0x24286c0
void Resources::ChangeHarvestBonusModifier(int iBonusDelta) {
    m_HarvestBonusModifier += iBonusDelta;
}

// Linux XP2 RVA 0x242b280
void Resources::ChangeExtraAccumulationModifier(int iBonusDelta) {
    m_iExtraAccumulationModifier += iBonusDelta;
}

// Linux XP2 RVA 0x242b2a0
void Resources::ChangeExtraAccumulationForStrategicDiversityModifier(int iBonusDelta) {
    m_iExtraAccumulationForStrategicDiversityModifier += iBonusDelta;
}

// Linux XP2 RVA 0x242b2f0
void Resources::ChangeExtraAmenityModifier(int iBonusDelta) {
    m_iExtraAmenityModifier += iBonusDelta;
}

// Linux XP2 RVA 0x28c6fb0
int Resources::GetResourceYieldByCount(GameCore::YieldTypes eYield) const {
    return m_aResourceYieldByCount[int(eYield)];
}

// Linux XP2 RVA 0x24222f0
void Resources::ChangeResourceYieldByCount(GameCore::YieldTypes eYield, int iAmount) {
    m_aResourceYieldByCount[int(eYield)] += iAmount;
}

// Linux XP2 RVA 0x28c6fc0
int Resources::GetYieldByNumberOfResources(GameCore::YieldTypes eYield) const {
    return m_aYieldByNumberOfResources[int(eYield)];
}

// Linux XP2 RVA 0x2423340
void Resources::ChangeYieldByNumberOfResources(GameCore::YieldTypes eYield, int iAmount) {
    m_aYieldByNumberOfResources[int(eYield)] += iAmount;
}

// Linux XP2 RVA 0x242b6d0
void Resources::ChangeExtraAccumulationTerrainModifier(GameCore::TerrainTypes eTerrain, int iBonusDelta) {
    m_aiExtraAccumulationTerrainModifier[int(eTerrain)] += iBonusDelta;
}

// Linux XP2 RVA 0x242b2c0
void Resources::ChangeExtraAccumulationSpecificResourceModifier(GameCore::ResourceTypes eResource, int iBonusDelta) {
    m_aiExtraAccumulationSpecificResourceModifier[int(eResource)] += iBonusDelta;
}

} // namespace GameCore::City

// Linux XP2 RVA 0x28c65c0
void GameCore::City::Resources::Uninitialize() {}
