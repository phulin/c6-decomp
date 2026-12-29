#if AU < 3
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#endif
#if AU < 2
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantType.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDValue.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ChangedObjectEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueEntry.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#endif
#if AU < 1
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_ptr64.parts/Storage.inl"
#include "CivTech/Libs/Types/Types_ptr64.parts/ptr64.inl"
#endif
#if AU < 3
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.parts/StartPosInfo.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#endif
#if AU < 3
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.parts/Manager.auto.inl"
#endif
