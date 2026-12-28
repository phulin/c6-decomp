#if AU < 3
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/IncursionData.hpp"
#include "Localization/ParameterArgument.hpp"
#endif
#if AU < 2
#include "GameAttribute.inl"
#include "GameAttributeModifier.inl"
#include "GameCore/Optional.inl"
#include "Platform/StaticHeapAllocator.inl"
#include "TrackedValue.inl"
#include "TrackedValueLoad.inl"
#include "TrackedValueShrinkToFit.inl"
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
#include "auto/GameAttribute.inl"
#include "auto/GameCore/PlayerTechs/Reflection/Variants1.inl"
#include "auto/TrackedValue.inl"
#endif
#if AU < 3
#include "auto/GameCore/Cache/Lua/IPlayerTechs.inl"
#include "auto/GameCore/Cache/Player/Techs.inl"
#endif
