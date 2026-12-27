#include "GameCore/Congress/ResolutionTarget.hpp"
#include "GameCore/Types/Functions.hpp"
#include "au/GameCore/Congress/ResolutionTarget.cpp.h"

namespace GameCore::Congress {

template<class T>
using TargetVector = ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0>>;

template<class T>
void ResolutionTarget::SubmitTarget(PlayerTypes, const T&) {}

// Linux XP2 RVA 0x2c61480
void ResolutionTarget::SubmitTarget(PlayerTypes player, const PlayerTypes& target) {
    SubmitTarget<PlayerTypes>(player, target);
}

// Linux XP2 RVA 0x2c610a0
void ResolutionTarget::SubmitTarget(PlayerTypes player, const ReligionTypes& target) {
    SubmitTarget<ReligionTypes>(player, static_cast<ReligionTypes>(Types::GetHash(target)));
}

// Linux XP2 RVA 0x2c610d0
void ResolutionTarget::SubmitTarget(PlayerTypes player, const ResourceTypes& target) {
    SubmitTarget<ResourceTypes>(player, static_cast<ResourceTypes>(Types::GetHash(target)));
}

// Linux XP2 RVA 0x2c61100
void ResolutionTarget::SubmitTarget(PlayerTypes player, const UnitPromotionClassTypes& target) {
    SubmitTarget<UnitPromotionClassTypes>(player, static_cast<UnitPromotionClassTypes>(Types::GetHash(target)));
}

// Linux XP2 RVA 0x2c61130
void ResolutionTarget::SubmitTarget(PlayerTypes player, const DistrictTypes& target) {
    SubmitTarget<DistrictTypes>(player, static_cast<DistrictTypes>(Types::GetHash(target)));
}

// Linux XP2 RVA 0x2c61160
void ResolutionTarget::SubmitTarget(PlayerTypes player, const PolicyTypes& target) {
    SubmitTarget<PolicyTypes>(player, static_cast<PolicyTypes>(Types::GetHash(target)));
}

// Linux XP2 RVA 0x2c61190
void ResolutionTarget::SubmitTarget(PlayerTypes player, const GovernmentTypes& target) {
    SubmitTarget<GovernmentTypes>(player, static_cast<GovernmentTypes>(Types::GetHash(target)));
}

// Linux XP2 RVA 0x2c611c0
void ResolutionTarget::SubmitTarget(PlayerTypes player, const ProjectTypes& target) {
    SubmitTarget<ProjectTypes>(player, static_cast<ProjectTypes>(Types::GetHash(target)));
}

// Linux XP2 RVA 0x2c611f0
void ResolutionTarget::SubmitTarget(PlayerTypes player, const GreatWorkObjectTypes& target) {
    SubmitTarget<GreatWorkObjectTypes>(player, static_cast<GreatWorkObjectTypes>(Types::GetHash(target)));
}

// Linux XP2 RVA 0x2c61220
void ResolutionTarget::SubmitTarget(PlayerTypes player, const GreatPersonClassTypes& target) {
    SubmitTarget<GreatPersonClassTypes>(player, static_cast<GreatPersonClassTypes>(Types::GetHash(target)));
}

// Linux XP2 RVA 0x2c61250
void ResolutionTarget::SubmitTarget(PlayerTypes player, const MinorCivBonusTypes& target) {
    SubmitTarget<MinorCivBonusTypes>(player, static_cast<MinorCivBonusTypes>(Types::GetHash(target)));
}

// Linux XP2 RVA 0x2c61280
void ResolutionTarget::SubmitTarget(PlayerTypes player, const GovernorTypes& target) {
    SubmitTarget<GovernorTypes>(player, static_cast<GovernorTypes>(Types::GetHash(target)));
}

// Linux XP2 RVA 0x2c612b0
void ResolutionTarget::SubmitTarget(PlayerTypes player, const YieldTypes& target) {
    SubmitTarget<YieldTypes>(player, static_cast<YieldTypes>(Types::GetHash(target)));
}

// Linux XP2 RVA 0x2c612e0
void ResolutionTarget::SubmitTarget(PlayerTypes player, const BuildingTypes& target) {
    SubmitTarget<BuildingTypes>(player, static_cast<BuildingTypes>(Types::GetHash(target)));
}

// Linux XP2 RVA 0x2c61310
void ResolutionTarget::SubmitTarget(PlayerTypes player, const FeatureTypes& target) {
    SubmitTarget<FeatureTypes>(player, static_cast<FeatureTypes>(Types::GetHash(target)));
}

// Linux XP2 RVA 0x2c61340
void ResolutionTarget::SubmitTarget(PlayerTypes player, const UnitOperationTypes& target) {
    SubmitTarget<UnitOperationTypes>(player, static_cast<UnitOperationTypes>(Types::GetHash(target)));
}

// Linux XP2 RVA 0x2c614b0
const TargetVector<PlayerTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, PlayerTypes value) {
    return GetPossibleResolutionTargetsFor<PlayerTypes>(player, value);
}

// Linux XP2 RVA 0x2c61380
const TargetVector<ReligionTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, ReligionTypes value) {
    return GetPossibleResolutionTargetsFor<ReligionTypes>(player, value);
}

// Linux XP2 RVA 0x2c61390
const TargetVector<ResourceTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, ResourceTypes value) {
    return GetPossibleResolutionTargetsFor<ResourceTypes>(player, value);
}

// Linux XP2 RVA 0x2c613a0
const TargetVector<UnitPromotionClassTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, UnitPromotionClassTypes value) {
    return GetPossibleResolutionTargetsFor<UnitPromotionClassTypes>(player, value);
}

// Linux XP2 RVA 0x2c613b0
const TargetVector<DistrictTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, DistrictTypes value) {
    return GetPossibleResolutionTargetsFor<DistrictTypes>(player, value);
}

// Linux XP2 RVA 0x2c613c0
const TargetVector<PolicyTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, PolicyTypes value) {
    return GetPossibleResolutionTargetsFor<PolicyTypes>(player, value);
}

// Linux XP2 RVA 0x2c613d0
const TargetVector<GovernmentTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, GovernmentTypes value) {
    return GetPossibleResolutionTargetsFor<GovernmentTypes>(player, value);
}

// Linux XP2 RVA 0x2c613e0
const TargetVector<ProjectTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, ProjectTypes value) {
    return GetPossibleResolutionTargetsFor<ProjectTypes>(player, value);
}

// Linux XP2 RVA 0x2c613f0
const TargetVector<GreatWorkObjectTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, GreatWorkObjectTypes value) {
    return GetPossibleResolutionTargetsFor<GreatWorkObjectTypes>(player, value);
}

// Linux XP2 RVA 0x2c61400
const TargetVector<GreatPersonClassTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, GreatPersonClassTypes value) {
    return GetPossibleResolutionTargetsFor<GreatPersonClassTypes>(player, value);
}

// Linux XP2 RVA 0x2c61410
const TargetVector<MinorCivBonusTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, MinorCivBonusTypes value) {
    return GetPossibleResolutionTargetsFor<MinorCivBonusTypes>(player, value);
}

// Linux XP2 RVA 0x2c61420
const TargetVector<GovernorTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, GovernorTypes value) {
    return GetPossibleResolutionTargetsFor<GovernorTypes>(player, value);
}

// Linux XP2 RVA 0x2c61430
const TargetVector<YieldTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, YieldTypes value) {
    return GetPossibleResolutionTargetsFor<YieldTypes>(player, value);
}

// Linux XP2 RVA 0x2c61440
const TargetVector<BuildingTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, BuildingTypes value) {
    return GetPossibleResolutionTargetsFor<BuildingTypes>(player, value);
}

// Linux XP2 RVA 0x2c61450
const TargetVector<FeatureTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, FeatureTypes value) {
    return GetPossibleResolutionTargetsFor<FeatureTypes>(player, value);
}

// Linux XP2 RVA 0x2c61460
const TargetVector<UnitOperationTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, UnitOperationTypes value) {
    return GetPossibleResolutionTargetsFor<UnitOperationTypes>(player, value);
}

// Linux XP2 RVA 0x2c61e70
template void ResolutionTarget::SubmitTarget<ReligionTypes>(PlayerTypes, const ReligionTypes&);

// Linux XP2 RVA 0x2c61e80
template void ResolutionTarget::SubmitTarget<ResourceTypes>(PlayerTypes, const ResourceTypes&);

// Linux XP2 RVA 0x2c61e90
template void ResolutionTarget::SubmitTarget<UnitPromotionClassTypes>(PlayerTypes, const UnitPromotionClassTypes&);

// Linux XP2 RVA 0x2c61ea0
template void ResolutionTarget::SubmitTarget<DistrictTypes>(PlayerTypes, const DistrictTypes&);

// Linux XP2 RVA 0x2c61eb0
template void ResolutionTarget::SubmitTarget<PolicyTypes>(PlayerTypes, const PolicyTypes&);

// Linux XP2 RVA 0x2c61ec0
template void ResolutionTarget::SubmitTarget<GovernmentTypes>(PlayerTypes, const GovernmentTypes&);

// Linux XP2 RVA 0x2c61ed0
template void ResolutionTarget::SubmitTarget<ProjectTypes>(PlayerTypes, const ProjectTypes&);

// Linux XP2 RVA 0x2c61ee0
template void ResolutionTarget::SubmitTarget<GreatWorkObjectTypes>(PlayerTypes, const GreatWorkObjectTypes&);

// Linux XP2 RVA 0x2c61ef0
template void ResolutionTarget::SubmitTarget<GreatPersonClassTypes>(PlayerTypes, const GreatPersonClassTypes&);

// Linux XP2 RVA 0x2c61f00
template void ResolutionTarget::SubmitTarget<MinorCivBonusTypes>(PlayerTypes, const MinorCivBonusTypes&);

// Linux XP2 RVA 0x2c61f10
template void ResolutionTarget::SubmitTarget<GovernorTypes>(PlayerTypes, const GovernorTypes&);

// Linux XP2 RVA 0x2c61f20
template void ResolutionTarget::SubmitTarget<YieldTypes>(PlayerTypes, const YieldTypes&);

// Linux XP2 RVA 0x2c61f30
template void ResolutionTarget::SubmitTarget<BuildingTypes>(PlayerTypes, const BuildingTypes&);

// Linux XP2 RVA 0x2c61f40
template void ResolutionTarget::SubmitTarget<FeatureTypes>(PlayerTypes, const FeatureTypes&);

// Linux XP2 RVA 0x2c61f50
template void ResolutionTarget::SubmitTarget<UnitOperationTypes>(PlayerTypes, const UnitOperationTypes&);

// Linux XP2 RVA 0x2c626e0
template void ResolutionTarget::SubmitTarget<PlayerTypes>(PlayerTypes, const PlayerTypes&);

} // namespace GameCore::Congress

#include "Types/Vector.inl"

namespace GameCore::Congress {

template<class T>
const TargetVector<T>& ResolutionTarget::GetPossibleResolutionTargetsFor(PlayerTypes, T) {
    static const TargetVector<T> kEmptyVector;
    return kEmptyVector;
}

// Linux XP2 RVA 0x2c61f60
template const TargetVector<ReligionTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor<ReligionTypes>(PlayerTypes, ReligionTypes);

// Linux XP2 RVA 0x2c61fe0
template const TargetVector<ResourceTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor<ResourceTypes>(PlayerTypes, ResourceTypes);

// Linux XP2 RVA 0x2c62060
template const TargetVector<UnitPromotionClassTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor<UnitPromotionClassTypes>(PlayerTypes, UnitPromotionClassTypes);

// Linux XP2 RVA 0x2c620e0
template const TargetVector<DistrictTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor<DistrictTypes>(PlayerTypes, DistrictTypes);

// Linux XP2 RVA 0x2c62160
template const TargetVector<PolicyTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor<PolicyTypes>(PlayerTypes, PolicyTypes);

// Linux XP2 RVA 0x2c621e0
template const TargetVector<GovernmentTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor<GovernmentTypes>(PlayerTypes, GovernmentTypes);

// Linux XP2 RVA 0x2c62260
template const TargetVector<ProjectTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor<ProjectTypes>(PlayerTypes, ProjectTypes);

// Linux XP2 RVA 0x2c622e0
template const TargetVector<GreatWorkObjectTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor<GreatWorkObjectTypes>(PlayerTypes, GreatWorkObjectTypes);

// Linux XP2 RVA 0x2c62360
template const TargetVector<GreatPersonClassTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor<GreatPersonClassTypes>(PlayerTypes, GreatPersonClassTypes);

// Linux XP2 RVA 0x2c623e0
template const TargetVector<MinorCivBonusTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor<MinorCivBonusTypes>(PlayerTypes, MinorCivBonusTypes);

// Linux XP2 RVA 0x2c62460
template const TargetVector<GovernorTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor<GovernorTypes>(PlayerTypes, GovernorTypes);

// Linux XP2 RVA 0x2c624e0
template const TargetVector<YieldTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor<YieldTypes>(PlayerTypes, YieldTypes);

// Linux XP2 RVA 0x2c62560
template const TargetVector<BuildingTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor<BuildingTypes>(PlayerTypes, BuildingTypes);

// Linux XP2 RVA 0x2c625e0
template const TargetVector<FeatureTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor<FeatureTypes>(PlayerTypes, FeatureTypes);

// Linux XP2 RVA 0x2c62660
template const TargetVector<UnitOperationTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor<UnitOperationTypes>(PlayerTypes, UnitOperationTypes);

// Linux XP2 RVA 0x2c626f0
template const TargetVector<PlayerTypes>& ResolutionTarget::GetPossibleResolutionTargetsFor<PlayerTypes>(PlayerTypes, PlayerTypes);

} // namespace GameCore::Congress
