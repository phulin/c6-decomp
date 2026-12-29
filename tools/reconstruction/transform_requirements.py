"""Recover the two-player ratio comparisons from the XP2 standing requirements."""

# The getter identifies both the metric and the native storage path. The
# accumulator width differs even between several integer-valued stats.
METRICS = {
    "PlayerBuiltWonder": ("GetNumWonders", "m_WonderRatio", "none"),
    "PlayerGotGreatPerson": ("GetNumGreatPeopleEarned", "m_GreatPersonRatio", "int"),
    "PlayerMilitaryStrengthLead": ("GetMilitaryStrength", "m_StrengthRatio", "int"),
    "PlayerStandingArmyLead": ("GetMilitaryStrength", "m_StrengthRatio", "int"),
    "PlayerPopulationLead": ("GetPopulation", "m_PopulationRatio", "int"),
    "PlayerPillageLead": ("GetNumtTilesPillaged", "m_Ratio", "wide"),
    "PlayerDiploVPLead": ("GetDiplomaticVictoryPoints", "m_Ratio", "wide"),
    "PlayerTourismLead": ("GetTourism", "m_Ratio", "wide"),
    "PlayerExplorationLead": ("GetNumRevealedHexes", "m_ExplorationRatio", "wide"),
    "PlayerFavorLead": ("GetDiplomaticFavor", "m_Ratio", "wide"),
}


def transform(row, body, code):
    prefix = "GameEffects::Requirements::"
    if row["method"] != "Test" or not row["owner"].startswith(prefix):
        return None
    owner = row["owner"].removeprefix(prefix)
    if owner not in METRICS:
        return None
    getter, ratio, width = METRICS[owner]
    if getter not in body or "GetContext()" not in body or "GetSubject()" not in body:
        return None
    calls = [line for line in code if line.startswith("call ")]
    if (sum("::" + getter + "(" in call for call in calls) != 2 or
            sum("::QueryInterface<GameEffects::IPlayerInterface>" in call for call in calls) != 2 or
            sum(line.startswith("mulss ") for line in code) != 2):
        return None
    mutable = width == "wide"
    access = "EditPlayer" if mutable else "GetPlayer"
    includes = ["GameEffects/IModifierObject.hpp", "GameEffects/IPlayerInterface.hpp",
                "GameCore/Player/Instance.hpp", "GameCore/Player/Stats.hpp"]
    args = {"PlayerMilitaryStrengthLead": "m_MilitaryType, false",
            "PlayerStandingArmyLead": "GameCore::DomainTypes::DOMAIN_LAND, true"}.get(owner, "")
    expression = f"PLAYER->GetStats().{getter}({args})"
    if owner == "PlayerFavorLead":
        expression = "GameCore::Player::Congress::Get(PLAYER->GetID()).GetDiplomaticFavor()"
        includes.append("GameCore/Player/Congress.hpp")
    elif owner == "PlayerExplorationLead":
        expression = "PLAYER->EditVisibility().GetNumRevealedHexes()"
        includes.append("GameCore/Map/Player/Visibility/Instance.hpp")
    elif owner == "PlayerTourismLead":
        expression += ".AsFloat()"
        includes.append("FixedPointT.inl")
    elif owner == "PlayerDiploVPLead":
        expression += ".Value().AsInt()"
        includes.append("FixedPointT.inl")

    lines = ["{"]
    for obj in ("Context", "Subject"):
        lines.append(f"    auto* {obj.lower()} = Get{obj}()->QueryInterface<IPlayerInterface>()->{access}();")
    for var, obj in (("a", "context"), ("b", "subject")):
        lines.append(f"    const auto {var} = {expression.replace('PLAYER', obj)};")
    if owner != "PlayerPopulationLead":
        lines.append("    if (a <= 0 && b <= 0) return RequirementState::NotMet;")
    if width == "int":
        lines.extend([
            "    const auto delta = static_cast<unsigned>(a) - b;",
            "    const int magnitude = static_cast<int>(static_cast<int>(delta) < 0 ? 0u - delta : delta);",
            "    if (magnitude < m_MinimumDelta) return RequirementState::NotMet;",
        ])
    elif width == "wide":
        lines.extend([
            "    const auto delta = static_cast<std::int64_t>(a) - static_cast<std::int64_t>(b);",
            "    if ((delta < 0 ? -delta : delta) < m_MinimumDelta) return RequirementState::NotMet;",
        ])
    lines.extend([
        f"    const bool met = {ratio} > 0 ? b >= a * {ratio} : a >= -(b * {ratio});",
        "    return met ? RequirementState::Met : RequirementState::NotMet;",
        "}",
    ])
    return "requirement-player-ratio", "\n".join(lines), includes
