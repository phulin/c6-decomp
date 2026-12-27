#if AU < 3
#include "GameCore/Map/Terrain/LandmassContinentPair.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Reflection/ReflectionEntry.hpp"
#include "GameCore/Reflection/ReflectionFieldEntry.hpp"
#include "GameCore/Reflection/ReflectionGroup.hpp"
#include "GameEffects/IModifier.hpp"
#include "Localization/ParameterArgument.hpp"
#endif
#if AU < 2
#include "FixedPointT.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Message/SignalBase/CollectorDefault.inl"
#include "GameCore/Message/SignalBase/CollectorInvocation.inl"
#include "GameCore/Message/SignalBase/ProtoSignal.inl"
#include "GameEffects/Registry.inl"
#endif
#if AU < 3
#include "auto/GameCore/Message/Handle.inl"
#include "auto/GameCore/Utilities/Functions.inl"
#include "auto/GameEffects/DatabaseUtility.inl"
#include "auto/GameEffects/Factories/DynamicModifierFactory.inl"
#include "auto/GameEffects/IModifierFactory.inl"
#include "auto/GameEffects/Instance.inl"
#include "auto/GameEffects/Logging/Functions.inl"
#include "auto/GameEffects/MetaDataProvider.inl"
#include "auto/GameEffects/ModifierLibrary.inl"
#include "auto/GameEffects/TextProvider.inl"
#endif
