#include "GameCore/FreeCities/Instance.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"

// Linux XP2 RVA 0x294bbc0
void GameCore::FreeCities::Instance::InitializeSignals() {
}

// Linux XP2 RVA 0x2cb2690
int GameCore::FreeCities::Instance::GetIndex() const {
    return m_cityIndex;
}
