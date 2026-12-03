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

## Gameplay foundation currently in source
- Native third-person character with health and weapon components, walk/sprint/jump and camera controls.
- Character input wrappers for mobile joystick, look, fire, reload, jump, sprint, crouch and aim.
- Keyboard/gamepad prototype mappings for movement, camera, jump, sprint, crouch, aim, fire and reload.
- Basic hitscan weapon with range/damage, fire-rate gate, magazine ammo and reload.
- Reusable health component with damage, healing, health-change and death events.
- Shrinking safe-zone actor with configurable start/minimum radius and damage to pawns outside the circle.
- Offline bot controller that chases and fires at the player when it has line of sight.
- Match lifecycle scaffold that tracks living pawns with the SANGRAM health component and broadcasts the last-survivor result.

## Still required before a playable APK
- Compile and validate the C++ project in Unreal Editor 5.6.
- Import a licensed rigged soldier, Animation Blueprint, weapon mesh and animation set.
- Create the Central India village level and assign collision, materials, lighting and navigation.
- Build the UMG mobile HUD and wire it to the exposed mobile character functions. The native functions exist; the actual touch HUD asset does not.
- Add weapon sight alignment, recoil/spread, loot, parachute, zone visuals, bot cover/patrol, lobby/result UI and spectator flow.
- Profile and package Android ARM64, then install and test on a real device.

See [MOBILE_CONTROLS_AND_ANDROID_BUILD.md](MOBILE_CONTROLS_AND_ANDROID_BUILD.md) for the exact touch-HUD wiring and Android packaging checklist. See [CENTRAL_INDIA_MAP_PLAN.md](CENTRAL_INDIA_MAP_PLAN.md) for the first map production specification and [FREE_ASSET_PIPELINE.md](FREE_ASSET_PIPELINE.md) for the free/licensed asset workflow.

These systems remain uncompiled and untested in Unreal Editor. No Unreal APK is available until the project compiles, the missing assets/UI/level are assembled, and Android packaging plus device QA pass.
