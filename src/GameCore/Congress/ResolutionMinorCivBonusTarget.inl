namespace GameCore::Congress {

// Linux XP2 RVA 0x2c61700
inline const ::Types::Vector<MinorCivBonusTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionMinorCivBonusTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, MinorCivBonusTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress
