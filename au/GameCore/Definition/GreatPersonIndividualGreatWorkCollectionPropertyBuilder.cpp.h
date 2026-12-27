#if AU < 2
#include "GameCore/Definition/CollectionPropertyBuilder.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/GreatPersonIndividualReferences.inl"
#include "GameCore/Definition/GreatPersonIndividualDistrict.inl"
#include "GameCore/Definition/GreatPersonIndividual.inl"
#include "GameCore/Definition/GreatWork.inl"
#include "GameCore/Definition/GreatWorkHash.inl"
#include "GameCore/Definition/GreatWorkIndex.inl"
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
#include "auto/GameCore/Definition/GreatPersonIndividual.inl"
#include "auto/GameCore/Definition/GreatPersonIndividualGreatWorkCollectionPropertyBuilder.inl"
#include "auto/GameCore/Definition/GreatWork.inl"
#include "auto/GameCore/Definition/IProperties.inl"
#endif
