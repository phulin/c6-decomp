namespace GameCore::Congress {

// Linux XP2 RVA 0x2c614c0
inline const ::Types::Vector<ReligionTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionReligionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, ReligionTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress
