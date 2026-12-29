#pragma once
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
namespace GameCore::Types {
inline GameCore::HeroClassTypes GetIndex(GameCore::HeroClassTypes type) {
    return GetTypeIndexT(Definitions::GetHeroClassDefinitions(), type);
}
}
