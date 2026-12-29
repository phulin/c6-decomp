#pragma once
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
namespace GameCore::Congress {
inline void ResolutionTarget::SubmitTarget(PlayerTypes player, const PlayerTypes& target) {
    SubmitTarget<PlayerTypes>(player, target);
}
}
namespace GameCore::Congress {
inline void ResolutionTarget::SubmitTarget(PlayerTypes player, const ReligionTypes& target) {
    SubmitTarget<ReligionTypes>(player, static_cast<ReligionTypes>(Types::GetHash(target)));
}
}
namespace GameCore::Congress {
inline void ResolutionTarget::SubmitTarget(PlayerTypes player, const ResourceTypes& target) {
    SubmitTarget<ResourceTypes>(player, static_cast<ResourceTypes>(Types::GetHash(target)));
}
}
namespace GameCore::Congress {
inline void ResolutionTarget::SubmitTarget(PlayerTypes player, const UnitPromotionClassTypes& target) {
    SubmitTarget<UnitPromotionClassTypes>(player, static_cast<UnitPromotionClassTypes>(Types::GetHash(target)));
}
}
namespace GameCore::Congress {
inline void ResolutionTarget::SubmitTarget(PlayerTypes player, const DistrictTypes& target) {
    SubmitTarget<DistrictTypes>(player, static_cast<DistrictTypes>(Types::GetHash(target)));
}
}
namespace GameCore::Congress {
inline void ResolutionTarget::SubmitTarget(PlayerTypes player, const PolicyTypes& target) {
    SubmitTarget<PolicyTypes>(player, static_cast<PolicyTypes>(Types::GetHash(target)));
}
}
namespace GameCore::Congress {
inline void ResolutionTarget::SubmitTarget(PlayerTypes player, const GovernmentTypes& target) {
    SubmitTarget<GovernmentTypes>(player, static_cast<GovernmentTypes>(Types::GetHash(target)));
}
}
namespace GameCore::Congress {
inline void ResolutionTarget::SubmitTarget(PlayerTypes player, const ProjectTypes& target) {
    SubmitTarget<ProjectTypes>(player, static_cast<ProjectTypes>(Types::GetHash(target)));
}
}
namespace GameCore::Congress {
inline void ResolutionTarget::SubmitTarget(PlayerTypes player, const GreatWorkObjectTypes& target) {
    SubmitTarget<GreatWorkObjectTypes>(player, static_cast<GreatWorkObjectTypes>(Types::GetHash(target)));
}
}
namespace GameCore::Congress {
inline void ResolutionTarget::SubmitTarget(PlayerTypes player, const GreatPersonClassTypes& target) {
    SubmitTarget<GreatPersonClassTypes>(player, static_cast<GreatPersonClassTypes>(Types::GetHash(target)));
}
}
namespace GameCore::Congress {
inline void ResolutionTarget::SubmitTarget(PlayerTypes player, const MinorCivBonusTypes& target) {
    SubmitTarget<MinorCivBonusTypes>(player, static_cast<MinorCivBonusTypes>(Types::GetHash(target)));
}
}
namespace GameCore::Congress {
inline void ResolutionTarget::SubmitTarget(PlayerTypes player, const GovernorTypes& target) {
    SubmitTarget<GovernorTypes>(player, static_cast<GovernorTypes>(Types::GetHash(target)));
}
}
namespace GameCore::Congress {
inline void ResolutionTarget::SubmitTarget(PlayerTypes player, const YieldTypes& target) {
    SubmitTarget<YieldTypes>(player, static_cast<YieldTypes>(Types::GetHash(target)));
}
}
namespace GameCore::Congress {
inline void ResolutionTarget::SubmitTarget(PlayerTypes player, const BuildingTypes& target) {
    SubmitTarget<BuildingTypes>(player, static_cast<BuildingTypes>(Types::GetHash(target)));
}
}
namespace GameCore::Congress {
inline void ResolutionTarget::SubmitTarget(PlayerTypes player, const FeatureTypes& target) {
    SubmitTarget<FeatureTypes>(player, static_cast<FeatureTypes>(Types::GetHash(target)));
}
}
namespace GameCore::Congress {
inline void ResolutionTarget::SubmitTarget(PlayerTypes player, const UnitOperationTypes& target) {
    SubmitTarget<UnitOperationTypes>(player, static_cast<UnitOperationTypes>(Types::GetHash(target)));
}
}
