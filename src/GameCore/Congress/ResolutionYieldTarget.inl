namespace GameCore::Congress {

// Linux XP2 RVA 0x2c61780
inline const ::Types::Vector<YieldTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionYieldTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, YieldTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress
