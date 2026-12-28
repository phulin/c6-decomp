#if AU < 3
#include "GameCore/Map/Continent/Instance.hpp"
#include "GameCore/Map/Player/Visibility/PlayerTypeCount.hpp"
#include "GameCore/Map/SparseComponentIDGridEntry.hpp"
#include "GameCore/Reflection/ReflectionEntry.hpp"
#include "GameCore/Reflection/ReflectionFieldEntry.hpp"
#include "GameCore/Reflection/ReflectionGroup.hpp"
#endif
#if AU < 2
#include "FixedPointT.inl"
#include "GameCore/Context/Parameters.inl"
#include "GameCore/Context/Configuration.inl"
#include "GameCore/Context/EngineUtilityAccess.inl"
#include "GameCore/Context/Logging.inl"
#include "GameCore/Context/EditGame.inl"
#include "GameCore/Context/ScriptSystem.inl"
#endif
#if AU < 3
#include "auto/GameCore/Context/Globals.inl"
#include "auto/GameCore/Diplomacy/AI/AiStateInformation.inl"
#include "auto/GameCore/Diplomacy/Statement/Instance.inl"
#include "auto/GameCore/Utilities/Functions.inl"
#endif
#if AU < 3
#include "auto/GameCore/Diplomacy/Statement/Greeting.inl"
#endif
