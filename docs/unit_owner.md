# Unit ownership changes

The Linux XP2 disassembly of `Unit::Manager::ChangeOwner` at `0x26af340`
shows that a transfer replaces the unit. The source stays in its owner's
roster for delayed cleanup. The destination has its own component ID,
which can numerically equal the old one. Key experience state by owner and
ID, and keep it alive for the whole call.

The manager saves promotions in definition order before killing the source.
It initializes an unplaced replacement, restores original ownership and
requests placement with option 1 and validation mask 0 or 16. Only the
second mask permits another plot. A failed allocation writes a null output.
Failed placement marks the replacement for delayed death and still publishes
its pointer. A null source leaves the output untouched.

Successful placement precedes levy, positive source build charges, damage,
formation, promotions, experience and readiness. Zero source build charges
leave the new definition's default in place. Placement determines embarkation.
Movement ends and processing completes before the game signal at offset
`0x1440` with a null city. Output follows the signal.

Use one roster for lifetime and training. The caller supplies health,
experience, reports and signal subscribers. Supply the initialization
callback for levies so that the levy bit reaches creation. The ordinary
path uses [starting grants](starting_grants.md) and inherits its limitations
on initialization, placement and exceptional terrain. Random promotion
choices can consume gameplay draws through experience setters.

[Direct checks](../tests/c6/unit_owner/unit_owner.cpp) use synthetic inputs and no random
promotion choices. They check unchanged RNG, map counts, transfer order,
saved state and failure paths. No engine comparison was performed.
