#if AU < 2
#include "GameCore/Definition/Building_ResourceCost.inl"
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
#include "auto/GameCore/Definition/Building_ResourceCost.inl"
#include "auto/GameCore/Definition/Building_ResourceCostCollectionBuilder.inl"
#include "auto/GameCore/Definition/IProperties.inl"
#endif
