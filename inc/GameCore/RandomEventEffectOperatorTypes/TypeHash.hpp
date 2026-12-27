#pragma once

#include "Libraries.hpp"

#include "uint.hpp"

namespace GameCore::RandomEventEffectOperatorTypes {

enum class TypeHash : uint { NO_EFFECT_OPERATOR = static_cast<uint>(-1), COMET_STRIKE = 824860262, DROUGHT = static_cast<uint>(-1802361926), FEATURE = static_cast<uint>(-546474877), FIRE = static_cast<uint>(-1850467452), FLOODPLAIN = 1226234548, METEOR_SHOWER = static_cast<uint>(-1847731922), NUCLEAR_ACCIDENT = 962941551, SEA_LEVEL = static_cast<uint>(-2022938822), SOLAR_FLARE = 2005204629, STORM = static_cast<uint>(-114823926), VOLCANO = 838590291, ONE_OFF = static_cast<uint>(-1532674021), };

} // namespace GameCore::RandomEventEffectOperatorTypes
