#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Map {

const Instance& GetInstance();
const Instance& Get();
const IInstance& GetInstance(const Interfaces::ICore* pkParent);
const IInstance& Get(const Interfaces::ICore* pkParent);
const IInstance& GetInstance(const Interfaces::ICore& kParent);
const IInstance& Get(const Interfaces::ICore& kParent);
Instance& EditInstance();
Instance& Edit();
void UninitializeUtilities();

} // namespace GameCore::Map
