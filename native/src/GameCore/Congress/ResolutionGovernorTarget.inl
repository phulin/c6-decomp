namespace GameCore::Congress {

// Linux XP2 RVA 0x2c61740
inline const ::Types::Vector<GovernorTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionGovernorTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, GovernorTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress
