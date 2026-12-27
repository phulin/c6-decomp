#if AU < 3
#include "GameCore/Map/Continent/Instance.hpp"
#include "GameCore/Map/Player/Visibility/PlayerTypeCount.hpp"
#include "GameCore/Map/SparseComponentIDGridEntry.hpp"
#include "GameCore/Reflection/ReflectionEntry.hpp"
#include "GameCore/Reflection/ReflectionFieldEntry.hpp"
#include "GameCore/Reflection/ReflectionGroup.hpp"
#endif
#if AU < 2
#include "Data/VariantValue.inl"
#include "Data/TypedVariant.inl"
#include "Data/VariantType.inl"
#include "FixedPointT.inl"
#include "GameCore/Context/Parameters.inl"
#include "GameCore/Context/Configuration.inl"
#include "GameCore/Context/EngineUtilityAccess.inl"
#include "GameCore/Context/Logging.inl"
#include "GameCore/Context/EditGame.inl"
#include "GameCore/Context/ScriptSystem.inl"
#include "GameCore/Reporting/Value.inl"
#include "GameCore/Stopwatch.inl"
#endif
#if AU < 3
#include "auto/Data/ArrayVariant.inl"
#include "auto/Data/TypedVariant.inl"
#include "auto/GameCore/Context/Globals.inl"
#include "auto/GameCore/Interfaces/ICvUnknown.inl"
#include "auto/GameCore/Stopwatch.inl"
#include "auto/Platform/SimpleTimer.inl"
#endif
