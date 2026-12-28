#pragma once
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Serialization/OStream.hpp"
inline void GameCore::Rules::Appeal::Instance::InitializePostLoad() {
}
inline void GameCore::Rules::Appeal::Instance::Write(::Serialization::OStream &) {}
namespace GameCore::Rules::Appeal {
inline Instance::Instance() : m_uiLastReadVersion(0) {}
}
namespace GameCore::Rules::Appeal {
inline uint Instance::GetID() const { return 0x997e7b28; }
}
