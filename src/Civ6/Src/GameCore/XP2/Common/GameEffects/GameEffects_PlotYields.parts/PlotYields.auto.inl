#pragma once
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_PlotYields.h"
namespace GameEffects {
inline PlotYields::PlotYields(GameEffects::Instance & gameEffects)
    : m_GameEffects(gameEffects),
      m_Counter(0),
      m_CollectionItemAddedEvent(),
      m_ObjectHandles(),
      m_Objects() {}
}
inline const GameEffects::ModifierObjectReferenceList & GameEffects::PlotYields::GetCollection() const { return m_Objects; }
inline GameEffects::SignalWithObject & GameEffects::PlotYields::GetCollectionItemAddedEvent() { return m_CollectionItemAddedEvent; }
