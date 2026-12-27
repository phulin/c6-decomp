#if AU < 2
#include "GameCore/Definition/CollectionPropertyBuilder.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/EmergencyAlliance.inl"
#include "GameCore/Definition/EmergencyAllianceText.inl"
#include "GameCore/Definition/EmergencyRewardTiers.inl"
#include "GameCore/Definition/EmergencyReward.inl"
#include "GameCore/Optional.inl"
#include "Platform/StaticHeapAllocator.inl"
#endif
#if AU < 1
#include "String/Base.inl"
#include "String/BasicT.inl"
#include "String/Buffer.inl"
#include "String/TempT.inl"
#include "Types/Ptr64Support/Storage.inl"
#include "Types/ptr64.inl"
#endif
#if AU < 3
#include "auto/GameCore/Definition/EmergencyAlliance.inl"
#include "auto/GameCore/Definition/EmergencyAllianceRewardsPropertyBuilder.inl"
#include "auto/GameCore/Definition/EmergencyReward.inl"
#include "auto/GameCore/Definition/IProperties.inl"
#endif
