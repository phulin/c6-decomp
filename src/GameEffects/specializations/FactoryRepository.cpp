// XP2 GameEffects::FactoryRepository
// Original specialization sites, retained for comparison with the shared template.

// GameEffects::FactoryRepository<unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory> >::Register(unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory> const&)
// src/c6/modifiers/modifier_system.cpp
// // Linux XP2 RVA 0x241b900
// bool ModifierLibrary::Register(std::uint32_t type, const std::shared_ptr<DynamicModifierFactory>& factory) {
//     return factory && factories.emplace(type, factory).second;
// }
