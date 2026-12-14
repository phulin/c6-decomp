// XP2 FixedPointT
// Original specialization sites, retained for comparison with the shared template.

// FixedPointT<8u>::AsInt() const
// src/c6/player_effects/player_effects.cpp
// // Linux XP2 RVA 0x1fccdb0
// Id AsInt(Id amount_q8) { return amount_q8 >> 8; }

// FixedPointT<8u>::operator=(float)
// src/c6/modifiers/modifier_arguments.cpp
// // Linux XP2 RVA 0x1fceb70
// Id LexicalConversion::ToQ8(float value) {
//     const float whole = std::floor(value);
//     const auto truncate = [](float v) {
//         return v >= -2147483648.0f && v < 2147483648.0f ? static_cast<Id>(v) : std::numeric_limits<Id>::min();
//     };
//     const auto fraction = truncate((value - whole) * 256.0f);
//     return static_cast<Id>((std::uint32_t(truncate(whole)) << 8) | (fraction & 255));
// }

// FixedPointT<8u>::Round() const
// src/c6/combat.cpp
// // Linux XP2 RVA 0x206f400
// std::int32_t Strength::RoundedModifier() const
// {
//     return (modifier_q8 >> 8) + ((modifier_q8 >> 7) & 1);
// }

// FixedPointT<8u>::AddClamped(FixedPointT<8u> const&, bool*) const
// src/c6/movement/movement.cpp
// // Linux XP2 RVA 0x294ae50
// int32_t AddClamped(int32_t a, int32_t b, bool* overflow) {
//     const auto sum = static_cast<std::int64_t>(a) + b;
//     const auto result = std::clamp<std::int64_t>(sum, INT32_MIN, INT32_MAX);
//     if (overflow && result != sum) {
//         *overflow = true;
//     }
//     return static_cast<int32_t>(result);
// }
