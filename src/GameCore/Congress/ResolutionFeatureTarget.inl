namespace GameCore::Congress {

// Linux XP2 RVA 0x2c61800
inline const ::Types::Vector<FeatureTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionFeatureTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, FeatureTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress
