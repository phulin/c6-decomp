namespace GameCore::Congress {

// Linux XP2 RVA 0x2c616c0
inline const ::Types::Vector<GreatPersonClassTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionGreatPersonClassTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, GreatPersonClassTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress
