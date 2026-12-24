namespace GameCore::Congress {

// Linux XP2 RVA 0x2c61540
inline const ::Types::Vector<UnitPromotionClassTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionUnitPromotionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, UnitPromotionClassTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress
