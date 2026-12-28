#if AU < 3
#include "GameCore/AI/AiMapChange.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/AI/TradeItem.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/CityWarWeariness.hpp"
#include "GameCore/Player/DiplomaticModifierTracker.hpp"
#include "GameCore/Player/IncursionData.hpp"
#include "GameCore/Player/MessageData.hpp"
#include "GameEffects/ArgumentDefinition.hpp"
#include "Localization/ParameterArgument.hpp"
#endif
#if AU < 2
#include "GameCore/Lua/MethodWrapper.inl"
#include "GameCore/Lua/StaticInstance.inl"
#endif
#if AU < 3
#include "auto/GameCore/Diplomacy/Deal/Manager.inl"
#endif
#if AU < 3
#include "auto/GameCore/Lua/IDealManager.inl"
#endif
