namespace GameCore::Congress {

// Linux XP2 RVA 0x2c615c0
inline const ::Types::Vector<PolicyTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionPolicyTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, PolicyTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress
