#pragma once
#include "GameEffects/Objects/CombatResults.hpp"
#include "GameEffects/Logging/Functions.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"
namespace GameEffects::Objects {
inline CombatResults::CombatResults(const GameCore::Combat::Results * results)
    : m_CombatResults(results) {
    for (int & randomNumber : m_RandNumbers) {
        randomNumber = GameCore::Context::Globals::GetGame()->GetRandNum(
            100, "Random value for CombatResults Object");
    }
}
}
namespace GameEffects::Objects {
inline CombatResults::~CombatResults() = default;
}
