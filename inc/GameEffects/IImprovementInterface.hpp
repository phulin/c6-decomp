#pragma once

#include "Libraries.hpp"

#include "GameCore/ImprovementTypes.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"
#include "GameEffects/ModifierObjectInterfaceTypeId.hpp"

namespace GameEffects {

class IImprovementInterface : public GameEffects::IModifierObjectInterface {
public:
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual GameCore::ImprovementTypes GetImprovement() const = 0;
};

} // namespace GameEffects
