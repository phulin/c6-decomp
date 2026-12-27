#if AU < 2
#include "FixedPointT.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/TechGoalPrerequisites.inl"
#include "GameCore/Definition/Resource.inl"
#include "GameCore/Definition/ResourceDistrictValue.inl"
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
#include "auto/GameCore/Definition/IProperties.inl"
#include "auto/GameCore/Definition/Resource.inl"
#include "auto/GameCore/Definition/Utility.inl"
#include "auto/GameCore/Definitions/Functions.inl"
#include "auto/GameCore/Utilities/Functions.inl"
#endif
