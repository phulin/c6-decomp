#include "GameCore/Barbarian/ClansManager.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/BarbarianTribe_MapConditionSet.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"

// Linux XP2 RVA 0x2708f40
int GameCore::Barbarian::ClansManager::GetConversionPointThreshold() const {
    return m_iConversionPointThreshold;
}
