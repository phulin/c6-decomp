#if AU < 2
#include "GameCore/Definition/Building_XP2Maintenance.inl"
#include "GameCore/Definition/BuildingPower.inl"
#include "GameCore/Definition/Building_XP2.inl"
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
#include "auto/GameCore/Definition/Building_XP2.inl"
#include "auto/GameCore/Definition/Building_XP2ResourceTypeConvertedToPowerReferencePropertyBuilder.inl"
#include "auto/GameCore/Definition/IProperties.inl"
#include "auto/GameCore/Definition/Resource.inl"
#endif
