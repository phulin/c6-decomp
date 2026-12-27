#if AU < 3
#include "GameCore/Map/Terrain/LandmassContinentPair.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Reflection/ReflectionEntry.hpp"
#include "GameCore/Reflection/ReflectionFieldEntry.hpp"
#include "GameCore/Reflection/ReflectionGroup.hpp"
#include "GameEffects/IModifier.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "Localization/ParameterArgument.hpp"
#endif
#if AU < 2
#include "FixedPointT.inl"
#include "GameCore/Game/Signals.inl"
#include "GameCore/Message/SignalBase/CollectorDefault.inl"
#include "GameEffects/EmergencyReference.inl"
#include "GameEffects/Memory/Allocator.inl"
#endif
#if AU < 3
#include "auto/GameCore/Message/Handle.inl"
#include "auto/GameEffects/CollectionParameters.inl"
#include "auto/GameEffects/Collections/SimpleCollection.inl"
#include "auto/GameEffects/DatabaseUtility.inl"
#include "auto/GameEffects/Functions.inl"
#include "auto/GameEffects/ICityInterface.inl"
#include "auto/GameEffects/IModifierObject.inl"
#include "auto/GameEffects/Instance.inl"
#include "auto/GameEffects/MetaDataProvider.inl"
#include "auto/GameEffects/TextProvider.inl"
#include "auto/GameEffects/TypeInfo.inl"
#endif
