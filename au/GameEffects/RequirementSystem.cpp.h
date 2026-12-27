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
#endif
#if AU < 3
#include "auto/GameCore/Message/Handle.inl"
#include "auto/GameEffects/DatabaseUtility.inl"
#include "auto/GameEffects/IModifierObject.inl"
#include "auto/GameEffects/IRequirement.inl"
#include "auto/GameEffects/IRequirementDefinition.inl"
#include "auto/GameEffects/IRequirementFactory.inl"
#include "auto/GameEffects/IRequirementSet.inl"
#include "auto/GameEffects/IRequirementSetDefinition.inl"
#include "auto/GameEffects/Instance.inl"
#include "auto/GameEffects/Logging/Functions.inl"
#include "auto/GameEffects/MetaDataProvider.inl"
#include "auto/GameEffects/RequirementSystem.inl"
#include "auto/GameEffects/TextProvider.inl"
#endif
