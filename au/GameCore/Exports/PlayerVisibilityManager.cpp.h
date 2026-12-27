#if AU < 2
#include "GameCore/Cache/Map/Player/Visibility/Manager.inl"
#include "GameCore/Map/Player/Visibility/VisibilityUpdates.inl"
#include "GameCore/PlotCoordDefault.inl"
#include "GameCore/PlotCoordInvalid.inl"
#include "GameCore/PlotCoordXY.inl"
#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/TPlotCoord2.inl"
#include "Platform/StaticHeapAllocator.inl"
#include "TFGXInt2.inl"
#include "fastdelegate/FastDelegate1.inl"
#include "fastdelegate/detail/ClosurePtr.inl"
#endif
#if AU < 1
#include "Types/ArrayWrapper.inl"
#include "Types/LinearAlloc/Default.inl"
#include "Types/LinearAlloc/DefaultStatic.inl"
#include "Types/LinearAlloc/LinearBlock.inl"
#include "Types/Ptr64Support/Storage.inl"
#include "Types/VectorLifetime.inl"
#include "Types/Vector.inl"
#include "Types/VectorAt.inl"
#include "Types/VectorCapacity.inl"
#include "Types/ptr64.inl"
#endif
#if AU < 3
#include "auto/GameCore/Interfaces/ICvUnknown.inl"
#include "auto/GameCore/Interfaces/IPlayerVisibility1.inl"
#include "auto/GameCore/Interfaces/IPlayerVisibilityManager1.inl"
#include "auto/GameCore/Map/Player/Visibility/Manager.inl"
#include "auto/Types/Functions.inl"
#include "auto/fastdelegate/DelegateMemento.inl"
#endif
