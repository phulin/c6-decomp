#if AU < 3
#include "GameCore/AI/AiMapChange.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/Map/Continent/Instance.hpp"
#include "GameCore/Map/SparseComponentIDGridEntry.hpp"
#include "GameEffects/ArgumentDefinition.hpp"
#endif
#if AU < 2
#include "GameCore/Map/Route/Portal/Instance.inl"
#include "Path/FixedBuffer.inl"
#include "Platform/StaticHeapAllocator.inl"
#endif
#if AU < 1
#include "String/Base.inl"
#include "String/Buffer.inl"
#include "String/BufferIOPath.inl"
#include "String/TempT.inl"
#include "Types/ArrayWrapper.inl"
#include "Types/CustomList.inl"
#include "Types/LinearAlloc/Default.inl"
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
#include "auto/GameCore/Map/Route/Portal/AreaInstance.inl"
#include "auto/GameCore/Map/Route/Portal/Instance.inl"
#include "auto/GameCore/Scripting/Manager.inl"
#endif
#if AU < 3
#include "auto/GameCore/Lua/IMapAreaPortal.inl"
#endif
