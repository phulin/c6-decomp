#if AU < 3
#include "GameCore/Map/Continent/Instance.hpp"
#include "GameCore/Map/SparseComponentIDGridEntry.hpp"
#include "Localization/ParameterArgument.hpp"
#endif
#if AU < 2
#include "GameCore/PlotCoordDefault.inl"
#include "GameCore/PlotCoordInvalid.inl"
#include "GameCore/PlotCoordXY.inl"
#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/TPlotCoord2.inl"
#include "Path/FixedBuffer.inl"
#include "Platform/StaticHeapAllocator.inl"
#include "TFGXInt2.inl"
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
#include "auto/GameCore/Map/Territory/Boundaries.inl"
#include "auto/GameCore/Map/Territory/Instance.inl"
#include "auto/GameCore/Scripting/Manager.inl"
#endif
#if AU < 3
#include "auto/GameCore/Lua/IMapTerritory.inl"
#endif
