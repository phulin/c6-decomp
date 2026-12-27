#if AU < 2
#include "GameCore/Definition/BuildingTraits.inl"
#include "GameCore/Definition/BuildingPlacement.inl"
#include "GameCore/Definition/BuildingProduction.inl"
#include "GameCore/Definition/BuildingDefense.inl"
#include "GameCore/Definition/BuildingMaintenance.inl"
#include "GameCore/Definition/BuildingExclusions.inl"
#include "GameCore/Definition/BuildingGrantFortification.inl"
#include "GameCore/Definition/Building.inl"
#include "GameCore/Definition/BuildingRegionalRange.inl"
#include "GameCore/Definition/BuildingPrerequisites.inl"
#include "GameCore/Definition/BuildingTypeHash.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/GreatPersonIndividualReferences.inl"
#include "GameCore/Definition/GreatPersonIndividualDistrict.inl"
#include "GameCore/Definition/GreatPersonIndividual.inl"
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
#include "auto/GameCore/Definition/Building.inl"
#include "auto/GameCore/Definition/GreatPersonIndividual.inl"
#include "auto/GameCore/Definition/GreatPersonIndividualActionRequiresMissingBuildingTypeReferencePropertyBuilder.inl"
#include "auto/GameCore/Definition/IProperties.inl"
#endif
