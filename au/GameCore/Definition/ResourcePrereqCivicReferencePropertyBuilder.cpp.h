#if AU < 2
#include "GameCore/Definition/CivicCosts.inl"
#include "GameCore/Definition/Civic.inl"
#include "GameCore/Definition/CivicReferences.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/TechGoalPrerequisites.inl"
#include "GameCore/Definition/Resource.inl"
#include "GameCore/Definition/ResourceDistrictValue.inl"
#include "GameCore/Definition/ScalerPropertyBuilder.inl"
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
#include "auto/GameCore/Definition/Civic.inl"
#include "auto/GameCore/Definition/IProperties.inl"
#include "auto/GameCore/Definition/Resource.inl"
#include "auto/GameCore/Definition/ResourcePrereqCivicReferencePropertyBuilder.inl"
#endif
