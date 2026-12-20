#include "GameCore/City/Districts.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x2884cb0
Districts::~Districts() { DestroyAll(); }

} // namespace GameCore::City
