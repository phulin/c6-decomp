#if AU < 2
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
#include "auto/GameCore/Definition/District_CitizenGreatPersonPoint.inl"
#include "auto/GameCore/Definition/District_CitizenGreatPersonPointCollectionBuilder.inl"
#include "auto/GameCore/Definition/IProperties.inl"
#endif
