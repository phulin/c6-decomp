#if AU < 3
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#endif
#if AU < 2
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttributeModifier.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#endif
#if AU < 1
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultStatic.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/LinearBlock.inl"
#include "CivTech/Libs/Types/Types_ptr64.parts/Storage.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_ptr64.parts/ptr64.inl"
#endif
#if AU < 3
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerTechs_Reflection.parts/Variants1.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#endif
#if AU < 3
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerTechs.parts/IPlayerTechs.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Techs.parts/Techs.auto.inl"
#endif
