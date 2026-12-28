#if AU < 2
#include "Platform/StaticHeapAllocator.inl"
#endif
#if AU < 1
#include "String/Base.inl"
#include "String/BasicT.inl"
#include "String/Buffer.inl"
#include "String/TempT.inl"
#include "Types/ArrayWrapper.inl"
#include "Types/Ptr64Support/Storage.inl"
#include "Types/StaticArray.inl"
#include "Types/StaticArrayIterators.inl"
#include "Types/ptr64.inl"
#endif
#if AU < 3
#include "auto/GameCore/Player/MissionHistoryRecord.inl"
#endif
#if AU < 3
#include "auto/GameCore/Cache/Lua/IPlayerDiplomacy.inl"
#endif
#if AU < 4
#include "auto/GameCore/Player/CityID.inl"
#endif
