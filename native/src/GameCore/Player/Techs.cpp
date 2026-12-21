#include "FixedPointT.inl"
#include "GameCore/ParentPtr.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Game/Techs.hpp"
#include "GameAttribute.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/BoostName.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GovernmentTier.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Utilities/Queue.hpp"

#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b8a800
Techs::~Techs() = default;

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2189570
const GameCore::Player::Techs::ResearchQueue & Techs::GetResearchQueue() const {
    return m_kResearchQueue.get();
}

// Linux XP2 RVA 0x2421250
void Techs::ChangeFreeTechBoostWonderEra(int iChange) {
    m_iFreeTechBoostWonderEra.edit() += iChange;
}

// Linux XP2 RVA 0x2422400
void Techs::ChangeModifiedBoost(int iBoost) {
    m_iModifiedBoost.edit() += iBoost;
}

// Linux XP2 RVA 0x2b3d430
GameCore::FixedPoint Techs::GetScienceRateChange() const {
    return m_xScienceRateChange.get();
}

// Linux XP2 RVA 0x2b8a940
void Techs::Uninitialize() {
    m_syncArchive.SetID(0xffffffffu);
}

// Linux XP2 RVA 0x2b8e280
const GameCore::Player::Instance & Techs::GetPlayer() const {
    return *m_pPlayer;
}

// Linux XP2 RVA 0x2b8e6a0
GameCore::Player::Instance & Techs::EditPlayer() {
    return *m_pPlayer;
}

// Linux XP2 RVA 0x2b8e860
int Techs::GetModifiedBoost() const {
    return m_iModifiedBoost.get();
}

// Linux XP2 RVA 0x2b8e8e0
int Techs::GetFreeTechBoostWonderEra() const {
    return m_iFreeTechBoostWonderEra.get();
}

// Linux XP2 RVA 0x2b8acb0
int Techs::GetResearchCost(GameCore::TechTypes eTech) const {
    const auto index = Types::GetIndex(eTech);
    return Game::Techs::Get().GetTechCost(index, false);
}

// Linux XP2 RVA 0x2b8b8d0
int Techs::GetTurnsLeft() const {
    const auto tech = GetResearchingTech();
    return tech == TechTypes::NO_TECH ? -1 : GetTurnsLeft(tech);
}

// Linux XP2 RVA 0x2b8c830
uint Techs::NumTechs() const {
    return Game::Techs::Get().GetNumTechs();
}

namespace Detail {

int CountTechs(const ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>>& known, int repeats) {
    int count = 0;
    for (bool researched : known) count += researched;
    return count + repeats;
}

} // namespace Detail

// Linux XP2 RVA 0x2b8d970
int Techs::GetNumTechsResearched(bool bIncludeRepeatedTechs) const {
    return Detail::CountTechs(m_abHasTech.get(), bIncludeRepeatedTechs ? m_iNumTechsRepeated.get() : 0);
}

// Linux XP2 RVA 0x2b8b9b0
int Techs::EstimateTurnsTo(TechTypes tech) const {
    const auto& definitions = Definitions::GetTechnologyDefinitions();
    const auto& game = Game::Techs::Get();
    if (tech == TechTypes::NO_TECH || HasTech(tech) ||
        !definitions.At(static_cast<unsigned>(tech)) || !game.HasTech(tech)) return 0;

    unsigned total = 0;
    for (auto prereq : game.GetTechPrerequisites(tech)) total += EstimateTurnsTo(prereq);
    const int turns = GetTurnsLeft(tech);
    total += turns < 0 ? 10u * GetResearchCost(tech) : turns;
    return static_cast<int>(total);
}

} // namespace GameCore::Player
