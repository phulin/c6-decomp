namespace GameCore::Congress {

// Linux XP2 RVA 0x2c61840
inline const ::Types::Vector<UnitOperationTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionUnitOperationTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, UnitOperationTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress
