namespace GameCore::Congress {

// Linux XP2 RVA 0x2c61640
inline const ::Types::Vector<ProjectTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionProjectTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, ProjectTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress
