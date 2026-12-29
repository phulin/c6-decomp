#if AU < 2
#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.parts/MethodWrapper.inl"
#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.parts/StaticInstance.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.parts/FixedBuffer.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#endif
#if AU < 1
#include "Reconstruction/src/String/Base.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_Buffer.parts/BufferIOPath.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_List.parts/CustomList.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultStatic.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/LinearBlock.inl"
#include "CivTech/Libs/Types/Types_List.parts/List.inl"
#include "CivTech/Libs/Types/Types_List.parts/ListNodePolicy.inl"
#include "CivTech/Libs/Types/Types_ptr64.parts/Storage.inl"
#include "CivTech/Libs/Types/Types_SparseVector.parts/SparseVector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_ptr64.parts/ptr64.inl"
#endif
#if AU < 3
#include "Civ6/Src/GameCore/Shared/Lua_ITunerManager.parts/ITunerManager.auto.inl"
#endif
