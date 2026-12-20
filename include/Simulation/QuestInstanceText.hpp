#pragma once

#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Quest.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Quests/QuestData.hpp"
#include "Simulation/QuestText.hpp"

namespace Simulation::Quests {

template<class Logic, class GetTargets, class Append>
void InstanceText(const Logic& logic, const GameCore::Quests::QuestData& data, String::Basic& output,
                  const char* (GameCore::Definition::Quest::*key)() const, GetTargets targets, Append append) {
    questText.Clear(output);
    const auto& quests = GameCore::Definitions::GetQuestDefinitions();
    const auto* quest = quests.Find(GameCore::Utilities::MakeHash(logic.Logic::GetTypeName()));
    if (!quest || !(quest->*key)()) return;
    const auto* target = targets().At(static_cast<unsigned>(data.m_iPrimaryParameter));
    if (!target) return;
    auto label = Localization::Lookup((quest->*key)());
    append(label, *target);
    questText.Assign(output, std::move(label));
}

} // namespace Simulation::Quests
