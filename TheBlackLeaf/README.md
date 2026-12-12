# TheBlackLeaf: C++ starter

Drop-in source for the **TheBlackLeaf** Unreal Engine 5.9 project (project name must match the module).

## Install
1. Close the editor. Copy `Source/TheBlackLeaf/*` into your project's `Source/TheBlackLeaf/`
   (do not overwrite the module `.cpp/.h/.Build.cs` if your project already has them; merge the dependencies from `TheBlackLeaf.Build.cs`).
2. Right-click `TheBlackLeaf.uproject` → *Generate Visual Studio project files*, open the `.sln`, build **Development Editor**.
   (If the project was created as Blueprint-only, add a C++ class once from *Tools → New C++ Class*; that creates the module.)
3. In the editor, make:
   - `BP_BlackLeafCharacter` (parent `BlackLeafCharacter`): assign the Input Mapping Context and Input Actions
     (Move = Axis2D, Look = Axis2D, Jump/Sprint/Interact/BuildToggle/Confirm = Digital, Rotate = Axis1D on mouse wheel). Pick a skeletal mesh and animation blueprint.
   - `BP_Building` (parent `BuildingActor`) and set it as **Building Class** on the character's Builder component.
   - A game mode whose Default Pawn is `BP_BlackLeafCharacter`.
   - Place one `DomainManager` in the level.
   - Data Assets: right-click → *Miscellaneous → Data Asset* → `BuildingData` (cottage, field, lumber camp…) and `Recollection`.
     Add the building assets to the character's **Buildable** array.
4. Play: press the Build Toggle key to cycle buildings, left click to place, mouse wheel to rotate.

## Next milestones
Raid system, factions and event cards, HUD (UMG bound to `OnDomainChanged`), villager AI, save/load.
See `Docs/GDD.md`.
