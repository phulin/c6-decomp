#pragma once

#include "Libraries.hpp"

#include "uint.hpp"

namespace GameCore::Diplomacy::Deal::Item {

enum class Types : uint { NONE = 0, ALL = static_cast<uint>(-990196750), FAVOR = static_cast<uint>(-1992090236), GOLD = 99290615, RESOURCES = static_cast<uint>(-1069574269), CITIES = static_cast<uint>(-746262857), UNITS = 1059848129, AGREEMENTS = static_cast<uint>(-1950382900), TECHNOLOGY = 1493145601, CAPTIVE = static_cast<uint>(-1666338544), GREATWORK = 2069453869, };

} // namespace GameCore::Diplomacy::Deal::Item
