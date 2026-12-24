# Unit promotion choices

The [function records](functions/promotions.tsv) cover the player selection pools, base grants, experience and rock band state. The [Promote command](unit_commands.md) accepts the final choice externally.

## Setup and offers

Reset clears all four lists. For each unit type with a positive choice limit, it appends a zero-count entry for each promotion with the same class name. Several unit types can append the same promotion. Generation uses class hashes and keeps the [shuffle and ordering rules](espionage.md). Only the first matching count increments when a promotion is selected. Outstanding offers include the full unsigned unit ID.

The unlimited-choice effect adds the resolved unit type once. Removal drops every occurrence. Changes apply when offers are generated and leave outstanding offers alone. Unlimited lists consume no draws. The Promote command still checks prerequisites and existing promotions. A rejected order leaves both the list and unit unchanged.

## Unit manager reset

At 0x2ba4638 XP2 clears the unit container and resets its serial. It
calculates training eligibility before clearing the free-pass lists.
Reset the separate map, formation and subscriber stores at their own
lifecycle boundaries. Reusing a manager clears costs, fuel demands,
disabled flags, district grants and peak count. The multipliers, extra
copies, per-type build charge bonuses and per-class wall attack counts
are resized, preserving their common prefix. Only resolved prerequisite
references replace the corresponding land and naval unlocks.

XP2 first adjusts the whole production cost for speed. A resolved start
era then scales it by the Q8 ratio of 100 minus the production rate to
100. There is no positive minimum. At 0x2ba4dbb reset calls
`InitializeResourceCosts`. This applies speed to each resolved XP2
resource cost even without a strategic resource reference. Missing XP2
rows write zero.

## Base promotions

`AddRandomBasePromotion` scans the promotion definitions in order, compares class hashes and excludes every existing base pair, even a pair with a nonpositive count. It draws once from the remaining indices using a 16-bit bound, including a singleton. A missing type or empty pool consumes no draws. The effect reports success even when the grant returns false and its removal returns false.

Successful grants visit units in roster slot order and apply every missing positive-count base promotion of the matching type in insertion order. Future units use the same list.

At `0x2ba6d63` XP2 copies the matched row to the stack. A positive resulting count changes only the copy and the loop continues to later matches. When the result is nonpositive, `0x2ba6ddc` passes the copy's address to vector erase. At `0x2bab202` the address check skips moving elements if the stack copy lies above the vector, then the end pointer retreats one row. The opposite address order enters the forward copy loop at `0x2bb6350` and reads past the stack temporary. The random grant path inserts new pairs and never reaches the erase case.

## Live experience

On [ordinary creation](starting_grants.md), abilities precede base promotions. An initial level of at least two then grants one threshold of experience. Band reset preserves the parent component ID and clears concert history, sales, limit flags and venue effects. A bonus promotion uses the unit experience level. The performance level is separate.

Village rewards, combat and upgrades share the same Q8 modifiers. A general adjustment stores a fraction of one. An attack adjustment stores a whole percentage and converts to a fraction when queried. The pinned setter increments by one regardless of its argument.

## Evidence

The pinned Linux XP2 module has SHA-256 prefix `a0b6611f45ed28fa`. Static traces supplement `c6-re/docs/linux-player38-post-stats.md` on selection records and band state, and `c6-re/evidence/linux/unit-upgrade-source` on experience transfer.
