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
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/TechnologyCosts.inl"
#include "GameCore/Definition/TechnologyReferences.inl"
#include "GameCore/Definition/Technology.inl"
#include "GameCore/Definition/UnitCombatRange.inl"
#include "GameCore/Definition/UnitSettlement.inl"
#include "GameCore/Definition/UnitMeleeStrength.inl"
#include "GameCore/Definition/UnitEvangelize.inl"
#include "GameCore/Definition/UnitMaintenance.inl"
#include "GameCore/Definition/UnitPseudoYield.inl"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Definition/UnitProductionTraits.inl"
#include "GameCore/Definition/UnitTypeHash.inl"
#include "GameCore/Optional.inl"
#include "Platform/StaticHeapAllocator.inl"
#endif
#if AU < 1
#include "String/Base.inl"
#include "String/BasicT.inl"
#include "String/Buffer.inl"
#include "String/TempT.inl"
#include "Types/Ptr64Support/Storage.inl"
#include "Types/ptr64.inl"
#endif
#if AU < 3
#include "auto/GameCore/Definition/IProperties.inl"
#include "auto/GameCore/Definition/Technology.inl"
#include "auto/GameCore/Definition/Unit.inl"
#include "auto/GameCore/Definition/UnitMandatoryObsoleteTechReferencePropertyBuilder.inl"
#endif
