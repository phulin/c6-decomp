namespace GameCore::Congress {

// Linux XP2 RVA 0x2c61600
inline const ::Types::Vector<GovernmentTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionGovernmentTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, GovernmentTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress
