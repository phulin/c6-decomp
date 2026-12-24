# Unit pillage and repair

The direct eligibility queries can examine another
plot. Start uses the actor's location. All four handlers request removal of
the queue node, even when the target disappears before execution.

## Legality and effects

* Pillage requires a mobile combat unit outside the air domain. Embarked
  units need permission to fight while embarked. An owned target requires
  war. A bribed tribe also checks the clan exclusion list. Full movement
  suffices even if it falls short of the configured cost. Otherwise the
  unit needs at least the cost, normally 3 moves or 1 for advanced pillaging.
  Visibility-only skips that final test. XP2 rejects impassable plots. It
  previews positive totals in science, gold, culture, faith and healing
  order before the final movement check. The inactive base handler
  previews the base kind alone and omits the impassability check.
* Pillage records the start and increments the player's score counter
  before resolving a district target. The selector uses base cost. The
  [city setters](pillage.md) change the selected building, or the district
  once no building qualifies.
* Improvement damage or repair changes the yield map's pillaged flag.
  The setter ignores unchanged flags and impassable plots. It dispatches
  the improvement callback, runs the repair boosts on repair, and updates
  the owner's resource account. A named attacker can trigger an owner
  notification when both improvement definition and owning city resolve.
  Appeal updates depend on visibility messaging.
* Repair requires moves and a positive build charge. Only when every valid
  build row is repair-only does an ordinary improvement require a matching
  unit hash. Industries and corporations bypass that filter. The actor
  may repair unowned land, its own land or its subject's land. XP2 rejects
  flooding on both paths and a relevant active drought on full validation.
  A repair finishes moves without consuming a charge.
* Route pillage uses the war, bribe and cost rules but excludes districts
  and skips the terrain gate. Route repair excludes Great People and
  ignores ownership. Neither route action awards plunder. Route types
  are signed bytes in map index order. Connectivity receives the six
  direction mask after a flag transition.

## Rewards

The pillage signal receives unit, improvement, building, district and
plot index. The operation then resolves the owning city, applies local or
foreign loyalty, and checks for wartime healing from converted unit property
`0x2c0247e5`. Missing cities skip both effects. The handler reads advanced
pillaging again, spends movement and awards plunder.

The comparisons at `0x2b329ca`
and `0x2b32a7a` use the improvement or district type value passed in by
the caller. Even district extras use the improvement
index at `0x28df460` and the improvement percentage at `0x28df49e`.
Healing skips escalation. The healing total controls whether to heal,
but the actual damage change recomputes the base amount alone. Each
positive kind can also grant the [unit religion](religion_modifiers.md)
faith bonus. A nonzero district bonus takes precedence on a district.

The joint-war callback returns partners in native order and the sharing
percentage. An absent callback means no partners. The [records](functions/unit_pillage.tsv)
distinguish active handlers and base checks.

## Evidence

| Farm action | Location | Damage | Charges | Movement Q8 |
|---|---|---|---|---|
| Pillage | (28, 17) | 35 → 0 | 0 → 0 | 512 → 0 |
| Repair | (19, 11) | 0 → 0 | 1 → 1 | 512 → 0 |

Both finished awake with zero timer and no delayed death. The game sync
stream retained seed 3017048674, 601 calls, no resets or locks, and its
synchronous flag. The archived gameplay database gives the Farm 50 healing. The handlers draw no RNG directly. Subscribers can.

The primary Linux evidence is under `c6-re/evidence/linux/` in
`builder-repair-source.json`, `builder-repair-callback-source.json`,
`builder-repair-vtable-relocations.txt`, `pillage-source/`,
`pillage-callbacks/` and `pillage-plunder/`. The inventory and disassembly
of the pinned XP2 module supply the route and inactive base handlers,
target widths, PLT destinations and arithmetic branches. The verified
SHA-256 is `a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.
