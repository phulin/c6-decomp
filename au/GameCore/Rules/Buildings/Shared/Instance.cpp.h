#if AU < 2
#include "FixedPointT.inl"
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
#include "GameCore/Definition/BuildingReplaceAccess.inl"
#include "GameCore/Definition/BuildingReplace.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/UnitAiInfoCollection.inl"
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
#include "auto/GameCore/Definition/BuildingReplace.inl"
#include "auto/GameCore/Definition/IProperties.inl"
#include "auto/GameCore/Definitions/Functions.inl"
#include "auto/GameCore/Interfaces/ICore.inl"
#include "auto/GameCore/Utilities/Functions.inl"
#endif
#if AU < 3
#include "auto/GameCore/Rules/Buildings/Shared/Instance.inl"
#endif
