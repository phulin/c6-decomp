#if AU < 2
#include "GameCore/Definition/CivilizationAccess.inl"
#include "GameCore/Definition/CivilizationHash.inl"
#include "GameCore/Definition/CivilizationTraits.inl"
#include "GameCore/Definition/Civilization.inl"
#include "GameCore/Definition/CollectionPropertyBuilder.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/LeaderCivilizations.inl"
#include "GameCore/Definition/LeaderTraits.inl"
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
#include "auto/GameCore/Definition/Civilization.inl"
#include "auto/GameCore/Definition/IProperties.inl"
#include "auto/GameCore/Definition/Leader.inl"
#include "auto/GameCore/Definition/LeaderCivilizationCollectionPropertyBuilder.inl"
#endif
