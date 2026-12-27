#if AU < 3
#include "GameCore/Map/Continent/Instance.hpp"
#include "GameCore/Map/Player/Visibility/PlayerTypeCount.hpp"
#include "GameCore/Map/SparseComponentIDGridEntry.hpp"
#include "GameCore/Reflection/ReflectionEntry.hpp"
#include "GameCore/Reflection/ReflectionFieldEntry.hpp"
#include "GameCore/Reflection/ReflectionGroup.hpp"
#endif
#if AU < 2
#include "GameCore/Context/Parameters.inl"
#include "GameCore/Context/Configuration.inl"
#include "GameCore/Context/EngineUtilityAccess.inl"
#include "GameCore/Context/Logging.inl"
#include "GameCore/Context/EditGame.inl"
#include "GameCore/Context/ScriptSystem.inl"
#include "Platform/StaticHeapAllocator.inl"
#endif
#if AU < 1
#include "String/TempT.inl"
#include "Types/VectorAt.inl"
#include "Types/VectorCapacity.inl"
#endif
#if AU < 3
#include "auto/GameCore/Context/Globals.inl"
#include "auto/GameCore/Scripting/Manager.inl"
#endif
