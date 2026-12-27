#if AU < 2
#include "GameCore/Context/Parameters.inl"
#include "GameCore/Context/Configuration.inl"
#include "GameCore/Context/Logging.inl"
#include "GameCore/Context/EditGame.inl"
#include "GameCore/Context/ScriptSystem.inl"
#include "GameCore/UTF8TextReader.inl"
#include "MSVC2012.inl"
#include "Platform/HeapAllocator.inl"
#include "Platform/StaticHeapAllocator.inl"
#endif
#if AU < 1
#include "String/BasicT.inl"
#include "String/BufferIOPath.inl"
#include "Types/VectorAt.inl"
#include "Types/VectorCapacity.inl"
#endif
#if AU < 3
#include "auto/Database/IDatabaseLogger.inl"
#include "auto/GameCore/Context/Globals.inl"
#include "auto/GameCore/Events/CacheEventStreamID.inl"
#include "auto/GameCore/Interfaces/ICvUnknown.inl"
#include "auto/GameCore/Interfaces/IEngineUtility1.inl"
#include "auto/GameCore/Serializer/DatabaseLoader.inl"
#include "auto/GameCore/UTF8TextReader.inl"
#include "auto/Platform/Allocator.inl"
#endif
