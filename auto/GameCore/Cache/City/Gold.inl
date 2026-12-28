#pragma once
#include "GameCore/Cache/City/Gold.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Cache/City/Instance.hpp"
namespace GameCore::Cache::City {
inline void Gold::Fill(const GameCore::City::Gold *, GameCore::Cache::City::Gold::Values &) {}
}
namespace GameCore::Cache::City {
inline void Gold::Check(const GameCore::City::Gold *, const GameCore::Cache::City::Gold::Values &) {}
}
namespace GameCore::Cache::City {
inline GameCore::Cache::City::Instance * Gold::GetCity() const {
    return m_pkParent;
}
}
namespace GameCore::Cache::City {
inline void Gold::Update(const GameCore::City::Gold *, bool, bool) {}
}
