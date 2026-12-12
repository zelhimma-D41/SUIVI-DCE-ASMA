# The Black Leaf — Game Design Document (draft 1)

**Engine:** Unreal Engine 5.9, C++ core with Blueprint content · **Platform:** PC · **View:** third-person

## Pitch
A modern man wakes in 262 BCE, in the Warring States period, on the edge of the Qin–Zhao war.
He has no army and no title, only his hands and what he remembers. He claims a ruined valley and
turns it into a domain that survives sieges, famine and politics until the age ends.

## Pillars
1. **Live in the domain.** You walk it, build in it, defend it. No god-view menu game.
2. **Memory is power, and a risk.** Modern knowledge makes you strong and makes people suspicious.
3. **War is weather.** Raids and armies arrive on a schedule you can read but not stop.
4. **Small and personal.** Every villager is a named person. Success is a living village, not a map colour.

## Core loop (one season, ~6–8 minutes real time)
Explore and gather → build and assign → talk to villagers/envoys → prepare for the season's threat → survive it → harvest/consequences → spend Insight on a Recollection.

Year = 4 seasons. Campaign = 8 years (262–255 BCE). Winter has no crops and costs fuel.

## Systems
| System | Summary | Source file |
|---|---|---|
| Hero | Third-person movement, interact, build mode, spear/axe combat | `BlackLeafCharacter` |
| Domain | Resources, population, loyalty, suspicion, season clock | `DomainManager` |
| Buildings | Data-driven, placed by the hero, produce per season | `BuildingData`, `BuildingActor`, `BuildPlacementComponent` |
| Recollections | Modern ideas unlocked with Insight, each adds suspicion | `Recollection` |
| Raids | Scripted + random attackers, scouted by watchtowers | (next milestone) |
| Factions | Zhao (suzerain), Qin (rising), outlaws; favour meters | (next milestone) |
| Events | Choice-driven dialogue cards (refugees, tax collector, Changping) | (next milestone) |

## Resources
Grain, Timber, Stone, Iron, Coin. Plus meters: Loyalty, Renown, Suspicion, Insight.

## Recollections (first set)
Crop rotation, iron plough, boiled water and latrines, soap, water wheel, blast furnace, lime mortar, crossbow trigger, squad drill, hemp paper, gunpowder (high suspicion).

## Real history used
- 262 BCE: Qin pushes into Shangdang; Han refugees flee.
- 260 BCE: Battle of Changping, Zhao's army destroyed. Deserters and Qin foragers fill the roads.
- 258–257 BCE: Siege of Handan.
- 256 BCE: Western Zhou falls to Qin.

## Art direction
Ink-wash palette with lacquer black, bronze, cinnabar and jade accents. Stylised low-poly-to-mid-poly environment,
seasonal lighting (jade spring, gold summer, rust autumn, pale winter). Chinese characters used on in-world signs and UI seals.

## Milestones
1. **Vertical slice (4–6 weeks):** hero movement, one valley level, 5 building types, one season loop, one raid, HUD.
2. **Alpha:** all buildings, Recollection tree, 10 events, factions, save/load.
3. **Beta:** full 8-year campaign, combat polish, audio, balancing.

## Open questions
- Combat depth: simple spear fights, or full lock-on action combat?
- Villager AI: do villagers walk to jobs (Mass Entity / simple AI) or only show as counts?
- Multiplayer: none planned.
