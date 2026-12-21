namespace GameCore::Congress {

// Linux XP2 RVA 0x2c61500
inline const ::Types::Vector<ResourceTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionResourceTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, ResourceTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress
