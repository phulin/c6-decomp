#include "GameCore/AI/UnitEfficiencyManager.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitAbilityModifier.hpp"
#include "GameCore/Definition/UnitAiInfo.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/GameEventHandler.hpp"
#include "GameEffects/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x21bcda0
UnitEfficiencyManager::UnitEfficiencyManager()
    : m_numUnitTypes(0),
      m_efficiencies(nullptr),
      m_aiTypes(nullptr),
      m_aiTypesMem(nullptr) {}

// Linux XP2 RVA 0x21bde50
GameCore::FixedPoint UnitEfficiencyManager::GetEfficiency(
    GameCore::UnitTypes aggressor, GameCore::UnitTypes defender) const {
    return m_efficiencies[unsigned(aggressor) * m_numUnitTypes + unsigned(defender)];
}

// Linux XP2 RVA 0x21bde70
bool UnitEfficiencyManager::HasAiType(GameCore::UnitTypes unit, GameCore::UnitAITypes aiType) const {
    return m_aiTypes[static_cast<int>(unit)].GetBit(unsigned(aiType)) != 0;
}

} // namespace GameCore::AI
