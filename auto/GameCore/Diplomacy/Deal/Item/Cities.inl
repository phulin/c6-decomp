#pragma once
#include "GameCore/Diplomacy/Deal/Item/Cities.hpp"
#include "GameCore/Player/Cities.hpp"
namespace GameCore::Diplomacy::Deal::Item {
inline Cities::~Cities() = default;
}
namespace GameCore::Diplomacy::Deal::Item {
inline Cities::Cities() { SetCityID(~0u); }
}
namespace GameCore::Diplomacy::Deal::Item {
inline uint Cities::GetCityID() const { return static_cast<uint>(GetValueType()); }
}
