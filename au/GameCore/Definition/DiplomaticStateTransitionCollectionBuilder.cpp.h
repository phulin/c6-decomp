#if AU < 2
#include "GameCore/Definition/DiplomaticStateTransition.inl"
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
#include "auto/GameCore/Definition/DiplomaticStateTransition.inl"
#include "auto/GameCore/Definition/DiplomaticStateTransitionCollectionBuilder.inl"
#include "auto/GameCore/Definition/IProperties.inl"
#endif
