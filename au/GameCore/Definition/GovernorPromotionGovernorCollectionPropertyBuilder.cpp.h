#if AU < 2
#include "GameCore/Definition/CollectionPropertyBuilder.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/Governor.inl"
#include "GameCore/Definition/GovernorPromotion.inl"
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
#include "auto/GameCore/Definition/Governor.inl"
#include "auto/GameCore/Definition/GovernorPromotion.inl"
#include "auto/GameCore/Definition/GovernorPromotionGovernorCollectionPropertyBuilder.inl"
#include "auto/GameCore/Definition/IProperties.inl"
#endif
