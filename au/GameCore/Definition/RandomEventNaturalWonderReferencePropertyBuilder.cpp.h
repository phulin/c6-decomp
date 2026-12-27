#if AU < 2
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/FeatureRemovalTech.inl"
#include "GameCore/Definition/FeatureHash.inl"
#include "GameCore/Definition/Feature.inl"
#include "GameCore/Definition/RandomEventTypeHash.inl"
#include "GameCore/Definition/RandomEvent.inl"
#include "GameCore/Definition/RandomEventIndex.inl"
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
#include "auto/GameCore/Definition/Feature.inl"
#include "auto/GameCore/Definition/IProperties.inl"
#include "auto/GameCore/Definition/RandomEvent.inl"
#include "auto/GameCore/Definition/RandomEventNaturalWonderReferencePropertyBuilder.inl"
#endif
