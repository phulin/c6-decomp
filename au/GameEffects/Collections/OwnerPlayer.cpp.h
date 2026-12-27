#if AU < 3
#include "GameCore/Player/ComponentID.hpp"
#include "GameEffects/ArgumentDefinition.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#endif
#if AU < 2
#include "FixedPointT.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Message/SignalBase/CollectorDefault.inl"
#include "GameCore/Message/SignalBase/CollectorInvocation.inl"
#include "GameCore/Message/SignalBase/ProtoSignal.inl"
#include "GameEffects/EmergencyReference.inl"
#endif
#if AU < 3
#include "auto/GameEffects/CollectionParameters.inl"
#include "auto/GameEffects/Collections/SimpleCollection.inl"
#include "auto/GameEffects/Functions.inl"
#include "auto/GameEffects/IModifierObject.inl"
#include "auto/GameEffects/IPlayerInterface.inl"
#include "auto/GameEffects/TypeInfo.inl"
#endif
