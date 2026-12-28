#if AU < 3
#include "GameCore/AI/AiMapChange.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/AI/TradeItem.hpp"
#include "GameCore/Map/Continent/Instance.hpp"
#include "GameCore/Map/Player/Visibility/PlayerTypeCount.hpp"
#include "GameCore/Map/SparseComponentIDGridEntry.hpp"
#include "GameCore/Player/CityWarWeariness.hpp"
#include "GameCore/Player/DiplomaticModifierTracker.hpp"
#include "GameCore/Player/IncursionData.hpp"
#include "GameCore/Player/MessageData.hpp"
#include "GameCore/Reflection/ReflectionEntry.hpp"
#include "GameCore/Reflection/ReflectionFieldEntry.hpp"
#include "GameCore/Reflection/ReflectionGroup.hpp"
#include "GameEffects/ArgumentDefinition.hpp"
#include "Localization/ParameterArgument.hpp"
#endif
#if AU < 2
#include "Data/VariantValue.inl"
#include "Data/TypedVariant.inl"
#include "Data/TypedVariantKeyedContainer.inl"
#include "Data/TypedVariantMap.inl"
#include "Data/VariantType.inl"
#include "GameCore/Context/Parameters.inl"
#include "GameCore/Context/Configuration.inl"
#include "GameCore/Context/EngineUtilityAccess.inl"
#include "GameCore/Context/Logging.inl"
#include "GameCore/Context/EditGame.inl"
#include "GameCore/Diplomacy/Deal/Instance.inl"
#include "GameCore/Diplomacy/Deal/InstanceProposal.inl"
#include "GameCore/Diplomacy/Deal/InstancePlayers.inl"
#include "Platform/StaticHeapAllocator.inl"
#endif
#if AU < 1
#include "String/PaletteAllocator.inl"
#endif
#if AU < 3
#include "auto/Data/ArrayVariant.inl"
#include "auto/Data/TypedVariant.inl"
#include "auto/GameCore/Context/Globals.inl"
#include "auto/GameCore/Diplomacy/Deal/Instance.inl"
#include "auto/GameCore/Diplomacy/Deal/Item/Instance.inl"
#include "auto/GameCore/Diplomacy/Deal/Manager.inl"
#include "auto/GameCore/Lua/IDeal.inl"
#include "auto/GameCore/Lua/IDealItem.inl"
#endif
#if AU < 3
#include "auto/Data/VariantType.inl"
#endif
