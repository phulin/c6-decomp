#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantKey.hpp"
#ifdef _MSC_VER
// XP2 inlines the 64 player-key assignments in the startup initializer.
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantKeyPairArray.inl"
#else
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantKeyPairArray.hpp"
#endif
#include "Reconstruction/inc/Data/VariantManager.hpp"
#include "au/GameCore/Configuration/Keys.cpp.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ConfigurationKeys_Game.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ConfigurationKeys_Map.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ConfigurationKeys_Player.h"
