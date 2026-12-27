#if AU < 2
#include "GameCore/Definition/CollectionPropertyBuilder.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/TechGoalPrerequisites.inl"
#include "GameCore/Definition/Resource.inl"
#include "GameCore/Definition/ResourceDistrictValue.inl"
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
#include "auto/GameCore/Definition/Resource.inl"
#include "auto/GameCore/Definition/ResourceStrategicUnitCollectionPropertyBuilder.inl"
#include "auto/GameCore/Definition/Unit.inl"
#endif
