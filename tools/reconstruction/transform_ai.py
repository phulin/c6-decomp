"""Restore native AI player, archive and agenda calls from simulator bodies."""

import re


PLAYER = "GameCore/Player/Instance.hpp"
TRACKED = "FAutoVariableAccess.inl"
GLOBAL_AI = "Context::Globals::GetGame()->GetGlobalAi()"


def agenda(owner, body):
    """Keep the handler acquisition phase ahead of the queries in multi-list methods."""
    headers = [PLAYER]
    if "GetGlobalAi()" in body:
        headers += ["GameCore/AI/GlobalAi.hpp", "GameCore/Context/Globals.hpp", "GameCore/Game/Instance.hpp"]
    if owner in ("CityPlanner", "GrandStrategic"):
        queries = re.findall(r"apply\(ai.Get(\w+)Handler\(\), (\w+(?:\.edit\(\))?)\);", body)
        if len(queries) != (4 if owner == "CityPlanner" else 8):
            return None
        player = "m_player" if owner == "CityPlanner" else "m_pPlayer"
        lines = []
        calls = []
        for name, target in queries:
            local = name[0].lower() + name[1:] + "Handler"
            lines.append(f"auto& {local} = {GLOBAL_AI}.Get{name}Handler();")
            calls.append(f"{local}.ExecuteAgendaQuery({target}, agenda, {player}->GetHandicap());")
        if owner == "GrandStrategic":
            calls.extend(["m_victoryManager.edit().AddPlayerAgenda(agenda);",
                          "m_cityPlanner.edit().AddPlayerAgenda(agenda);"])
        body = "{\n    " + "\n    ".join(lines + calls) + "\n}"
    elif owner == "CultureAi":
        body = body.replace(f"    auto& global = {GLOBAL_AI};\n", "").replace("global.Get", GLOBAL_AI + ".Get")
    elif owner == "CityBuild":
        headers += ["GameCore/Player/Manager.hpp", "GameCore/City/Instance.hpp"]
        body = body.replace("*manager().m_pkPlayer", "Player::Manager::GetInstance().GetPlayer(m_pCity->GetOwner())")
        body = body.replace("eventHandles()", "m_eventHandles.edit()")
    elif owner == "Economic":
        body = body.replace("    if (!m_savingWeights.m_value.empty())\n    ", "")
        body = body.replace("m_savingWeights.m_value", "m_savingWeights.get()")
        body = body.replace("m_totalSavingWeight.edit()", "m_totalSavingWeight")
        headers += ["Types/Vector.inl"]
    elif owner == "Military":
        headers += ["GameCore/Definition/Agenda.hpp", "GameCore/Definitions/Functions.hpp",
                    "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl",
                    "GameCore/AI/Operation/TeamDefinition.hpp", "GameCore/AI/Operation/TeamRequirement.hpp",
                    "GameCore/AI/Operation/Operation.hpp"]
        body = re.sub(r"    (?:const HandicapTypes handicap|m_syncArchive.variables).*\n", "", body)
        body = body.replace("GetAllowedOperationTypes()", "m_allowedOperationTypes.edit()")
        body = body.replace("m_perWarOperationTypes,", "m_perWarOperationTypes.edit(),")
        body = body.replace("m_defaultUnitPreferences,", "m_defaultUnitPreferences.edit(),")
        body = body.replace("GetScoutUses()", "m_scoutUsePreferences.edit().edit()")
        body = body.replace(", handicap);", ", m_player->GetHandicap());")
    elif owner not in ("BehaviorTree::Manager", "BoostManager", "Diplomatic", "Homeland",
                       "Research", "Tactical", "VictoryStrategy"):
        return None
    body = re.sub(r"HandicapTypes\{(\w+)(->|\.)difficulty\}", r"\1\2GetHandicap()", body)
    if owner in ("VictoryStrategy", "CultureAi"):
        headers.append("GameCore/ParentPtr.inl")
    if owner in ("Diplomatic", "Research", "GrandStrategic", "Military"):
        headers.append("GameCore/IndexList.inl")
    if ".edit()" in body:
        headers.append(TRACKED)
    return "ai-agenda", body, headers


def transform(row, body, code):
    if not row["owner"].startswith("GameCore::AI::"):
        return None
    owner = row["owner"][len("GameCore::AI::"):]
    method = row["method"]
    calls = {name for line in code if line.startswith(("call ", "jmp "))
             for name in re.findall(r"::(\w+)\(", line)}
    if method == "AddPlayerAgenda" and "difficulty" in body and "GetHandicap" in calls:
        return agenda(owner, body)
    if method in ("InitArchive", "InitializeArchive") and "m_syncArchive.SetID" in body and "SetID" in calls:
        headers = [PLAYER, "GameCore/Player/ComponentID.hpp"]
        if owner in ("CultureAi", "Governors"):
            headers.append("GameCore/ParentPtr.inl")
        if owner in ("Operation::Operation", "Targets"):
            headers.append(TRACKED)
        if owner in ("Military", "BehaviorTree::Manager"):
            headers.append("FAutoArchiveHeader.hpp")
        if owner == "BehaviorTree::Manager":
            body = body.replace("GameCore::PlayerTypes(m_player->id)", "m_player->GetID()")
        elif owner == "Operation::Operation":
            body = body.replace("GameCore::PlayerTypes(m_player ? m_player->GetID() : -1)",
                                "m_player ? m_player->GetID() : PlayerTypes::NO_PLAYER")
            body = body.replace("m_controlId.m_value", "m_controlId.get()")
        else:
            if owner not in ("Control::Manager", "CultureAi", "Economic", "Espionage", "Governors",
                             "Homeland", "Military", "Planning::Manager", "Religious", "Research",
                             "Tactical", "Targets"):
                return None
            player = re.search(r"(m_pPlayer|m_player|owner)->IsParticipant\(\)", body)
            component = re.search(r"Player::ComponentID::(AI_\w+)", body)
            if not player or not component:
                return None
            field = "m_player" if owner == "Control::Manager" else player[1]
            body = ("{\n    m_syncArchive.SetID(" + field + "->IsParticipant()\n"
                    "        ? Player::ComponentID{" + field + "->GetID(), 0, Player::ComponentID::" +
                    component[1] + "}.GetBits()\n        : UINT32_MAX);\n")
            if owner == "Military":
                body += "    m_syncArchive.getHeader().SetPriority(4);\n"
            elif owner == "Targets":
                body += "    m_knowledgeBase.edit().InitLogging();\n"
            elif owner == "Control::Manager":
                headers.append("Types/Vector.inl")
                body += ("    m_activationFunctions.clear();\n    m_turnFunctions.clear();\n"
                         "    m_deactivationFunctions.clear();\n")
            body += "}"
        return "ai-archive", body, headers
    if method in ("GetOwner", "GetPlayerId") and "GetID" in calls and owner in (
            "Religious", "Diplomatic", "Economic", "Research", "Espionage"):
        player = "m_pPlayer" if owner in ("Diplomatic", "Research") else "m_player"
        return "ai-owner", "{\n    return " + player + "->GetID();\n}", [PLAYER]
    if owner == "Research" and "GetTechs" in calls and method in ("HasTech", "HasTechBoostFor", "GetCurrentResearch"):
        body = body.replace("researchUpkeep(*m_pPlayer).tech_rules, static_cast<int>(tech)", "tech")
        body = body.replace("TechTypes{m_pPlayer->GetTechs()->GetResearchingTech()}", "m_pPlayer->GetTechs()->GetResearchingTech()")
        body = body.replace("GetTechs()->", "GetTechs().")
        return "ai-research", body, [PLAYER, "GameCore/Player/Techs.hpp"]
    if owner == "DiplomaticSupport":
        if method in ("AtWar", "AtPeace") and "IsAtWarWith" in calls:
            body = body.replace("GetDiplomacy()->at_war.at", "IsAtWarWith")
            return "ai-war", body, [PLAYER]
        if method in ("HasMaxInfluence", "NotMaxInfluence") and "GetSuzerain" in calls:
            op = "==" if method == "HasMaxInfluence" else "!="
            body = "{\n    return opponent.GetInfluence().GetSuzerain() " + op + " owner.GetID();\n}"
            return "ai-influence", body, [PLAYER, "GameCore/Player/Influence.hpp"]
    return None
