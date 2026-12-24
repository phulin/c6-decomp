namespace GameCore::Congress {

// Linux XP2 RVA 0x2c617c0
inline const ::Types::Vector<BuildingTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionBuildingTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, BuildingTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress
