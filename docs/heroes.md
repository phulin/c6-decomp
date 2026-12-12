# Hero unit upkeep

The [function records](functions/heroes.tsv) follow the hero call inside
Linux XP2 unit upkeep at `0x2ba79e0`. The individual branches come from
pinned disassembly. Tests use synthetic unit and city state.

Supply the capability and player allowances, converted hero class properties
and a mutable city view for each living player in native order. The end pass
checks the unit owner's allowance and uses wrapped map distance. It skips
fully loyal cities even for negative changes. The city applies the signed Q8
amount through the existing loyalty and conversion logic. Report consumers
receive the requested whole amount after the city updates.

The subsequent unit properties affect melee, ranged and fortification
state independently of the city loop. Melee strength uses the live combat
record. The ranged modifier is stored for a future ranged combat consumer.
The host resolves properties, city and unit lifetimes and event recipients.
The world manager hook at `0x2656140` only collects tracking data and writes
logs. It remains an optional external step.
