namespace GameCore::Congress {

// Linux XP2 RVA 0x2c61680
inline const ::Types::Vector<GreatWorkObjectTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionGreatWorkObjectTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, GreatWorkObjectTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress
