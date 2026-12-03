# SANGRAM — Unreal Engine 5 foundation

This folder starts a separate Unreal Engine 5 project. The existing Godot Android prototype is retained; it is not represented as a finished Unreal build.

## Project target
- Engine: Unreal Engine 5.6
- First playable slice: original Central India-inspired village, third-person soldier, one weapon, touch HUD and offline bots.
- Art direction: realistic source art and materials; Android uses device-scaled rendering, not forced native 4K.
- Mobile target: Android ARM64 with scalable quality tiers.
- Branding: DevaCore Studio / SANGRAM.

## Current status
The Unreal branch now contains gameplay source scaffolding plus a code-generated Kesla Bazaar greybox actor and health/ammo pickup actors. This is still not a finished realistic 3D game: there is no imported soldier mesh, animation blueprint, production environment art, assembled .umap, UMG touch HUD, validated Unreal compile or Unreal Android APK. Unreal Engine 5.6 and its Android toolchain are required for those build/test steps.

## Gameplay source currently added
- Third-person character movement, jump, sprint, crouch, shoulder-camera aim, health and weapon components.
- Blueprint-callable mobile controls for joystick movement, camera look, fire, reload, jump, sprint, crouch and aim.
- Keyboard/gamepad prototype input mappings.
- Hitscan weapon with range, damage, fire-rate gate, magazine and reserve ammo; ammo-change event; reload and ammo pickup support.
- Health component with damage/healing and health/death events.
- Overlap pickups for health and reserve ammunition.
- Safe-zone shrink and outside-zone damage.
- Offline bot controller that chases and fires at the player when line of sight is clear.
- Match lifecycle scaffold that tracks combatants, automatically starts once two living pawns register, and broadcasts a last-survivor result.
- ASangramVillageBlockout: a greybox Kesla Bazaar test layout built from Unreal Engine primitive cubes (ground, road, shop shells, hamlet edge, farm shed and combat cover). It is a collision-enabled layout placeholder, not final art.

## First editor test setup
1. Open Unreal/SANGRAM.uproject in Unreal Engine 5.6 and compile the C++ project.
2. Create a new empty level. Drag ASangramVillageBlockout into the level from the Place Actors panel (search “Sangram Village Blockout”) and set its transform to the origin.
3. Add a PlayerStart near the bazaar road.
4. Add a Nav Mesh Bounds Volume over the ground and all intended bot routes; press P to confirm green navigation coverage and build navigation.
5. Add one or more bot character instances; set AI Controller Class to ASangramBotController and Auto Possess AI to Placed in World or Spawned.
6. Add ASangramSafeZone and place health/ammo ASangramLootPickup actors. Set LootType to Health or Ammo and configure Amount in Details.
7. Set GameMode to ASangramGameMode, run Play-in-Editor, and test movement, firing, ammo, pickups, bot damage and zone damage.

The blockout actor is deliberately a fast greybox so gameplay layout can be tested before final environment assets arrive. Replace the primitive shells with licensed PBR buildings, roads, props and vegetation before calling the map visually complete.

## Remaining delivery gates
- Compile and run the project in Unreal Editor 5.6; fix any compile/runtime issues.
- Import a properly licensed rigged soldier, weapon mesh and matching animation set; create the Animation Blueprint.
- Replace the greybox with a real Central India-inspired village level and lighting.
- Create and wire the UMG touch HUD to the mobile-callable character methods.
- Add weapon sight alignment, recoil/spread, loot UI, parachute, zone visuals, bot cover/patrol, lobby, result and spectator flow.
- Profile, cook/package Android ARM64, install and test on a physical device.

## Cloud Android packaging
A GitHub Actions workflow is provided at `.github/workflows/sangram-unreal-android.yml`. It packages an Android ARM64 Development build and uploads the output as a workflow artifact, but intentionally targets a self-hosted runner labelled `self-hosted, linux, x64, unreal-5-6, android`. GitHub-hosted runners do not include Unreal Engine 5.6 or its licensed build environment.

Before dispatching that workflow, an administrator must register a Linux runner with those labels, install a licensed Unreal Engine 5.6 build/editor toolchain plus Android SDK/NDK, and set the repository Actions variable `UE_ROOT` to the engine installation path. Without that runner, the workflow will remain queued and no APK can be produced. This workflow does not replace the remaining compile, level, asset, HUD and device-QA gates above.

## Asset and performance policy
Use original or properly licensed assets only; never copy PUBG/Free Fire characters, maps, logos, UI or audio. Track source and licence in ASSET_SOURCES.md. Keep high-resolution source art but use Android LODs, texture streaming, conservative foliage, limited dynamic shadows and device-scaled resolution.

See MOBILE_CONTROLS_AND_ANDROID_BUILD.md, CENTRAL_INDIA_MAP_PLAN.md and FREE_ASSET_PIPELINE.md.

No Unreal APK is available until Unreal compilation, level/assets/UI setup, Android packaging and real-device QA have actually passed.
