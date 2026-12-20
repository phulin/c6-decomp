#include "GameCore/City/Culture.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"

// Linux XP2 RVA 0x242d6c0
void GameCore::City::Culture::SetNoCultureBorderExpansion(bool bValue) {
    this->m_bNoCultureBorderExpansion = bValue;
}

// Linux XP2 RVA 0x27155b0
int GameCore::City::Culture::GetNextPlot() const {
    return m_iNextBuyablePlot;
}

// Linux XP2 RVA 0x2882d30
bool GameCore::City::Culture::GetNoCultureBorderExpansion() const {
    return m_bNoCultureBorderExpansion;
}
