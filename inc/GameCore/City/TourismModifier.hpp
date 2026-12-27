#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/GreatWorkObjectTypes.hpp"
#include "GameCore/ImprovementTypes.hpp"

namespace GameCore::City {

struct TourismModifier {
    GameCore::ImprovementTypes m_eImprovement;
    GameCore::GreatWorkObjectTypes m_eGreatWorkObject;
    bool m_bAffectsWonder;
    bool m_bAffectsReligiousTourism;
    int m_iScalingFactor;
    int m_iTourismModifierID;
    AutoVariableString toString() const;
};

} // namespace GameCore::City
