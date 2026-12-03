# SANGRAM — Unreal Engine 5 foundation

This folder starts a separate Unreal Engine 5 project. The existing Godot Android prototype is retained; it is not represented as a 4K Unreal build.

## Project target
- Engine family: Unreal Engine 5 (project association 5.6)
- First playable slice: Central India-inspired village map, third-person soldier, one weapon, touch HUD, offline bots.
- Visual target: realistic materials, high-quality character/weapon assets, animation, lighting and atmosphere. 4K is the art-quality target; Android must use device-scaled rendering rather than forcing native 4K on phones.
- Mobile target: Android ARM64, balanced mobile rendering profile. Desktop preview can use higher-quality assets and lighting.
- Branding: DevaCore Studio / SANGRAM.

## Current status
This is a source/configuration foundation only. It is not yet validated in Unreal Editor, has no final soldier/weapon/map assets, and no Unreal Android APK has been built. Unreal Engine 5.6 plus Android toolchain is required to compile, cook and package.

## Milestones
1. Open SANGRAM.uproject in Unreal Engine 5.6 and generate project files.
2. Add third-person character, Enhanced Input mobile controls, camera/ADS, weapon firing/reload and health.
3. Import licensed rigged soldier and animation assets; verify skeleton retargeting and scale.
4. Build a Central India-inspired village vertical slice with modular houses, roads, vegetation, terrain, sky and lighting.
5. Extend bot AI with cover, patrol, weapon use and squad behavior; add loot, parachute, shrinking safe-zone visuals, match loop and result screen.
6. Profile on target Android hardware; tune texture streaming, LODs, draw calls, shadows, shader complexity, thermal load and memory.
7. Package and install a debug APK; then proceed to signed release and online multiplayer.

## Android performance policy
Do not force 4K internal rendering on Android. Use device-adaptive resolution, scalable shadows, LODs, texture streaming and quality tiers. Preserve high-resolution source textures and detailed models while rendering at a resolution the phone can sustain.

## Asset policy
Use original or properly licensed assets only. No copied PUBG/Free Fire maps, characters, logos, sounds or UI. Track asset source and license in ASSET_SOURCES.md.

## First gameplay foundation added
- Native third-person character class with capsule movement, spring-arm follow camera, camera lag, jump, walk and sprint; its inherited skeletal mesh is aligned for a standard rigged soldier mesh to be assigned in a Character Blueprint.
- Original Central India-inspired map production specification covering Kesla Bazaar, farm/forest/quarry POIs, the first playable slice, PBR asset needs and Android performance gates (`CENTRAL_INDIA_MAP_PLAN.md`).
- Player character owns health and weapon components; fire/reload are bound to keyboard/gamepad prototype inputs, with Blueprint-callable movement/look/fire/reload/jump/sprint wrappers exposed for a future touch HUD.
- Prototype keyboard/gamepad input mappings for movement and camera look.
- Native game mode selecting the SANGRAM character as its default pawn.
- Reusable health component with damage, healing, health-change and death events.
- Basic hitscan weapon component with range/damage, fire-rate gate, magazine ammo and reload.
- Shrinking safe-zone actor with configurable start/minimum radius and damage to pawns outside the circle.
- Basic offline bot controller that detects the player pawn and chases to a preferred engagement distance using navigation.
- Match lifecycle scaffolding: discovers pawns with a SANGRAM health component, tracks alive combatants, exposes a StartBattle call, and broadcasts the last-survivor result when combatants are eliminated.

This is still a code and production-planning foundation: the character has no soldier mesh, rig, animation blueprint, weapon mesh/animations, aiming/recoil/spread, mobile touch HUD, assembled map level, bot combat/cover/patrol logic or final gameplay assets yet. The map plan is a build specification, not a playable environment. Keyboard/gamepad bindings are not a substitute for Android touch controls. These classes must be compiled and tested in Unreal Editor before being considered validated.


## Using the current gameplay scaffolding
- Add an `ASangramSafeZone` actor to a test level. Set its initial/minimum radius and shrink duration in Details; call `StartShrinking` from the match-start flow. It applies configured damage once per second to pawns outside its 2D radius.
- Assign `ASangramBotController` as the AI Controller Class on a bot pawn/character and set Auto Possess AI to Placed in World or Spawned. Add a Nav Mesh Bounds Volume covering the playable area and build navigation. The current bot can pursue and shoot the player when it has line of sight. It still does not take cover, patrol, loot, coordinate squads or use weapon animations.
- `ASangramCharacter` creates its health and weapon components automatically. Bind health delegates to HUD/death flow in the future UI layer. Keyboard/gamepad fire and reload are wired; touch buttons still need to call the same functions. The weapon is a prototype line trace, not a final ballistics/recoil system.

For the match loop, call `StartBattle` from the lobby/countdown flow after at least two pawns with `USangramHealthComponent` have spawned. Listen to `OnMatchFinished` for the winner and final alive count. Pawns without the health component are intentionally not counted. The current implementation does not yet include lobby countdown, teams, reconnect handling, spectator mode, or match-result UI.

These systems are scaffolding and require Unreal Editor compilation, level setup and gameplay QA before use in a packaged build.
