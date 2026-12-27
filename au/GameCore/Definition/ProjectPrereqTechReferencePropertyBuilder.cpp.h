#if AU < 2
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/Project.inl"
#include "GameCore/Definition/ProjectDistrict.inl"
#include "GameCore/Definition/ProjectSpaceRace.inl"
#include "GameCore/Definition/ProjectTypeHash.inl"
#include "GameCore/Definition/ScalerPropertyBuilder.inl"
#include "GameCore/Definition/TechnologyCosts.inl"
#include "GameCore/Definition/TechnologyReferences.inl"
#include "GameCore/Definition/Technology.inl"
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
#include "auto/GameCore/Definition/Project.inl"
#include "auto/GameCore/Definition/ProjectPrereqTechReferencePropertyBuilder.inl"
#include "auto/GameCore/Definition/Technology.inl"
#endif
