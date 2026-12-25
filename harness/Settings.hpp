#pragma once

#include "Data/TypedVariantMap.hpp"

// Reads the settings of a game that tools/gametrace/audit.c recorded.
bool ReadSettings(const char* path, Data::TypedVariantMap& settings);
