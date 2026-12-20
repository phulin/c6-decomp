#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Control/UnitEvaluator.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/RegionEvaluator.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/BarbarianTribe.hpp"
#include "GameCore/Definition/BarbarianTribe_MapCondition.hpp"
#include "GameCore/Definition/BarbarianTribe_MapConditionSet.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Message/ISignal.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Rules/Cities/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameCore/Barbarian/Instance.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/BarbarianAttackForce.hpp"
#include "GameCore/Definition/BarbarianTribeName.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"

// Linux XP2 RVA 0x2825220
void GameCore::Barbarian::Instance::InitializeSignals() {
}

namespace GameCore::Barbarian {

// Linux XP2 RVA 0x28255d0
Instance::Instance() = default;

} // namespace GameCore::Barbarian

// Linux XP2 RVA 0x2708f30
GameCore::BarbarianNameTypes GameCore::Barbarian::Instance::GetTribeNameType() const { return m_tribeName; }

// Linux XP2 RVA 0x263ce50
int GameCore::Barbarian::Instance::GetTribeIndex() const { return m_tribeIndex; }

// Linux XP2 RVA 0x263d420
bool GameCore::Barbarian::Instance::IsAlive() const { return m_living; }

// Linux XP2 RVA 0x263e070
int GameCore::Barbarian::Instance::GetLocalFoodYield() const { return m_iLocalFoodYield; }

// Linux XP2 RVA 0x26a4d50
::Data::TypedVariantMap & GameCore::Barbarian::Instance::EditDynamicProperties() { return m_kProperties; }

// Linux XP2 RVA 0x263e010
const ::Data::TypedVariantMap & GameCore::Barbarian::Instance::GetDynamicProperties() const { return m_kProperties; }

// Linux XP2 RVA 0x263ce60
int GameCore::Barbarian::Instance::GetConversionPoints() const { return m_iConversionPoints; }

// Linux XP2 RVA 0x2832c90
void GameCore::Barbarian::Instance::SetAlive(bool value) { this->m_living = value; }

// Linux XP2 RVA 0x28326f0
GameCore::PlayerTypes GameCore::Barbarian::Instance::GetRampageTarget() const { return m_rampageTarget; }
