#if AU < 2
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/UnitAiInfoCollection.inl"
#include "GameCore/Map/InitializationParameters.inl"
#include "GameCore/Optional.inl"
#include "GameCore/RandomAccess.inl"
#include "Platform/StaticHeapAllocator.inl"
#include "fastdelegate/FastDelegate2.inl"
#include "fastdelegate/detail/ClosurePtr.inl"
#endif
#if AU < 1
#include "String/BasicT.inl"
#include "String/TempT.inl"
#include "Types/ArrayWrapper.inl"
#include "Types/LinearAlloc/Default.inl"
#include "Types/LinearAlloc/DefaultStatic.inl"
#include "Types/LinearAlloc/LinearBlock.inl"
#include "Types/VectorLifetime.inl"
#include "Types/Vector.inl"
#include "Types/VectorAt.inl"
#include "Types/VectorCapacity.inl"
#endif
#if AU < 3
#include "auto/GameCore/Context/Globals.inl"
#include "auto/GameCore/Definition/IProperties.inl"
#include "auto/GameCore/Definition/Map.inl"
#include "auto/GameCore/Random.inl"
#include "auto/Platform/Functions.inl"
#include "auto/fastdelegate/DelegateMemento.inl"
#endif
