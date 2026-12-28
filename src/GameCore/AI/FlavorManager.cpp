#include "FAutoVariableAccess.inl"
#include "AutoVariable/Functions.hpp"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "AutoVariableString.hpp"
#include "GameCore/AI/FlavorManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Serialization/FieldStreams.inl"
#include "Serialization/Functions.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Types/Vector.inl"
#include "GameCore/Definition/AiScoutUse.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "au/GameCore/AI/FlavorManager.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ba680
void FlavorManager::Read(Serialization::IStream& stream) {
    unsigned int version;
    stream >> version;

    int owner;
    stream >> owner;
    m_pPlayer = &Context::Globals::GetPlayer(static_cast<PlayerTypes>(owner));

    stream >> m_activeFlavor;
    stream >> m_personalityFlavor;
}

// Linux XP2 RVA 0x20ba600
void FlavorManager::Write(Serialization::OStream& stream) const {
    const unsigned int version = 1;
    stream << version;
    stream << m_pPlayer->GetID();
    stream << m_activeFlavor;
    stream << m_personalityFlavor;
}

// Linux XP2 RVA 0x20ba6e0
FlavorManager::FlavorManager()
    : m_syncArchive(*this, "AI::Economic", AutoVariable::GetSyncManager()),
      m_pPlayer(nullptr),
      m_personalityFlavor("m_personalityFlavor", m_syncArchive),
      m_activeFlavor("m_activeFlavor", m_syncArchive) {}


} // namespace GameCore::AI

#include "AutoVariableBodies.hpp"

namespace GameCore::AI {
FlavorManager::~FlavorManager() = default;
}
