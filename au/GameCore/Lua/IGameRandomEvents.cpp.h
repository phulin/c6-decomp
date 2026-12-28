#if AU < 3
#include "GameCore/Player/CityID.hpp"
#endif
#if AU < 2
#include "CoreComponent.inl"
#include "GameCore/Game/PossibleEvent.inl"
#include "GameCore/RandomAccess.inl"
#include "GameCore/Utilities/WeightedVector.inl"
#include "GameCore/Utilities/WeightedVectorLifetime.inl"
#include "Path/FixedBuffer.inl"
#include "Platform/StaticHeapAllocator.inl"
#include "fastdelegate/FastDelegate1.inl"
#include "fastdelegate/FastDelegate2.inl"
#include "fastdelegate/detail/ClosurePtr.inl"
#endif
#if AU < 1
#include "FAutoArchivePriority.inl"
#include "FAutoArchive.inl"
#include "FAutoArchiveClassContainer.inl"
#include "String/Base.inl"
#include "String/BasicT.inl"
#include "String/Buffer.inl"
#include "String/BufferIOPath.inl"
#include "String/TempT.inl"
#include "Types/ArrayWrapper.inl"
#include "Types/CustomList.inl"
#include "Types/LinearAlloc/Default.inl"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "Types/LinearAlloc/DefaultStatic.inl"
#include "Types/LinearAlloc/LinearBlock.inl"
#include "Types/List.inl"
#include "Types/ListNodePolicy.inl"
#include "Types/Ptr64Support/Storage.inl"
#include "Types/SparseVector.inl"
#include "Types/VectorLifetime.inl"
#include "Types/Vector.inl"
#include "Types/VectorAt.inl"
#include "Types/VectorCapacity.inl"
#include "Types/ptr64.inl"
#endif
#if AU < 3
#include "auto/AutoVariableString.inl"
#include "auto/FAutoArchive.inl"
#include "auto/FAutoArchiveHeader.inl"
#include "auto/GameCore/Game/RandomEvents.inl"
#include "auto/GameCore/Random.inl"
#include "auto/GameCore/Scripting/Manager.inl"
#include "auto/fastdelegate/DelegateMemento.inl"
#endif
#if AU < 3
#include "auto/GameCore/Lua/IGameRandomEvents.inl"
#endif
