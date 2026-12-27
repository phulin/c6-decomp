#if AU < 2
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/District.inl"
#include "GameCore/Definition/DistrictPlacement.inl"
#include "GameCore/Definition/DistrictPrerequisites.inl"
#include "GameCore/Definition/DistrictValue.inl"
#include "GameCore/Definition/DistrictOnePerCity.inl"
#include "GameCore/Definition/DistrictTravel.inl"
#include "GameCore/Definition/DistrictHolyCity.inl"
#include "GameCore/Definition/DistrictTypeHash.inl"
#include "GameCore/Definition/DistrictCapture.inl"
#include "GameCore/Definition/Project.inl"
#include "GameCore/Definition/ProjectDistrict.inl"
#include "GameCore/Definition/ProjectSpaceRace.inl"
#include "GameCore/Definition/ProjectTypeHash.inl"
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
#include "auto/GameCore/Definition/District.inl"
#include "auto/GameCore/Definition/IProperties.inl"
#include "auto/GameCore/Definition/Project.inl"
#include "auto/GameCore/Definition/ProjectPrereqDistrictReferencePropertyBuilder.inl"
#endif
