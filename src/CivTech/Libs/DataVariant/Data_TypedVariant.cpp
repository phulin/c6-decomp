#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantVectorAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "au/Data/TypedVariant.cpp.h"

#include <cstring>

namespace Data {

template const int* TypedVariant::GetAs<int>() const;
template const GameCore::Player::ComponentID* TypedVariant::GetAs<GameCore::Player::ComponentID>() const;
template const char* TypedVariant::GetAs<const char>() const;
template const GameCore::PlotCoord* TypedVariant::GetAs<GameCore::PlotCoord>() const;
template const char* TypedVariant::GetAs<char>() const;
template const GameCore::TechTypes* TypedVariant::GetAs<GameCore::TechTypes>() const;
template const GameCore::CivicTypes* TypedVariant::GetAs<GameCore::CivicTypes>() const;
template const void* TypedVariant::GetAs<void>() const;

} // namespace Data
