namespace GameCore::Congress {

// Linux XP2 RVA 0x2c61370
inline const ::Types::Vector<PlayerTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionPlayerTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, PlayerTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress
