#include <string>

#include "FixedPointT.inl"
#include "GameAttribute.hpp"
#include "TrackedValue.hpp"

// Linux XP2 RVA 0x271b370
std::string GameAttribute::GenerateToolTip() const {
    std::string sToolTip;
    GenerateBaseToolTip(Base(), 0, sToolTip);
    GenerateModifierToolTip(Modifier(), 0, sToolTip, Base().Value());
    return sToolTip;
}
