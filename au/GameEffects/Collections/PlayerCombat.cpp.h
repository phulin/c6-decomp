#if AU < 2
#include "FixedPointT.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Message/SignalBase/CollectorDefault.inl"
#include "GameCore/Message/SignalBase/CollectorInvocation.inl"
#include "GameCore/Message/SignalBase/ProtoSignal.inl"
#include "GameEffects/CaptureCombat.inl"
#endif
#if AU < 3
#include "auto/GameCore/Message/Handle.inl"
#include "auto/GameEffects/CollectionParameters.inl"
#include "auto/GameEffects/Collections/SimpleCollection.inl"
#include "auto/GameEffects/CombatProposals.inl"
#include "auto/GameEffects/DatabaseUtility.inl"
#include "auto/GameEffects/IModifierObject.inl"
#include "auto/GameEffects/IPlayerInterface.inl"
#include "auto/GameEffects/IProposedCombatInterface.inl"
#include "auto/GameEffects/Instance.inl"
#include "auto/GameEffects/MetaDataProvider.inl"
#include "auto/GameEffects/ProposedCombat.inl"
#include "auto/GameEffects/TextProvider.inl"
#include "auto/GameEffects/TypeInfo.inl"
#endif
