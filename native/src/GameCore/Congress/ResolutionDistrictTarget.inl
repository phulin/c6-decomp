namespace GameCore::Congress {

// Linux XP2 RVA 0x2c61580
inline const ::Types::Vector<DistrictTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionDistrictTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, DistrictTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress
