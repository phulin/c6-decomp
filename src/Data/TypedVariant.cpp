#include "Data/TypedVariantVectorAccess.inl"
#include "GameCore/CivicTypes.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/TechTypes.hpp"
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
