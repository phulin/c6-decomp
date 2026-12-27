#if AU < 3
#include "GameCore/AI/AiMapChange.hpp"
#include "GameCore/AI/GameRequirementSetAnalyzer.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/Player/GovernmentSlot.hpp"
#include "GameCore/Player/GovernmentSlotReplacement.hpp"
#include "GameCore/Player/GovernmentTypeSlotModifier.hpp"
#include "GameEffects/ArgumentDefinition.hpp"
#endif
#if AU < 2
#include "FixedPointT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/HarvestPrerequisite.inl"
#include "GameCore/Definition/TechnologyCosts.inl"
#include "GameCore/Definition/TechnologyReferences.inl"
#include "GameCore/Definition/Technology.inl"
#include "GameCore/Definition/Yield.inl"
#endif
#if AU < 1
#include "String/Buffer.inl"
#include "String/TempT.inl"
#endif
#if AU < 3
#include "auto/GameCore/Definition/IProperties.inl"
#include "auto/GameCore/Definition/Resource_Harvest.inl"
#include "auto/GameCore/Definition/Technology.inl"
#include "auto/GameCore/Definition/Yield.inl"
#include "auto/GameCore/Utilities/Functions.inl"
#endif
