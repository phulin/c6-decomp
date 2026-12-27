#pragma once
#include "GameEffects/PlotYields.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Objects/PlotYields.hpp"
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
