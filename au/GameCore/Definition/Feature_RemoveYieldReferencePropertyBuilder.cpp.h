#if AU < 2
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/Feature_Remove.inl"
#include "GameCore/Definition/ScalerPropertyBuilder.inl"
#include "GameCore/Definition/Yield.inl"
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
#include "auto/GameCore/Definition/Feature_Remove.inl"
#include "auto/GameCore/Definition/Feature_RemoveYieldReferencePropertyBuilder.inl"
#include "auto/GameCore/Definition/IProperties.inl"
#include "auto/GameCore/Definition/Yield.inl"
#endif
