#if AU < 2
#include "FixedPointT.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Message/SignalBase/CollectorDefault.inl"
#include "GameCore/Message/SignalBase/CollectorInvocation.inl"
#include "GameCore/Message/SignalBase/ProtoSignal.inl"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/RequirementLibrary.inl"
#include "MSVC2012.inl"
#endif
#if AU < 1
#include "GameEffects/ArgumentProcessor.inl"
#endif
#if AU < 3
#include "auto/GameCore/Message/Handle.inl"
#include "auto/GameEffects/ArgumentProcessor.inl"
#include "auto/GameEffects/DatabaseUtility.inl"
#include "auto/GameEffects/IRequirement.inl"
#include "auto/GameEffects/IRequirementSet.inl"
#include "auto/GameEffects/Instance.inl"
#include "auto/GameEffects/MetaDataProvider.inl"
#include "auto/GameEffects/RequirementSystem.inl"
#include "auto/GameEffects/TextProvider.inl"
#include "auto/GameEffects/TypeInfo.inl"
#include "auto/GameEffects/TypeInfoArgument.inl"
#endif
