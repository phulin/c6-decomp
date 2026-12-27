#pragma once
#include "GameEffects/DatabaseUtility.hpp"
#include "GameEffects/ModifierSystem.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "Database/IDatabaseConnection1.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ArgumentDefinition.hpp"
#include "GameEffects/ArgumentList.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Logging/Functions.hpp"
#include "GameEffects/Memory/Allocator.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/ModifierId.hpp"
#include "GameEffects/ModifierFlags.hpp"
#include "GameEffects/RequirementId.hpp"
#include "GameEffects/RequirementSetId.hpp"
#include "GameEffects/SimpleModifierDefinition.hpp"
#include "GameEffects/SimpleRequirementDefinition.hpp"
#include "GameEffects/SimpleRequirementSetDefinition.hpp"
#include "GameEffects/Requirements/PlayerHasMostWMDCityHits.hpp"
#include "GameEffects/Requirements/PlayerIsDifferentSecretSociety.hpp"
#include "GameEffects/Requirements/PlayerIsSameSecretSociety.hpp"
#include "GameEffects/Requirements/PlayerNukeLover.hpp"
#include "GameEffects/Requirements/TeamHasMostWMDCityHits.hpp"
#include "GameEffects/Validation.hpp"
#include "Localization/String.hpp"
namespace GameEffects {
inline DatabaseUtility::DatabaseUtility(ModifierSystem & modifierSystem, RequirementSystem & requirementSystem)
    : m_ModifierSystem(modifierSystem), m_RequirementSystem(requirementSystem) {}
}
namespace GameEffects {
inline void DatabaseUtility::Initialize() {
    auto * pDB = GameCore::Context::Globals::GetContext()->GetGameplayDatabase();
    PopulateModifierDefinitions(pDB, m_ModifierSystem);
    PopulateRequirementDefinitions(pDB, m_RequirementSystem);
    PopulateRequirementSetDefinitions(pDB, m_RequirementSystem);
}
}
