#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/Unit/Sight/PlotEntry.hpp"
// types
#if AU < 3
#include "Localization/ParameterArgument.hpp"
#endif
#if AU < 2
#include "CoreComponent.inl"
#include "FixedPointT.inl"
#include "GameCore/Game/History/Moment.inl"
#include "GameCore/ParentPtr.inl"
#include "GameCore/PlotCoordDefault.inl"
#include "GameCore/PlotCoordInvalid.inl"
#include "GameCore/PlotCoordXY.inl"
#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/TPlotCoord2.inl"
#include "GameCore/Unit/Experience.inl"
#include "GameCore/Unit/ExperienceVeteranName.inl"
#include "Platform/StaticHeapAllocator.inl"
#include "TFGXInt2.inl"
#include "fastdelegate/FastDelegate1.inl"
#include "fastdelegate/detail/ClosurePtr.inl"
#endif
#if AU < 1
#include "FAutoArchivePriority.inl"
#include "FAutoArchive.inl"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoVariableConstructor.inl"
#include "String/Base.inl"
#include "String/BasicT.inl"
#include "String/Buffer.inl"
#include "String/TempT.inl"
#include "Types/ArrayWrapper.inl"
#include "Types/LinearAlloc/Default.inl"
#include "Types/LinearAlloc/DefaultStatic.inl"
#include "Types/LinearAlloc/LinearBlock.inl"
#include "Types/Ptr64Support/Storage.inl"
#include "Types/VectorLifetime.inl"
#include "Types/Vector.inl"
#include "Types/VectorAt.inl"
#include "Types/VectorCapacity.inl"
#include "Types/pair.inl"
#include "Types/ptr64.inl"
#endif
#if AU < 3
#include "auto/AutoVariableString.inl"
#include "auto/FAutoArchive.inl"
#include "auto/FAutoArchiveHeader.inl"
#include "auto/GameCore/Game/History/Moment.inl"
#include "auto/GameCore/Message/Handle.inl"
#include "auto/GameCore/Unit/Experience.inl"
#include "auto/fastdelegate/DelegateMemento.inl"
#endif
#if AU < 3
#include "auto/GameCore/Cache/Game/History/Manager.inl"
#endif
